#include "VTSystem.h"
void VTSystem::Initialize()
{
    glCreateTextures(
        GL_TEXTURE_2D_ARRAY,
        1,
        &m_PhysicalCache
    );

    glTextureStorage3D(
        m_PhysicalCache,
        1,
        GL_RGBA8,
        PAGE_SIZE,
        PAGE_SIZE,
        CACHE_PAGE_COUNT
    );

    glTextureParameteri(
        m_PhysicalCache,
        GL_TEXTURE_MIN_FILTER,
        GL_LINEAR
    );

    glTextureParameteri(
        m_PhysicalCache,
        GL_TEXTURE_MAG_FILTER,
        GL_LINEAR
    );

    glTextureParameteri(
        m_PhysicalCache,
        GL_TEXTURE_WRAP_S,
        GL_CLAMP_TO_EDGE
    );

    glTextureParameteri(
        m_PhysicalCache,
        GL_TEXTURE_WRAP_T,
        GL_CLAMP_TO_EDGE
    );
}
void VTSystem::LoadTexture(const char* path){
    int width, height, channels;
    unsigned char* pixels = stbi_load(path, &width, &height, &channels);
    if( width % PAGE_SIZE != 0 || height % PAGE_SIZE != 0){
        std::cerr << "Texutre dimensions must be multiples of: " << PAGE_SIZE << std::endl;
        stbi_image_free(pixels);
        return;
    }
    const unsigned pagesX = width / PAGE_SIZE;
    const unsigned pagesY = height / PAGE_SIZE;
    const unsigned bytesPerPixel = 4;
    const unsigned bytesPerPage = PAGE_SIZE * PAGE_SIZE * bytesPerPage;
    VTexHeader header {};
    header.magic = 'V' | ('T'<<8) | ('E' << 16) | ('X' << 24);
    header.version = 1;
    header.width = width;
    header.height = height;
    header.pageWidth = PAGE_SIZE;
    header.pageHeight = PAGE_SIZE;
    header.bytesPerPage = bytesPerPage;
    header.pagesX = pagesX;
    header.pagesY = pagesY;
    header.format = 1;
    std::string outfile = path;
    outfile+=".vtex";
    std::ofstream file( outfile, std::ios::binary);
    file.write(
        reinterpret_cast<const char*>(&header),
        sizeof(header)
    );
    std::vector<unsigned char> page(bytesPerPage);
    for (uint32_t pageY = 0;pageY < pagesY;++pageY){
        for (uint32_t pageX = 0;pageX < pagesX;++pageX){
            for (uint32_t y = 0;y < PAGE_SIZE;++y){
                const uint32_t sourceY = pageY * PAGE_SIZE + y;

                const uint32_t sourceX = pageX * PAGE_SIZE;

                const unsigned char* source = pixels + (sourceY * width + sourceX) * bytesPerPixel;

                unsigned char* destination = page.data() + y * PAGE_SIZE * bytesPerPixel;

                std::memcpy(destination, source, PAGE_SIZE * bytesPerPixel);
            }

            file.write(reinterpret_cast<const char*>(page.data()), bytesPerPage);
        }
    }
    stbi_image_free(pixels);

}