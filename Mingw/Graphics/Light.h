#ifndef LIGHT_HEADER
#define LIGHT_HEADER
#include <Ngetype.h>
enum class LightMode{
    DIRECTIONAL = 0, POINT, SPOT
};
struct Light{
    Light(glm::vec3 = glm::vec3(0.0f), float = 10.0f, glm::vec3=glm::vec3(1.0f));
    glm::vec3 position;
    glm::vec3 color;
    glm::vec3 direction;
    float radius;
    float intensity;
    float innerCutoff;
    float outerCutoff;
    enum LightMode mode;
};





#endif