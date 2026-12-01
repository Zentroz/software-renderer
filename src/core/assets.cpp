#include"assets.h"

#define STB_IMAGE_IMPLEMENTATION
#include<stb/stb_image.h>
std::shared_ptr<ColorTexture2D> LoadTexture(const std::string& path) {
    int width, height, channels;
    uint8_t* pixels = stbi_load(path.c_str(), &width, &height, &channels, 4);
    uint32_t* newPixels = new uint32_t[width * height];

    for (size_t y = 0; y < height; y++)
    {
        for (size_t x = 0; x < width; x++)
        {
            size_t base = (y * width + x) * 4;
            newPixels[y * width + x] = RGBTOUINT(pixels[base], pixels[base + 1], pixels[base + 2]);
        }
    }

    delete[] pixels;

    return std::make_shared<ColorTexture2D>(width, height, newPixels);
}