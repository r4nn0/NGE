#ifndef RENDERER3D_H
#define RENDERER3D_H

#include "RendererTemplate.h"
class Renderer3D : public RendererTemplate{
public:
    Renderer3D();
    ~Renderer3D();
    
    void AddLight(Light&);
    void SetDepthTexture(unsigned texture){ m_DepthTexture = texture;}
    void Render(Entity&);
    void LoadShader(Shader*) override;
    void flush() override;
    
    
private:
    void DepthPass();
    void LightCulling();
    void ForwardPass();
    unsigned m_DepthTexture;
    unsigned m_OpaqueSize, m_BlendSize;
    GLuint m_timerQuery[2] = {};
    int    m_timerQueryIndex = 0;
    bool   m_timerQueryReady = false;
    unsigned m_LightCount;
    Shader* m_DepthShader;
    Shader* m_LightCullingShader;
    unsigned int vboOffset, m_indexCount, m_instanceCount, m_morphPositionsOffset, m_jointOffset, m_morphWeightsOffset, m_nodeMatrixOffset, m_materialOffset, m_drawDataOffset;
    unsigned int  m_ModelMatricesSSBO, m_MorphPositionsSSBO,m_JointMatricesSSBO, m_MorphWeightsSSBO, m_NodeMatricesSSBO, m_MaterialsSSBO, m_DrawDataSSBO, m_LightsUBO, m_TileInfoSSBO, m_TileLightIndicesSSBO;
    
    GLuint m_LightIndexAllocatorSSBO = 0;

    GLuint m_TilesX = 0;
    GLuint m_TilesY = 0;

    static constexpr GLuint TILE_SIZE = 16;
    static constexpr GLuint MAX_LIGHTS_PER_TILE = 100;

    void ResetLightIndexCounter();

    void *m_vboBase, *m_indexBase, *m_mmSSBOBase, *m_mpSSBOBase, *m_jmSSBOBase, *m_mwSSBOBase, *m_nmSSBOBase, *m_materialSSBOBase, *m_ddSSBOBase, *m_LightUBOBase;
    GLsync m_fence;


    glm::mat4 m_lightSpaceMatrix;
    

    // Window size — needed to size the feedback FBO at 1/4 resolution
    glm::vec2 window_size;

    GLint m_uProjMatrix = -1;
    GLint m_uVwMatrix = -1;
    GLint m_uLightCount= -1;
    GLint m_uViewPos = -1;
    GLint m_uAmbientStrength = -1;
    GLint m_uTilesX = -1;

    std::vector<unsigned> OpaqueIndices, BlendIndices;
    bool updateIndices, firstFlush;
    std::vector<std::reference_wrapper<Object3D>> Objects3DToRender;
    std::vector<GPULight> Lights;
};

#endif // RENDERER2D_H