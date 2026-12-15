#include "Renderer.h"
Renderer::Renderer() : toFlush(0){
    Shader* shader3D = new Shader(std::string("shader3D"));
    Shader* shader2D = new Shader(std::string("shader"));
    Shader* fontShader = new Shader(std::string("fontShader"));
    Shader* primShader = new Shader(std::string("primShader"));
    renderer3D.LoadShader(shader3D);
    renderer2D.LoadShader(shader2D);
    textRenderer.LoadShader(fontShader);
    primRenderer.LoadShader(primShader);
    fb = new Framebuffer(1920,1080);
    renderer3D.SetDepthTexture(fb->GetDepthAttachment());
}
void Renderer::ReloadShaders(uint8_t shaders){
    Shader* shader; 
    if(shaders & 1){
        shader = new Shader(std::string("shader"));
        renderer2D.LoadShader(shader);
    }
    if(shaders & 2){
        shader = new Shader(std::string("fontShader"));
        textRenderer.LoadShader(shader);
    }
    if(shaders & 4){
        shader = new Shader(std::string("primShader"));
        primRenderer.LoadShader(shader);
    }
    if(shaders & 8){
        shader = new Shader(std::string("shader3D"));
        renderer3D.LoadShader(shader);
    }
}
Renderer::~Renderer(){

}

void Renderer::Flush(){
    fb->Bind();
    skyboxRenderer.Render();
    if(toFlush & 1)
        renderer2D.flush();
    if(toFlush & 2)
        textRenderer.flush();
    if(toFlush & 4)
        primRenderer.flush();
    if(toFlush & 8)
        renderer3D.flush();
    fb->Unbind();
}