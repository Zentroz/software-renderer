#pragma once

#include<iostream>

struct Frame {
public:
    size_t width;
    size_t height;
    uint8_t* pixels;

    Frame(int width, int height, uint8_t* pixels) : width(width), height(height), pixels(pixels), pixelsUint32(reinterpret_cast<uint32_t*>(pixels)) {}

    inline void Set(size_t pixelX, size_t pixelY, uint32_t color) {
        pixelsUint32[pixelY * width + pixelX] = color;
    }
    void Clear(uint8_t r, uint8_t g, uint8_t b) {
        std::fill(pixelsUint32, pixelsUint32 + (width * height), r << 16 | g << 8 | b);
    }

private:
    uint32_t* pixelsUint32;
};

struct DepthImage {
    size_t width;
    size_t height;
    float* buffer;

    inline void Set(size_t x, size_t y, float depth) {
        buffer[y * width + x] = depth;
    }
    void Clear(float depth) {
        std::fill(buffer, buffer + (width * height), depth);
    }
};