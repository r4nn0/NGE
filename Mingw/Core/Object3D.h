#pragma once

#include <Graphics/Model.h>

class Entity{
public:
    Entity(std::string="");
    ~Entity();
    void Update();
    void UpdateAnimation(float);
    void Render();
    void modelSet(std::string);
    Model& getModel() {return *model;}
    void setTexture(int texID);
    const std::string& getModelName()const { return objectName;} 
    glm::vec3 scale, rotation, position;
private:
    std::string objectName;
    Model* model;
};