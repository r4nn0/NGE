
#include "Framebuffer.h"

Framebuffer::Framebuffer(unsigned int width, unsigned int height)
    : m_Width(width), m_Height(height)
{

    glCreateFramebuffers(1, &m_RendererID);

    // Create color texture
    glCreateTextures(GL_TEXTURE_2D, 1, &m_ColorAttachment);

    // Allocate texture storage
    glTextureStorage2D(
        m_ColorAttachment,
        1,
        GL_RGBA8,
        m_Width,
        m_Height
    );

    // Configure texture filtering
    glTextureParameteri(
        m_ColorAttachment,
        GL_TEXTURE_MIN_FILTER,
        GL_LINEAR
    );

    glTextureParameteri(
        m_ColorAttachment,
        GL_TEXTURE_MAG_FILTER,
        GL_LINEAR
    );

    // Configure texture wrapping
    glTextureParameteri(
        m_ColorAttachment,
        GL_TEXTURE_WRAP_S,
        GL_CLAMP_TO_EDGE
    );

    glTextureParameteri(
        m_ColorAttachment,
        GL_TEXTURE_WRAP_T,
        GL_CLAMP_TO_EDGE
    );

    // Attach texture to framebuffer
    glNamedFramebufferTexture(
        m_RendererID,
        GL_COLOR_ATTACHMENT0,
        m_ColorAttachment,
        0
    );

// Create depth texture
glCreateTextures(GL_TEXTURE_2D, 1, &m_DepthAttachment);

// Allocate depth texture storage
glTextureStorage2D(
    m_DepthAttachment,
    1,
    GL_DEPTH_COMPONENT32F,
    m_Width,
    m_Height
);

// Configure depth texture
glTextureParameteri(
    m_DepthAttachment,
    GL_TEXTURE_MIN_FILTER,
    GL_NEAREST
);

glTextureParameteri(
    m_DepthAttachment,
    GL_TEXTURE_MAG_FILTER,
    GL_NEAREST
);

glTextureParameteri(
    m_DepthAttachment,
    GL_TEXTURE_WRAP_S,
    GL_CLAMP_TO_EDGE
);

glTextureParameteri(
    m_DepthAttachment,
    GL_TEXTURE_WRAP_T,
    GL_CLAMP_TO_EDGE
);

// Attach depth texture to framebuffer
glNamedFramebufferTexture(
    m_RendererID,
    GL_DEPTH_ATTACHMENT,
    m_DepthAttachment,
    0
);
    GLenum status = glCheckNamedFramebufferStatus(
    m_RendererID,
    GL_FRAMEBUFFER
    );

    if (status != GL_FRAMEBUFFER_COMPLETE)
    {
        std::cout << "Couldn't initialize framebuffer" << std::endl;
        exit(-1);
    }
}

Framebuffer::~Framebuffer()
{
    glDeleteTextures(1, &m_ColorAttachment);
    glDeleteTextures(1, &m_DepthAttachment);
    glDeleteFramebuffers(1, &m_RendererID);
}

void Framebuffer::Bind() const{
    glBindFramebuffer(GL_FRAMEBUFFER, m_RendererID);
    glViewport(0,0, m_Width, m_Height);
    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);

    glClearColor(0,0,0, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Framebuffer::Unbind() const{
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}
