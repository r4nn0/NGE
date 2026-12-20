#pragma once
#include <GL/glew.h>
#include <string>
#include <unordered_map>
#include <vector>
#include <cstdint>
#include <chrono>
#include <glm/glm.hpp>

struct TextureInfo {
    GLuint textureID;
    uint64_t bindlessHandle;
    int width;
    int height;
    int mipLevels;
    size_t memorySize;
    std::chrono::steady_clock::time_point lastAccess;
    int refCount;
    bool isResident;
};

class TextureManager {
public:
    static TextureManager& getInstance();
    
    int loadTexture(const char* path, bool generateMips = true);
    
    int loadTextureFromMemory(const unsigned char* data, size_t size, const std::string& key, bool generateMips = true, 
                             int width = 0, int height = 0, int components = 0);
    
    uint64_t getTextureHandle(int textureID);
    
    GLuint getGLTextureID(int textureID);
    
    void touchTexture(int textureID);
    void addRef(int textureID);
    void releaseRef(int textureID);
    void cleanupUnusedTextures();
    const TextureInfo* getTextureInfo(int textureID) const;
    void setMemoryBudget(size_t budget);
    size_t getCurrentMemoryUsage() const;
    
    
    void shutdown();
    int getTextureCount();
private:
    TextureManager();
    ~TextureManager();
    TextureManager(const TextureManager&) = delete;
    TextureManager& operator=(const TextureManager&) = delete;
    int createTexture(GLuint glTexture, int width, int height, int mipLevels, size_t memorySize);
    
    void generateMipmaps(GLuint texture, int width, int height);
    
    size_t calculateMemorySize(int width, int height, int mipLevels);
    
    void evictTexturesIfNeeded();
    
    std::unordered_map<int, TextureInfo> m_textures;
    std::unordered_map<std::string, int> m_pathToID;
    int m_nextID;
    
    size_t m_memoryBudget;
    size_t m_currentMemoryUsage;
};