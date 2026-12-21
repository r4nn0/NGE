#pragma once

#include <Util/ngestd.h>
class RendererTemplate{
public:
    //virtual void Render();
    void SetCam(Camera*);
    virtual void LoadShader(Shader*) {};
    virtual void flush() {};
    virtual ~RendererTemplate() = default;
protected:
    unsigned m_VAO, m_VBO, m_IBO;
    Shader* m_Shader;
    Camera* cam;
};