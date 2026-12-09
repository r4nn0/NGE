#include <glm/glm.hpp>
#include <glm/gtx/string_cast.hpp>
#include <Object2D.h>
#ifndef NGETYPE_H
#define NGETYPE_H
struct Vertex3D{
    glm::vec4 tangent;
    glm::vec3 pos;
    glm::vec3 normal;
    glm::vec2 texCoords;
    unsigned color;
    unsigned joints;
    unsigned weights;
    unsigned vertexIndex;
    unsigned drawID;
};
struct DrawData{
    int modelID;
    unsigned mtc;
    int mwo;
    unsigned mpo;
    int jo;
    unsigned vertexCount;
    unsigned nodeMatrixIndex;
    int      materialIndex;
    glm::mat4 normalMat;
};
struct Material {

    glm::vec4 baseColorFactor = glm::vec4(1.0f);            // 16 bytes
    glm::vec4 emissiveFactor = glm::vec4(1.0f);             // 16 bytes
    
    // Bindless texture handles (stored as low/high 32-bit pairs for GLSL uvec2 compatibility)
    uint64_t albedoHandle   = 0;
    uint64_t metallicHandle   = 0;
    uint64_t normalHandle   = 0;
    uint64_t emissiveHandle   = 0;

    float metallicFactor = 1.0f;                            
    float roughnessFactor = 1.0f;                           
    float normalScale = 1.0f;                               
    float occlusionStrength = 1.0f;                         
    float alphaCutoff = 0.5f;                               
    
    int doubleSided = 0;                                    
    int alphaMode = 0;
    int hasTexture;
};
struct GPULight{
    glm::vec4 pos;
    glm::vec4 color;
    glm::vec4 direction;
    glm::vec4 properties;
};
struct TileInfo{
    unsigned offset;
    unsigned lightCount;
};
#endif