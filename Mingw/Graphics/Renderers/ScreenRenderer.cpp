
#include "ScreenRenderer.h"

ScreenRenderer::ScreenRenderer(unsigned screenWidth, unsigned screenHeight): m_ScreenWidth(screenWidth), m_ScreenHeight(screenHeight)
{
    float vertices[] = {
        // Position       // TexCoords
        -1.0f, -1.0f,     0.0f, 0.0f,
         1.0f, -1.0f,     1.0f, 0.0f,
         1.0f,  1.0f,     1.0f, 1.0f,
        -1.0f,  1.0f,     0.0f, 1.0f
    };

    unsigned int indices[] = {
        0, 1, 2,
        2, 3, 0
    };

    // Create VAO
    glCreateVertexArrays(1, &m_VAO);

    // Create VBO
    glCreateBuffers(1, &m_VBO);
    glNamedBufferStorage(
        m_VBO,
        sizeof(vertices),
        vertices,
        0
    );

    // Create EBO
    glCreateBuffers(1, &m_EBO);
    glNamedBufferStorage(
        m_EBO,
        sizeof(indices),
        indices,
        0
    );

    // Connect VBO to VAO
    glVertexArrayVertexBuffer(
        m_VAO,
        0,
        m_VBO,
        0,
        4 * sizeof(float)
    );

    // Position attribute
    glEnableVertexArrayAttrib(m_VAO, 0);
    glVertexArrayAttribFormat(
        m_VAO,
        0,
        2,
        GL_FLOAT,
        GL_FALSE,
        0
    );
    glVertexArrayAttribBinding(m_VAO, 0, 0);

    // Texture coordinate attribute
    glEnableVertexArrayAttrib(m_VAO, 1);
    glVertexArrayAttribFormat(
        m_VAO,
        1,
        2,
        GL_FLOAT,
        GL_FALSE,
        2 * sizeof(float)
    );
    glVertexArrayAttribBinding(m_VAO, 1, 0);

    // Connect EBO to VAO
    glVertexArrayElementBuffer(m_VAO, m_EBO);
    m_Shader = new Shader(std::string("ScreenShader"));
}

ScreenRenderer::~ScreenRenderer()
{
    glDeleteBuffers(1, &m_EBO);
    glDeleteBuffers(1, &m_VBO);
    glDeleteVertexArrays(1, &m_VAO);
    delete m_Shader;
}


void ScreenRenderer::Render(GLuint texture)
{
    glViewport(0,0,m_ScreenWidth, m_ScreenHeight);
    // Use screen shader
    m_Shader->Use();

    glUniform1i(m_Shader->getUniform("uScreenTexture"), 0);

    // Bind framebuffer color texture to texture unit 0
    glBindTextureUnit(0, texture);

    // Bind fullscreen quad
    glBindVertexArray(m_VAO);
    glDisable(GL_DEPTH_TEST);
    // Draw two triangles
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);

    // Unbind VAO
    glBindVertexArray(0);
}
