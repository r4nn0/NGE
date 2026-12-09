#ifndef FRAMEBUFFER_HEADER
#define FRAMEBUFFER_HEADER
#pragma once
#include <iostream>
#include <GL/glew.h>

class Framebuffer
{
public:
    Framebuffer(unsigned int width, unsigned int height);
    ~Framebuffer();

    void Bind() const;
    void Unbind() const;

    GLuint GetColorAttachment() const { return m_ColorAttachment; }
    GLuint GetDepthAttachment() const { return m_DepthAttachment; }
    unsigned int GetWidth() const { return m_Width; }
    unsigned int GetHeight() const { return m_Height; }

private:
    GLuint m_RendererID = 0;

    GLuint m_ColorAttachment = 0;
    GLuint m_DepthAttachment = 0;

    unsigned int m_Width;
    unsigned int m_Height;
};
#endif