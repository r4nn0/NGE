#ifndef RENDERER_TEMPLATE_HEADER
#define RENDERER_TEMPLATE_HEADER
#include <ngestd.h>
class RendererTemplate{
public:
    //virtual void Render();
    void SetCam(Camera*);
    virtual void LoadShader(Shader*);
    virtual void flush();
protected:
    unsigned m_VAO, m_VBO, m_IBO;
    Shader* m_Shader;
    Camera* cam;
};


#endif