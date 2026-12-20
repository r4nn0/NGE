#pragma once
#include <Core/Engine.h>
#include <cstring>
#include <stb_image.h>
class VTSystem
{
public:
    void Initialize();
    void LoadTexture(const char*);
    void LoadPage(const char*);
private:
    GLuint m_PhysicalCache;
    static constexpr uint32_t PAGE_SIZE = 256;
    static constexpr uint32_t CACHE_SIZE = 2048;
    static constexpr uint32_t CACHE_PAGES_X = CACHE_SIZE / PAGE_SIZE;
    static constexpr uint32_t CACHE_PAGES_Y = CACHE_SIZE / PAGE_SIZE;
    static constexpr uint32_t CACHE_PAGE_COUNT = CACHE_PAGES_X * CACHE_PAGES_Y;
};
struct VTexHeader{
    uint32_t magic;          // "VTEX"
    uint32_t version;

    uint32_t width;
    uint32_t height;

    uint32_t pageWidth;
    uint32_t pageHeight;

    uint32_t bytesPerPage;

    uint32_t pagesX;
    uint32_t pagesY;

    uint32_t format;
};
struct VTexture{
    uint32_t id;

    uint32_t width;
    uint32_t height;

    uint32_t pagesX;
    uint32_t pagesY;

    GLuint pageTable;
};