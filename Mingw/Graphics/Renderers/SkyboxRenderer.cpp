#include "SkyboxRenderer.h"

Skybox::Skybox(){
    m_Shader=nullptr;
    skyboxVertices = {
        -1,  1, -1,  -1, -1, -1,   1, -1, -1,   1, -1, -1,   1,  1, -1,  -1,  1, -1,
        -1, -1,  1,  -1, -1, -1,  -1,  1, -1,  -1,  1, -1,  -1,  1,  1,  -1, -1,  1,
        1, -1, -1,   1, -1,  1,   1,  1,  1,   1,  1,  1,   1,  1, -1,   1, -1, -1,
        -1, -1,  1,  -1,  1,  1,   1,  1,  1,   1,  1,  1,   1, -1,  1,  -1, -1,  1,
        -1,  1, -1,   1,  1, -1,   1,  1,  1,   1,  1,  1,  -1,  1,  1,  -1,  1, -1,
        -1, -1, -1,  -1, -1,  1,   1, -1, -1,   1, -1, -1,  -1, -1,  1,   1, -1,  1
    };
    
    glGenTextures(1, &m_TextureID);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_TextureID);
    
    std::vector<std::string> faces = {
        "Assets/SkyboxTest/px.png",  // +X right
        "Assets/SkyboxTest/nx.png",  // -X left
        "Assets/SkyboxTest/ny.png",  // +Y top
        "Assets/SkyboxTest/py.png",  // -Y bottom
        "Assets/SkyboxTest/pz.png",  // +Z front
        "Assets/SkyboxTest/nz.png"   // -Z back
    };
    stbi_set_flip_vertically_on_load(true);
    int width, height, channels;
    for (int i = 0; i < 6; i++) {
        unsigned char* data = stbi_load(faces[i].c_str(), &width, &height, &channels, 3);
        if (data) {
            glTexImage2D(
                GL_TEXTURE_CUBE_MAP_POSITIVE_X + i,
                0, GL_RGB, width, height,
                0, GL_RGB, GL_UNSIGNED_BYTE, data
            );
            stbi_image_free(data);
        } else {
            std::cerr << "Failed to load cubemap face: " << faces[i] << std::endl;
            stbi_image_free(data);
        }
    }
    stbi_set_flip_vertically_on_load(false);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

    glCreateVertexArrays(1, &m_VAO);
    glCreateBuffers(1, &m_VBO);
    glNamedBufferStorage(m_VBO, skyboxVertices.size()*sizeof(float), skyboxVertices.data(), 0);
    glVertexArrayVertexBuffer(m_VAO, 0, m_VBO, 0, sizeof(float)*3);
    //glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    //glBufferData(GL_ARRAY_BUFFER, skyboxVertices.size()*sizeof(float), skyboxVertices.data(), GL_STATIC_DRAW);
    
    //glEnableVertexAttribArray(0);
    glEnableVertexArrayAttrib(m_VAO, 0);
    //glVertexArrayAttribBinding(m_VAO,i,0);
    
    glVertexArrayAttribFormat(m_VAO, 0, 3, GL_FLOAT, GL_FALSE, 0);
}
void Skybox::LoadShader(Shader* _shader){
    if(m_Shader!=nullptr)
        delete m_Shader;
    m_Shader = _shader;
}
void Skybox::flush(){
    glDepthFunc(GL_LEQUAL);
    glDepthMask(GL_FALSE);

    m_Shader->Use();
    
    glUniformMatrix4fv(m_Shader->getUniform("view"), 1, GL_FALSE, glm::value_ptr(cam->GetView3D()));
    glUniformMatrix4fv(m_Shader->getUniform("projection"), 1, GL_FALSE, glm::value_ptr(cam->GetProj3D()));
    glUniform1i(m_Shader->getUniform("skybox"), 0);

    glBindVertexArray(m_VAO);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_TextureID);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    //glDepthMask(GL_TRUE);
    //glDepthFunc(GL_LESS);
}