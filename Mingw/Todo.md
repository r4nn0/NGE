# Current Features:
## Render all types of stuff (3D Objects, 2D Sprites, 2D Shapes, Text)
## Batch Rendering for each type of renderer
## Automatically pass object to the appropriate renderer for rendering
## Precis 2D collision masks
## A couple of collision checking functions
## Shader hotloading


### Fix Culling
### Make loadShader function use std::move instead of copying the object

### Add shadow map

### Add soundplaying to engine using OpenAL: https://github.com/kcat/openal-soft
### Add collision boxes (Both 2D and 3D)
### Fix 2D Camera zoom



### Fix so that there is only one renderer for sprites and fonts (Skip maybe?)
### OR Implement rendering to framebuffer (created texture) instead of rendering to the main render target immediately




### !IMPORTANT: Fix light for objects that has no material attached (Manual renderd objects / Polygons)

### Fix Skybox (Currently using obselete functions, use modern GL calls instead)



### Add tripple buffering (better performance)




### Add ImGUI support

### Avoid unnecessary buffer mapping / unmapping (Map only once and keep using the mapped storage)






### Add Vulkan support since only nvidia and amd gpus support bindless textures (Skip)
### Alternativaly add TextureArrays (3D arrays with fixed size, up to 2048 layers per texture array) (Skip)
### Add scenes for better level design (Done)
### Use Forward+ Lighting (Done)
### Add SSBO instead of passing global values with each VBO (ex. object's transform position is applied to all vertices) (Done)
### Add 2D camera (Done)
### Add bindless textures (SSBO) (Done)
### Fix realistic graphics / lighting (With / without Vulkan) (Done)
### Custom font renderer (with shaders) (Done)
### Add modelMatrix for 2D objects (for easier rotaiton and scaling) (Done)
### Some models have model parts displaced, probably nodeMatrices issues (Fixed)
### Implement MaxRect packing (Done)
### Add primitive renderer + ploygon class to render any object of your choice (Done)
### Add two seperate VBOs for the primitive renderer (One for filled polygons and one for outlined) (Done)
### Use UBO instead of uniforms for lights (Done)




