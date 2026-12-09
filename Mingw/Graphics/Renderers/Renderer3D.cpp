#include "Renderer3D.h"
#include <glm/gtx/string_cast.hpp>
#define MEGABYTE 1048576
#define VERTEX_SIZE3D sizeof(Vertex3D)
#define BUFFER_SIZE3D 1024*MEGABYTE
#define INDICES_SIZE3D BUFFER_SIZE3D/4
#define MODEL_MATRICES_SSBO_SIZE3D 128*MEGABYTE
#define MORPH_POSITIONS_SSBO_SIZE3D 128*MEGABYTE
#define JOINT_MATRICES_SSBO_SIZE3D 64*MEGABYTE
#define MORPH_WEIGHTS_SSBO_SIZE3D 32*MEGABYTE
#define NODE_MATRICES_SSBO_SIZE3D 128*MEGABYTE
#define MATERIAL_SSBO_SIZE_3D 64*MEGABYTE

/**
 * @brief Initialize batch renderer to pass correct values to shaders
 * 
 */
Renderer3D::Renderer3D() : m_LightCount(0), m_OpaqueSize(0), m_BlendSize(0), vboOffset(0), m_indexCount(0), m_instanceCount(0),m_morphPositionsOffset(0), m_jointOffset(0), m_morphWeightsOffset(0), m_nodeMatrixOffset(0), m_materialOffset(1), m_drawDataOffset(0) , m_fence(nullptr), window_size(Engine::getInstance().getWindowSize()){
    m_Shader = nullptr;
    glGenQueries(2, m_timerQuery);
    glCreateVertexArrays(1, &m_VAO);

    glCreateBuffers(1, &m_VBO);
    glNamedBufferStorage(m_VBO, BUFFER_SIZE3D, nullptr, GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT);
    
    glCreateBuffers(1, &m_IBO);
    glNamedBufferStorage(m_IBO, INDICES_SIZE3D, nullptr, GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT );

    glCreateBuffers(1, &m_ModelMatricesSSBO);
    glNamedBufferStorage(m_ModelMatricesSSBO, MODEL_MATRICES_SSBO_SIZE3D, nullptr, GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT);

    glCreateBuffers(1, &m_MorphPositionsSSBO);
    glNamedBufferStorage(m_MorphPositionsSSBO, MORPH_POSITIONS_SSBO_SIZE3D, nullptr, GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT);

    glCreateBuffers(1, &m_JointMatricesSSBO);
    glNamedBufferStorage(m_JointMatricesSSBO, JOINT_MATRICES_SSBO_SIZE3D, nullptr, GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT);

    glCreateBuffers(1, &m_MorphWeightsSSBO);
    glNamedBufferStorage(m_MorphWeightsSSBO, MORPH_WEIGHTS_SSBO_SIZE3D, nullptr, GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT);

    glCreateBuffers(1, &m_NodeMatricesSSBO);
    glNamedBufferStorage(m_NodeMatricesSSBO, NODE_MATRICES_SSBO_SIZE3D, nullptr, GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT);

    glCreateBuffers(1, &m_MaterialsSSBO);
    glNamedBufferStorage(m_MaterialsSSBO, MATERIAL_SSBO_SIZE_3D, nullptr, GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT);

    glCreateBuffers(1, &m_DrawDataSSBO);
    glNamedBufferStorage(m_DrawDataSSBO, 5*MEGABYTE, nullptr, GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT);
    
    glCreateBuffers(1, &m_LightsUBO);
    glNamedBufferStorage(m_LightsUBO, sizeof(GPULight)*100, nullptr, GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT);


    m_TilesX = (window_size.x + TILE_SIZE - 1) / TILE_SIZE;
    m_TilesY = (window_size.y + TILE_SIZE - 1) / TILE_SIZE;

    GLuint totalTiles = m_TilesX * m_TilesY;



    glCreateBuffers(1, &m_TileInfoSSBO);

    glNamedBufferStorage(m_TileInfoSSBO, totalTiles * sizeof(TileInfo),nullptr, GL_DYNAMIC_STORAGE_BIT);

    GLuint maxIndices = totalTiles * MAX_LIGHTS_PER_TILE;

    glCreateBuffers(1, &m_TileLightIndicesSSBO);
    glNamedBufferStorage(m_TileLightIndicesSSBO, maxIndices * sizeof(unsigned), nullptr, 0);

    unsigned zero = 0;

    glCreateBuffers(1, &m_LightIndexAllocatorSSBO);

    glNamedBufferStorage(
        m_LightIndexAllocatorSSBO,
        sizeof(GLuint),
        &zero,
        GL_DYNAMIC_STORAGE_BIT
    );

    glVertexArrayVertexBuffer(m_VAO,0,m_VBO,0, VERTEX_SIZE3D);
    glVertexArrayElementBuffer(m_VAO, m_IBO);



    m_vboBase = glMapNamedBufferRange(m_VBO, 0, BUFFER_SIZE3D, GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT | GL_MAP_FLUSH_EXPLICIT_BIT);
    m_indexBase = glMapNamedBufferRange(m_IBO, 0, INDICES_SIZE3D, GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT | GL_MAP_FLUSH_EXPLICIT_BIT);
    m_mmSSBOBase = glMapNamedBufferRange(m_ModelMatricesSSBO, 0, MODEL_MATRICES_SSBO_SIZE3D, GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT | GL_MAP_FLUSH_EXPLICIT_BIT);
    m_mpSSBOBase = glMapNamedBufferRange(m_MorphPositionsSSBO, 0, MORPH_POSITIONS_SSBO_SIZE3D, GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT | GL_MAP_FLUSH_EXPLICIT_BIT);
    m_jmSSBOBase = glMapNamedBufferRange(m_JointMatricesSSBO, 0, JOINT_MATRICES_SSBO_SIZE3D, GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT | GL_MAP_FLUSH_EXPLICIT_BIT);
    m_mwSSBOBase =  glMapNamedBufferRange(m_MorphWeightsSSBO, 0, MORPH_WEIGHTS_SSBO_SIZE3D, GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT | GL_MAP_FLUSH_EXPLICIT_BIT);
    m_nmSSBOBase = glMapNamedBufferRange(m_NodeMatricesSSBO, 0, NODE_MATRICES_SSBO_SIZE3D, GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT | GL_MAP_FLUSH_EXPLICIT_BIT);
    m_materialSSBOBase = glMapNamedBufferRange(m_MaterialsSSBO, 0, MATERIAL_SSBO_SIZE_3D, GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT | GL_MAP_FLUSH_EXPLICIT_BIT);
    m_ddSSBOBase = glMapNamedBufferRange(m_DrawDataSSBO, 0, 2*MEGABYTE, GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT | GL_MAP_FLUSH_EXPLICIT_BIT);
    m_LightUBOBase = glMapNamedBufferRange(m_LightsUBO, 0, sizeof(GPULight)*100, GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT);
    for(int i=0;i<=8;i++){
        glEnableVertexArrayAttrib(m_VAO,i);
        glVertexArrayAttribBinding(m_VAO,i,0);
    }
    glVertexArrayAttribFormat(m_VAO, 0, 4, GL_FLOAT, GL_FALSE, offsetof(Vertex3D, tangent));
    glVertexArrayAttribFormat(m_VAO, 1, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex3D, pos));
    glVertexArrayAttribFormat(m_VAO, 2, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex3D, normal));

    glVertexArrayAttribFormat(m_VAO, 3, 2, GL_FLOAT, GL_FALSE, offsetof(Vertex3D, texCoords));
    glVertexArrayAttribFormat(m_VAO, 4, 4, GL_UNSIGNED_BYTE, GL_TRUE, offsetof(Vertex3D, color));

    glVertexArrayAttribIFormat(m_VAO, 5, 4, GL_UNSIGNED_BYTE, offsetof(Vertex3D, joints));
    glVertexArrayAttribFormat(m_VAO,  6, 4, GL_UNSIGNED_BYTE, GL_TRUE, offsetof(Vertex3D, weights));

    glVertexArrayAttribIFormat(m_VAO, 7, 1, GL_UNSIGNED_INT, offsetof(Vertex3D, vertexIndex));
    glVertexArrayAttribIFormat(m_VAO, 8, 1, GL_UNSIGNED_INT, offsetof(Vertex3D, drawID));

    m_DepthShader = new Shader(std::string("Depth"));
    m_LightCullingShader = new Shader(std::string("LightCulling"), false);
}
void Renderer3D::LoadShader(Shader* _shader){
    if(m_Shader!=nullptr)
        delete m_Shader;
    m_Shader = _shader;
    
    m_uProjMatrix      = m_Shader->getUniform("proj_matrix");
    m_uVwMatrix        = m_Shader->getUniform("vw_matrix");
    m_uLightCount      = m_Shader->getUniform("uLightCount");
    m_uViewPos         = m_Shader->getUniform("uViewPos");
    m_uAmbientStrength = m_Shader->getUniform("uAmbientStrength"); 
    m_uTilesX          = m_Shader->getUniform("uTilesX");
}

