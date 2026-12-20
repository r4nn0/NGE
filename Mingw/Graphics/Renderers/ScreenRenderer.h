#pragma once
#include <GL/glew.h>
#include <Graphics/Shader.h>
#include <iostream>
class ScreenRenderer{
public:
    ScreenRenderer(unsigned, unsigned);
    ~ScreenRenderer();
    void Render(GLuint);

private:
    Shader* m_Shader;
    unsigned m_VAO, m_VBO, m_EBO;
    unsigned m_ScreenWidth, m_ScreenHeight;
};

