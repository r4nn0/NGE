#ifndef RENDERER_HEADER
#define RENDERER_HEADER
#include "Renderers/SkyboxRenderer.h"
#include "Renderers/PrimitiveRenderer.h"
#include "Renderers/Renderer2D.h"
#include "Renderers/Renderer3D.h"
#include "Renderers/TextRenderer.h"
#include <Graphics/Framebuffer.h>


template<typename>
constexpr bool always_false = false;

class Scene{
public:
    Scene();
    ~Scene();
    void SetCam(Camera* _cam){
        cam = _cam;
        renderer2D.SetCam(cam);
        textRenderer.SetCam(cam);
        renderer3D.SetCam(cam);
        primRenderer.SetCam(cam);
        skyboxRenderer.SetCam(cam);
    }
    
    void AddLight(Light light){
        renderer3D.AddLight(light);
    }
    template<typename T>
    void Add(T&& object){
        using U = std::remove_cvref_t<T>;
        if constexpr (std::is_same_v<U, Object2D>){
            renderer2D.Render(std::forward<T>(object));
            toFlush |=1;
        }
        else if constexpr (std::is_same_v<U, Text>){
            textRenderer.Render(std::forward<T>(object));
            toFlush |=2;
        }
        else if constexpr (std::is_same_v<U, Shape>){
            primRenderer.Render(std::forward<T>(object));
            toFlush |=4;
        }
        else if constexpr (std::is_same_v<U, Entity>){
            renderer3D.Render(std::forward<T>(object));
            toFlush |=8;
        }
        else{
            static_assert(always_false<U>, "Unsupported render type");
        }
    }
    void ReloadShaders(uint8_t);
    void Render();

    Framebuffer* fb;
private:
    Camera* cam = nullptr;
    

    uint8_t toFlush;
    Renderer2D renderer2D;
    Renderer3D renderer3D;
    TextRenderer textRenderer;
    PrimitiveRenderer primRenderer;
    Skybox skyboxRenderer;
};


#endif