Renderer3D::~Renderer3D() {
    glDeleteBuffers(1, &m_VBO);
    glDeleteBuffers(1, &m_IBO);
    glDeleteBuffers(1, &m_ModelMatricesSSBO);
    glDeleteBuffers(1, &m_MorphPositionsSSBO);
    glDeleteBuffers(1, &m_JointMatricesSSBO);
    glDeleteBuffers(1, &m_MorphWeightsSSBO);
    glDeleteBuffers(1, &m_NodeMatricesSSBO);
    glDeleteBuffers(1, &m_MaterialsSSBO);
    glDeleteBuffers(1, &m_DrawDataSSBO);
    glDeleteBuffers(1, &m_LightsUBO);
    glDeleteBuffers(1, &m_TileInfoSSBO);
    glDeleteBuffers(1, &m_TileLightIndicesSSBO);
    glDeleteBuffers(1, &m_LightIndexAllocatorSSBO);
    delete m_Shader;
    delete m_DepthShader;
    delete m_LightCullingShader;
    // Shutdown TextureManager
    TextureManager::getInstance().shutdown();
}

void Renderer3D::AddLight(Light& light){
    if(Lights.size()>=100) return;
    GPULight l;
    l.pos = glm::vec4(light.position, 0.0);
    l.color = glm::vec4(light.color, 0.0);
    l.direction = glm::vec4(glm::normalize(light.direction), glm::cos(glm::radians(light.innerCutoff)));
    l.properties = glm::vec4(light.radius, light.intensity, light.mode, glm::cos(glm::radians(light.outerCutoff)));
    Lights.push_back(l);
}
void Renderer3D::Render(Entity& obj){
    Objects3DToRender.push_back(obj.getModel());
}
void Renderer3D::flush(){
    //static bool firstFlush = true;
    std::vector<unsigned> OpaqueMask, blend;
    glm::vec3 minPos(FLT_MAX), maxPos(-FLT_MAX);
    //GLsizei instanceCount=0, jointOffset=0, morphWeightsOffset=0, morphPositionsOffset=0, drawDataOffset = 0;
    
    Vertex3D* m_Buff = (Vertex3D*)m_vboBase;
    unsigned * indexPtr = (unsigned*)m_indexBase;
    glm::mat4* mmSSBOptr = (glm::mat4*)m_mmSSBOBase;
    glm::vec3* mpSSBOptr = (glm::vec3*)m_mpSSBOBase;
    glm::mat4* jmSSBOptr = (glm::mat4*)m_jmSSBOBase;
    float* mwSSBOptr = (float*)m_mwSSBOBase;
    glm::mat4* nmSSBOptr = (glm::mat4*)m_nmSSBOBase;
    Material* materialSSBOptr = (Material*) m_materialSSBOBase;
    DrawData* ddSSBOptr = (DrawData*)m_ddSSBOBase;
    
    if (!m_Buff || !indexPtr || !mmSSBOptr || !mpSSBOptr || !jmSSBOptr || !mwSSBOptr || !nmSSBOptr || !materialSSBOptr || !ddSSBOptr || !m_LightUBOBase) {
        //printf("%p\n", indexPtr );
        std::cerr << "Failed to map one of the buffer!" << std::endl;
        printf("VBO: %p\nIBO: %p\nModelMatrixSSBO: %p\nMorphPositionsSSBO: %p\nJointMatrixSSBO: %p\nMorphWeightsSSBO: %p\nNodeMatrixSSBO: %p\nMaterialSSBO: %p\nDrawDataSSBO: %p\nLightsUBO:%p\n"
               ,m_Buff, indexPtr, mmSSBOptr, mpSSBOptr, jmSSBOptr, mwSSBOptr, nmSSBOptr, nmSSBOptr, materialSSBOptr, ddSSBOptr, m_LightUBOBase);
        return;
    }
    
    if (m_fence) {
        glClientWaitSync(m_fence, GL_SYNC_FLUSH_COMMANDS_BIT, GL_TIMEOUT_IGNORED);
        glDeleteSync(m_fence);
        m_fence = nullptr;
    }
    m_LightCount = Lights.size();
    if(m_LightCount>0)
        memcpy(m_LightUBOBase,Lights.data(),sizeof(GPULight)*m_LightCount);

    Material defaultMat{};
    materialSSBOptr[0] = defaultMat;
    vboOffset = m_indexCount = m_instanceCount = m_morphPositionsOffset = m_jointOffset = m_morphWeightsOffset =  m_nodeMatrixOffset = m_materialOffset = m_drawDataOffset = 0;
    for(Object3D& obj : Objects3DToRender){
        for(int i=0;i<4 ;i++){
            TextureManager::getInstance().addRef(obj.TextureIDs[i]);
        }
        if(obj.instanceID==-1) obj.instanceID=m_instanceCount;
        mmSSBOptr[obj.instanceID] = obj.modelMatrix; 
        
        std::map<int, int> skinOffsets;
        std::vector<int> morphWeightsOffsets;
        //GLsizei localJointOffset=0;
        
        unsigned nodeMatrixBaseOffset = m_nodeMatrixOffset;
        memcpy(nmSSBOptr + m_nodeMatrixOffset, obj.nodeGlobalMatrix.data(), obj.nodeGlobalMatrix.size() * sizeof(glm::mat4));
        m_nodeMatrixOffset += obj.nodeGlobalMatrix.size();

        
        for(Object3D::Skin& skin: obj.skins){
            skinOffsets[skin.skinIndex] =  m_jointOffset;
            memcpy(jmSSBOptr + m_jointOffset, skin.finalJointMatrices.data(), skin.finalJointMatrices.size()* sizeof(glm::mat4));
            //localJointOffset += skin.finalJointMatrices.size();
            m_jointOffset+=skin.finalJointMatrices.size();
        }
        
        //lastObjectSkinOffset += localJointOffset;
        //morphWeightsOffsets.push_back(morphWeightsOffset + lastMorphWeightOffset);
        for(std::vector<float>& morphWeights : obj.morphWeights){
            morphWeightsOffsets.push_back(m_morphWeightsOffset);
            memcpy(mwSSBOptr + m_morphWeightsOffset, morphWeights.data(), morphWeights.size() * sizeof(float));
            m_morphWeightsOffset+=morphWeights.size();
            
        }
        
        //lastMorphWeightOffset = morphWeightsOffset;
        //int primID = 0;
        
        
        for(Object3D::Primitive& prim : obj.primitives){
            int materialDefaultSlot = -1;
            if(prim.materialIndex>=0 && prim.materialIndex<(int)obj.materials.size()){
                if(obj.materials[prim.materialIndex].alphaMode != 2) {
                    for(auto idx : prim.indices) OpaqueMask.push_back(idx + vboOffset);
                }
                else{
                    for(auto idx : prim.indices) blend.push_back(idx + vboOffset);
                }
                materialDefaultSlot = m_materialOffset;
                materialSSBOptr[m_materialOffset++] = obj.materials[prim.materialIndex];
            }else{
                for(auto idx : prim.indices) OpaqueMask.push_back(idx + vboOffset); 
            }
            
            glm::mat4 normalMat = glm::transpose(glm::inverse(obj.modelMatrix * obj.nodeGlobalMatrix[prim.nodeIndex]));
            
            ddSSBOptr[m_drawDataOffset]={obj.instanceID, (unsigned)prim.morphPositions.size(), 
                                         (morphWeightsOffsets.size()>(unsigned)prim.nodeIndex) ? morphWeightsOffsets[prim.nodeIndex] : -1,
                                         m_morphPositionsOffset,
                                         (skinOffsets.size()>(unsigned)prim.nodeIndex) ?  skinOffsets[prim.skinIndex] : -1,
                                         (unsigned)prim.vertices.size(),
                                         nodeMatrixBaseOffset+prim.nodeIndex, materialDefaultSlot, normalMat
                                        };
            

            for(std::vector<glm::vec3>& morphPositions : prim.morphPositions){
                memcpy(mpSSBOptr + m_morphPositionsOffset, morphPositions.data(), morphPositions.size()* sizeof(glm::vec3));
                m_morphPositionsOffset+=morphPositions.size();
            }
            /*
            std::vector<unsigned int> ind = prim.indices;
            for(unsigned i = 0; i<ind.size();i++){
                indexPtr[m_indexCount++] = ind[i] + vboOffset;
            }*/
            
            unsigned localVertexIndex = 0;
            
            for(const Vertex3D& vertex: prim.vertices){
                minPos = glm::min(minPos, vertex.pos);
                maxPos = glm::max(maxPos, vertex.pos);
                Vertex3D currentVertex;
                currentVertex = vertex;
                currentVertex.drawID = m_drawDataOffset;
                currentVertex.vertexIndex = localVertexIndex++;
                m_Buff[vboOffset++] = currentVertex;
            }
            m_drawDataOffset++;
        }
        m_instanceCount++;
    }
    indexPtr = std::copy(OpaqueMask.begin(), OpaqueMask.end(),indexPtr);
    indexPtr = std::copy(blend.begin(), blend.end(),indexPtr);
    m_OpaqueSize = OpaqueMask.size();
    m_BlendSize = blend.size();
    // After fill loop, before feedback draw:
    
    //std::cout << "Vertex buffer size: " << (vboOffset)*sizeof(Vertex3D) <<std::endl;
    /*
    glUnmapNamedBuffer(m_VBO);
    glUnmapNamedBuffer(m_IBO);
    glUnmapNamedBuffer(m_ModelMatricesSSBO);
    glUnmapNamedBuffer(m_MorphPositionsSSBO);
    glUnmapNamedBuffer(m_JointMatricesSSBO);
    glUnmapNamedBuffer(m_MorphWeightsSSBO);
    glUnmapNamedBuffer(m_NodeMatricesSSBO);*/
    //Objects3DToRender.clear();
    Lights.clear();
    /////////////////////
    
    /*if(firstFlush){
        std::cout << "sizeof(Vertex3D) = " << sizeof(Vertex3D) << "\n";
        std::cout << "Total VBO data = " << (float)vboOffset * sizeof(Vertex3D) / (1024*1024) << "MB\n";
        std::cout << "Total IBO data = " << (float)m_indexCount * sizeof(unsigned) / (1024*1024) << "MB\n";
        std::cout << "Total vertices: " << vboOffset << "\n";
        std::cout << "Total indices: " << m_indexCount << "\n";
        std::cout << "Ratio: " << (float)m_indexCount / vboOffset << "\n";
        firstFlush=false;
        std::cout << "Flushed Once" << std::endl;
        
    }*/
    glFlushMappedNamedBufferRange(m_VBO, 0, vboOffset * sizeof(Vertex3D));
    glFlushMappedNamedBufferRange(m_IBO, 0, (OpaqueMask.size()+blend.size()) * sizeof(unsigned int));
    glFlushMappedNamedBufferRange(m_ModelMatricesSSBO, 0, m_instanceCount * sizeof(glm::mat4));
    glFlushMappedNamedBufferRange(m_MorphPositionsSSBO, 0, m_morphPositionsOffset * sizeof(glm::vec3));
    glFlushMappedNamedBufferRange(m_JointMatricesSSBO, 0, m_jointOffset * sizeof(glm::mat4));
    glFlushMappedNamedBufferRange(m_MorphWeightsSSBO, 0, m_morphWeightsOffset * sizeof(float));
    glFlushMappedNamedBufferRange(m_NodeMatricesSSBO, 0, m_nodeMatrixOffset * sizeof(glm::mat4));
    glFlushMappedNamedBufferRange(m_MaterialsSSBO, 0, m_materialOffset * sizeof(Material));
    glFlushMappedNamedBufferRange(m_DrawDataSSBO, 0, m_drawDataOffset * sizeof(DrawData));
    DepthPass();
    LightCulling();
    glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT);
    ForwardPass();
}
void Renderer3D::DepthPass(){
    glDepthMask(GL_TRUE);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
    glClear(GL_DEPTH_BUFFER_BIT);
    
    m_DepthShader->Use();
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, m_ModelMatricesSSBO);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, m_MorphPositionsSSBO);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 2, m_JointMatricesSSBO);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 3, m_MorphWeightsSSBO);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 4, m_NodeMatricesSSBO);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 6, m_DrawDataSSBO);
    Camera cam = Engine::getInstance().camera;
    glm::mat4 viewMat = cam.GetView3D();

    glUniformMatrix4fv(m_DepthShader->getUniform("proj_matrix"), 1,GL_FALSE,glm::value_ptr(cam.GetProj3D()));
    glUniformMatrix4fv(m_DepthShader->getUniform("vw_matrix"),1,GL_FALSE, glm::value_ptr(viewMat));
    glBindVertexArray(m_VAO);
    glDrawElements(GL_TRIANGLES, m_OpaqueSize, GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);
    glColorMask(GL_TRUE,GL_TRUE,GL_TRUE,GL_TRUE);

}
void Renderer3D::ResetLightIndexCounter()
{
    GLuint zero = 0;

    glNamedBufferSubData(
        m_LightIndexAllocatorSSBO,
        0,
        sizeof(GLuint),
        &zero
    );
}
void Renderer3D::LightCulling(){
    ResetLightIndexCounter();
    constexpr GLuint TILE_SIZE = 16;

    GLuint tilesX = (window_size.x  + TILE_SIZE - 1) / TILE_SIZE;
    GLuint tilesY = (window_size.y + TILE_SIZE - 1) / TILE_SIZE;
    Camera cam = Engine::getInstance().camera;
    m_LightCullingShader->Use();
    glBindBufferBase(GL_UNIFORM_BUFFER, 7, m_LightsUBO);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 8, m_TileInfoSSBO);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 9, m_TileLightIndicesSSBO);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 10, m_LightIndexAllocatorSSBO);
    glUniformMatrix4fv(
        m_LightCullingShader->getUniform("uViewMatrix"),
        1,
        GL_FALSE,
        glm::value_ptr(cam.GetView3D())
    );

    glUniformMatrix4fv(
        m_LightCullingShader->getUniform("uProjectionMatrix"),
        1,
        GL_FALSE,
        glm::value_ptr(cam.GetProj3D())
    );
    glUniform1ui(
        m_LightCullingShader->getUniform("uTilesX"),
        tilesX
    );

    glUniform1ui(
        m_LightCullingShader->getUniform("uLightCount"),
        m_LightCount
    );
    glUniform2f(
        m_LightCullingShader->getUniform("uScreenSize"),
        static_cast<float>(window_size.x),
        static_cast<float>(window_size.y)
    );
    glUniform1f(
        m_LightCullingShader->getUniform("uNearPlane"),
        cam.znear3D
    );
    glBindTextureUnit(0, m_DepthTexture);

    glDispatchCompute(tilesX, tilesY, 1);
}
void Renderer3D::ForwardPass(){   

    m_Shader->Use();
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, m_ModelMatricesSSBO);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, m_MorphPositionsSSBO);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 2, m_JointMatricesSSBO);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 3, m_MorphWeightsSSBO);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 4, m_NodeMatricesSSBO);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 5, m_MaterialsSSBO);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 6, m_DrawDataSSBO);
    glBindBufferBase(GL_UNIFORM_BUFFER, 7, m_LightsUBO);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 8, m_TileInfoSSBO);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 9, m_TileLightIndicesSSBO);
    
    
    Camera cam = Engine::getInstance().camera;
    glm::mat4 viewMat = cam.GetView3D();
    //glm::vec3 camForward=cam.GetForward();
    //camForward.x *=-1;
    //camForward.y *=-1;
    //camForward.z *=-1;
    
    //glm::vec3 lightDir = glm::normalize(camForward);
    //glm::vec3 lightColor =  glm::vec3(1.f, 1.f, 1.f);

    
    //glm::vec3 lightPos = cam.position3D;

    /*glm::mat4 lightView = glm::lookAt(lightPos, sceneCenter, 
                                    glm::vec3(0.0f, -1.0f, 0.0f));
    glm::mat4 lightProj = glm::ortho(-sceneRadius, sceneRadius,
                                    -sceneRadius, sceneRadius,
                                    0.1f, sceneRadius * 4.0f);
    */

    //printf("%f %f %f\n", camForward.x, camForward.y, camForward.z);
    glUniformMatrix4fv(m_uProjMatrix, 1,GL_FALSE,glm::value_ptr(cam.GetProj3D()));
    glUniformMatrix4fv(m_uVwMatrix,1,GL_FALSE, glm::value_ptr(viewMat));

    
    glUniform1i(m_uLightCount, m_LightCount);
    glUniform3fv(m_uViewPos, 1, glm::value_ptr(cam.position3D));
    glUniform1f(m_uAmbientStrength, 0.2);
    glUniform1ui(m_uTilesX, m_TilesX);
    glBindVertexArray(m_VAO);
    /*if (m_timerQueryReady) {
        GLuint64 elapsed;
        glGetQueryObjectui64v(m_timerQuery[1 - m_timerQueryIndex], 
                            GL_QUERY_RESULT, &elapsed);
        static int fc = 0;
        //if (fc++ % 60 == 0)
        //    std::cout << "GPU draw time: " << elapsed / 1000000.0f << "ms\n";
    }*/
    //glBeginQuery(GL_TIME_ELAPSED, m_timerQuery[m_timerQueryIndex]);
    
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glDisable(GL_BLEND);
    ///////////
    glDepthMask(GL_TRUE);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_EQUAL);

    glDrawElements(GL_TRIANGLES, m_OpaqueSize, GL_UNSIGNED_INT, NULL);
    
    //glDepthMask(GL_FALSE);
    //glEnable(GL_SAMPLE_ALPHA_TO_COVERAGE);
    glDisable(GL_CULL_FACE);

    glDepthFunc(GL_LEQUAL);
    glDepthMask(GL_FALSE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    glDrawElements(GL_TRIANGLES, m_BlendSize, GL_UNSIGNED_INT, (void*)(m_OpaqueSize*sizeof(unsigned)));
    glDepthMask(GL_TRUE);
    
    m_fence= glFenceSync(GL_SYNC_GPU_COMMANDS_COMPLETE, 0);


    for(Object3D& obj : Objects3DToRender){
        for(int i=0;i<4 ;i++){
            TextureManager::getInstance().releaseRef(obj.TextureIDs[i]);
        }
    }
    Objects3DToRender.clear();

    glBindVertexArray(0);
    
    glUseProgram(0);
    
}
