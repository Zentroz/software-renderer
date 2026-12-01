#pragma once

#include<iostream>
#include<vector>

#include<core/math.h>

struct ColorTexture2D {
public:
    size_t width;
    size_t height;
    uint32_t* pixels;

    ColorTexture2D() : width(0), height(0), pixels(nullptr) {}
    ColorTexture2D(int width, int height) : width(width), height(height), pixels(new uint32_t[width * height]) {}
    ColorTexture2D(int width, int height, uint32_t* pixels) : width(width), height(height), pixels(pixels) {}

    inline void Set(size_t pixelX, size_t pixelY, uint32_t color) {
        pixels[pixelY * width + pixelX] = color;
    }
    inline uint32_t At(size_t pixelX, size_t pixelY) const {
        return pixels[pixelY * width + pixelX];
    }
    void Clear(uint8_t r, uint8_t g, uint8_t b) {
        std::fill(pixels, pixels + (width * height), r << 16 | g << 8 | b);
    }

    void Release() {
        if (pixels != nullptr)
            delete[] pixels;
    }

private:
};

struct DepthImage2D {
    size_t width;
    size_t height;
    float* buffer;

    DepthImage2D() : width(0), height(0), buffer(nullptr) {}
    DepthImage2D(int width, int height) : width(width), height(height), buffer(nullptr) {
        if (width > 0 && height > 0) 
            buffer = new float[width * height];
    }
    DepthImage2D(int width, int height, float* buffer) : width(width), height(height), buffer(buffer) {}

    inline void Set(size_t x, size_t y, float depth) {
        buffer[y * width + x] = depth;
    }
    inline float At(size_t x, size_t y) {
        return buffer[y * width + x];
    }
    void Clear(float depth) {
        std::fill(buffer, buffer + (width * height), depth);
    }
    void Release() {
        if (buffer != nullptr)
            delete[] buffer;
    }
};

struct Vertex {
    vec3 position;
    vec3 normal;
    vec2 uv;
    uint32_t color;
};

struct Mesh {
    std::string name;
    std::vector<Vertex> vertices;
    std::vector<uint16_t> indices;
};

std::shared_ptr<ColorTexture2D> LoadTexture(const std::string& path);