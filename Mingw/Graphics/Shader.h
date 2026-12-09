#ifndef SHADER_HEADER
#define SHADER_HEADER
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
class Shader{
public:
    Shader(std::string, bool = true);
    ~Shader();
    int getUniform(const char*);
    unsigned getProgram();
    void Use();
private:
    std::string LoadShaderFromFile(std::string);
    unsigned int CreateShader(const char*, const char*);
    unsigned int CreateShader(const char*);
    unsigned int CompileShader(unsigned int, const char*);
    unsigned m_ID;
};

#endif