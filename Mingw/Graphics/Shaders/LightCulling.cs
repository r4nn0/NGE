#version 460 core

// One workgroup handles one 16x16 screen tile.
layout(local_size_x = 16, local_size_y = 16, local_size_z = 1) in;

#define TILE_SIZE 16
#define MAX_LIGHTS_PER_TILE 100

// Camera and screen information.
uniform mat4 uViewMatrix;
uniform mat4 uProjectionMatrix;

uniform uint uTilesX;
uniform uint uLightCount;

uniform vec2 uScreenSize;
uniform float uNearPlane;

// Your existing light structure.
struct Light
{
    vec4 pos;
    vec4 color;
    vec4 direction;
    vec4 properties;
};

layout(binding = 7, std140) uniform Lights
{
    Light uLights[100];
};

// Output: one entry per tile.
struct TileInfo
{
    uint offset;
    uint lightCount;
};

layout(binding = 8, std430) writeonly buffer TileInfoBuffer
{
    TileInfo uTileInfo[];
};

// Output: packed light indices.
layout(binding = 9, std430) writeonly buffer TileLightIndicesBuffer
{
    uint uTileLightIndices[];
};

// Global allocator for the packed index buffer.
layout(binding = 10, std430) buffer LightIndexAllocator
{
    uint uIndexCounter;
};

// Shared memory belonging to this workgroup.
shared uint sLightCount;
shared uint sLightIndices[MAX_LIGHTS_PER_TILE];
shared uint sTileOffset;

// Conservative screen-space sphere/tile intersection.
bool IntersectsTile(vec3 viewPosition, float radius, vec4 tileBounds)
{
    // If the sphere reaches the camera/near plane,
    // conservatively include it.
    float closestDepth = -viewPosition.z - radius;

    if (closestDepth <= uNearPlane)
        return true;

    vec4 clipPosition =
        uProjectionMatrix * vec4(viewPosition, 1.0);

    if (clipPosition.w <= 0.0)
        return true;

    vec2 centerNDC = clipPosition.xy / clipPosition.w;

    // Conservative projected sphere radius.
    float radiusX =
        abs(uProjectionMatrix[0][0] * radius / closestDepth);

    float radiusY =
        abs(uProjectionMatrix[1][1] * radius / closestDepth);

    vec2 sphereMin = centerNDC - vec2(radiusX, radiusY);
    vec2 sphereMax = centerNDC + vec2(radiusX, radiusY);

    // tileBounds = minX, minY, maxX, maxY
    return sphereMax.x >= tileBounds.x &&
           sphereMin.x <= tileBounds.z &&
           sphereMax.y >= tileBounds.y &&
           sphereMin.y <= tileBounds.w;
}


void main()
{
    uint localIndex = gl_LocalInvocationIndex;

    // Initialize shared data.
    if (localIndex == 0)
        sLightCount = 0;

    barrier();

    // Identify this workgroup's screen tile.
    uvec2 tile = gl_WorkGroupID.xy;

    uint tileIndex = tile.y * uTilesX + tile.x;

    // Convert tile pixel coordinates into NDC.
    vec2 tileMinPixels = vec2(tile) * float(TILE_SIZE);
    vec2 tileMaxPixels = min(
        tileMinPixels + vec2(TILE_SIZE),
        uScreenSize
    );

    vec2 tileMinNDC = tileMinPixels / uScreenSize * 2.0 - 1.0;
    vec2 tileMaxNDC = tileMaxPixels / uScreenSize * 2.0 - 1.0;

    vec4 tileBounds = vec4(
        tileMinNDC.x,
        tileMinNDC.y,
        tileMaxNDC.x,
        tileMaxNDC.y
    );

    // Each invocation processes some of the lights.
    for (uint i = localIndex; i < uLightCount; i += 256)
    {
        Light light = uLights[i];

        vec3 viewPosition =
            (uViewMatrix * vec4(light.pos.xyz, 1.0)).xyz;

        float radius = light.properties.x;

        if (IntersectsTile(viewPosition, radius, tileBounds))
        {
            uint index = atomicAdd(sLightCount, 1);

            if (index < MAX_LIGHTS_PER_TILE)
                sLightIndices[index] = i;
        }
    }

    // Wait until all invocations finish testing lights.
    barrier();

    // Reserve a contiguous section of the global index buffer.
    if (localIndex == 0)
    {
        uint count = min(sLightCount, uint(MAX_LIGHTS_PER_TILE));

        sTileOffset = atomicAdd(uIndexCounter, count);

        uTileInfo[tileIndex].offset = sTileOffset;
        uTileInfo[tileIndex].lightCount = count;
    }

    barrier();

    // Copy the workgroup's light list into the global buffer.
    uint count = min(sLightCount, uint(MAX_LIGHTS_PER_TILE));
    //sTileOffset = uTileInfo[tileIndex].offset;

    for (uint i = localIndex; i < count; i += 256)
    {
        uTileLightIndices[sTileOffset + i] = sLightIndices[i];
    }
}
