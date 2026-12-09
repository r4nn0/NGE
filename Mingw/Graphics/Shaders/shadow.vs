#version 460 core

layout(location = 1) in vec3 aPos;
layout(location = 8) in uint aDrawID;


struct DrawData{
    int modelID;
    uint mtc;
    int mwo;
    uint mpo;
    int jo;
    uint vertexCount;
    uint nodeMatrixIndex;
    int  materialIndex;
    mat4 normalMat;
};


layout(std430, binding = 0) readonly buffer ModelMatrices
{
    mat4 modelMatrices[];
};

layout(std430, binding = 6) readonly buffer DrawDataBuffer
{
    DrawData drawData[];
};

uniform mat4 lightView;
uniform mat4 lightProj;

void main()
{
    DrawData d = drawData[aDrawID];

    mat4 model = modelMatrices[d.modelID];

    gl_Position =
        lightProj *
        lightView *
        model *
        vec4(aPos, 1.0);
}