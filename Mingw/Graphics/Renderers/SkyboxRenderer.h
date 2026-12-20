#ifndef SKYBOX_RENDERER_H
#define SKYBOX_RENDERER_H
#include "RendererTemplate.h"

class Skybox : public RendererTemplate{
public:
    Skybox();
    void LoadShader(Shader*) override;
    void flush() override;
private:
    unsigned m_TextureID;
    std::vector<float> skyboxVertices;
};

#endif