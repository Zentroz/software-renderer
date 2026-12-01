#include"render_functions.h"

void UpscaleTextureNN(ColorTexture2D& src, ColorTexture2D& dst) {
    int scale = dst.width / src.width;

    for (int y = 0; y < src.height; y++)
    {
        const uint32_t* srcRow = &src.pixels[y * src.width];

        for (int sy = 0; sy < scale; sy++)
        {
            uint32_t* dstRow = &dst.pixels[(y * scale + sy) * dst.width];

            for (int x = 0; x < src.width; x++)
            {
                uint32_t c = srcRow[x];
                int dx = x * scale;

                for (int sx = 0; sx < scale; sx++)
                {
                    dstRow[dx + sx] = c;
                }
            }
        }
    }
}

void DrawLine(int x0, int y0, int x1, int y1, uint32_t color, ColorTexture2D& frame) {
	auto pixels = reinterpret_cast<uint32_t*>(frame.pixels);

	bool steep = std::abs(x0 - x1) < std::abs(y0 - y1);
	if (steep) {
		std::swap(x0, y0);
		std::swap(x1, y1);
	}

	if (x0 > x1) {
		std::swap(x0, x1);
		std::swap(y0, y1);
	}
	for (int x = x0; x <= x1; x++) {
		float t = (x - x0) / static_cast<float>(x1 - x0);
		int y = std::round(y0 + (y1 - y0) * t);

		if (steep) {
			if (x < 0 || x >= frame.height || y < 0 || y >= frame.width)
				continue;

			pixels[x * frame.width + y] = color;
		}
		else
		{
			if (x < 0 || x >= frame.width || y < 0 || y >= frame.height)
				continue;

			pixels[y * frame.width + x] = color;
		}
	}
}

inline float SignedTriangleArea(const vec2 a, const vec2 b, const vec2 c) {
    return ((b.y - a.y) * (b.x + a.x) + (c.y - b.y) * (c.x + b.x) + (a.y - c.y) * (a.x + c.x)) * 0.5f;
}
float LinearizeDepth(float depth)
{
    float near = 0.1;
    float far = 100.0;

    float linearDepth =
        (near * far) /
        (far - depth * (far - near));

    return (linearDepth - near) / (far - near);
}
void RasterizeTriangleBoundingBox(const Triangle& triangle, const ColorTexture2D* texture,
    const mat4x4& modelMatrix, const mat4x4& invModelMatrix,
    const mat4x4& cameraMatrix, const mat4x4& invCameraMatrix,
    const mat4x4& lightMatrix, const mat4x4& invLightMatrix,
    FragFunc frag, ColorTexture2D* frame, DepthImage2D* depth, DepthImage2D* shadowMap
) {
    vec2 a = { triangle.a.position.x, triangle.a.position.y };
    vec2 b = { triangle.b.position.x, triangle.b.position.y };
    vec2 c = { triangle.c.position.x, triangle.c.position.y };

    float totalArea = SignedTriangleArea(a, b, c);

    if (abs(totalArea) < 1.0)
        return;

    float invTotalArea = 1.0f / totalArea;

    float bbMinX = std::min(std::min(a.x, b.x), c.x);
    float bbMinY = std::min(std::min(a.y, b.y), c.y);
    float bbMaxX = std::max(std::max(a.x, b.x), c.x);
    float bbMaxY = std::max(std::max(a.y, b.y), c.y);

    int writeSizeX = 0, writeSizeY = 0;
    if (frame != nullptr) {
        writeSizeX = (int)frame->width;
        writeSizeY = (int)frame->height;
    }
    else if (depth != nullptr) {
        writeSizeX = (int)depth->width;
        writeSizeY = (int)depth->height;
    }

    int minX = std::max(0, (int)std::floor(bbMinX));
    int minY = std::max(0, (int)std::floor(bbMinY));
    int maxX = std::min(writeSizeX - 1, (int)std::ceil(bbMaxX));
    int maxY = std::min(writeSizeY - 1, (int)std::ceil(bbMaxY));

    float invWidth = 1.0f;
    float invHeight = 1.0f;

    float invWA = 1.0f / triangle.a.w;
    float invWB = 1.0f / triangle.b.w;
    float invWC = 1.0f / triangle.c.w;

    if (frame != nullptr) {
        invWidth = 1.0f / frame->width;
        invHeight = 1.0f / frame->height;
    }

    for (int y = minY; y <= maxY; ++y)
    {
        for (int x = minX; x <= maxX; ++x)
        {
            vec2 p = { x, y };

            float u = SignedTriangleArea(b, c, p) * invTotalArea;
            float v = SignedTriangleArea(c, a, p) * invTotalArea;
            float w = SignedTriangleArea(a, b, p) * invTotalArea;

            if (u < 0.0 || v < 0.0 || w < 0.0 || u > 1.0 || v > 1.0 || w > 1.0)
                continue;

            float z = u * triangle.a.position.z + v * triangle.b.position.z + w * triangle.c.position.z;

            if (depth != nullptr) {
                if (z >= depth->At(x, y)) continue;
                depth->Set(x, y, z);
            }

            float interpW = u * (1.0f / triangle.a.w) + v * (1.0f / triangle.b.w) + w * (1.0f / triangle.c.w);
            if (frame != nullptr) {
                if (frag == nullptr) {

                    // Interpolating vertex colors
                    uint8_t rA = RGB_UNPACK_R(triangle.a.color), rB = RGB_UNPACK_R(triangle.b.color), rC = RGB_UNPACK_R(triangle.c.color);
                    uint8_t gA = RGB_UNPACK_G(triangle.a.color), gB = RGB_UNPACK_G(triangle.b.color), gC = RGB_UNPACK_G(triangle.c.color);
                    uint8_t bA = RGB_UNPACK_B(triangle.a.color), bB = RGB_UNPACK_B(triangle.b.color), bC = RGB_UNPACK_B(triangle.c.color);

                    uint32_t color = RGBTOUINT(static_cast<uint8_t>(rA * u + rB * v + rC * w),
                        static_cast<uint8_t>(gA * u + gB * v + gC * w),
                        static_cast<uint8_t>(bA * u + bB * v + bC * w));

                    frame->Set(x, y, color);
                }
                else {
                    // Shadow Mapping

                    // Convert from screen to normalized device coordinate
                    vec4 ndc = { ((float)x * 2.0f * invWidth) - 1.0f, ((float)y * 2.0f * invHeight) - 1.0f, z, 1 };

                    // Perspective Undivide
                    float clipW = 1.0f / interpW;
                    vec4 clipPos = {
                        ndc.x * clipW,
                        ndc.y * clipW,
                        ndc.z * clipW,
                        clipW
                    };
                    
                    // Get object position from inverse of camera(View * Projection) matrix
                    vec4 objPos = MultiplyMatrixVector(clipPos, invCameraMatrix);
                    objPos = objPos / objPos.w;

                    // Project to light view
                    vec4 lightClip = MultiplyMatrixVector(objPos, lightMatrix);
                    // Perpsective divide
                    lightClip = lightClip / lightClip.w;
                    // 
                    float invLW = 1.0f / lightClip.w;
                    vec3 lightNdc = { lightClip.x * invLW, lightClip.y * invLW, lightClip.z * invLW };
                    // Calculate shadow map coordinates from light's normalized device coordinate
                    int sx = (int)((lightNdc.x * 0.5f + 0.5f) * (shadowMap->width - 1));
                    int sy = (int)((lightNdc.y * 0.5f + 0.5f) * (shadowMap->height - 1));

                    // Apply shadow if shadow map's depth is less than object's position depth from light's perspective
                    float shadow = 1.0f;
                    if (sx >= 0 && sx < shadowMap->width && sy >= 0 && sy < shadowMap->height) {
                        float shadowBias = 0.002f;
                        float storedDepth = shadowMap->At(sx, sy);
                        if ((lightNdc.z - shadowBias) > storedDepth)
                            shadow = 0.0f;
                    }

                    //vec2 uv = Interpolate(triangle.a.uv, triangle.b.uv, triangle.c.uv, u, v, w);
                    //float nDotL = Interpolate(triangle.a.nDotL, triangle.b.nDotL, triangle.c.nDotL, u, v, w);
                    vec2 uv = Interpolate(triangle.a.uv, triangle.b.uv, triangle.c.uv, u, v, w, invWA, invWB, invWC);
                    float nDotL = Interpolate(triangle.a.nDotL, triangle.b.nDotL, triangle.c.nDotL, u, v, w, invWA, invWB, invWC);

                    float lighting = std::max(0.15f, nDotL * shadow);

                    uint32_t color;

                    if (texture != nullptr) {
                        // Sampling texture
                        color = texture->At(uv.x * texture->width, uv.y * texture->height);

                    }
                    else {
                        color = RGBTOUINT(255, 255, 255);
                    }

                    // Applying lighting
                    uint8_t rA = RGB_UNPACK_R(color) * lighting, rB = RGB_UNPACK_R(color) * lighting, rC = RGB_UNPACK_R(color) * lighting;
                    uint8_t gA = RGB_UNPACK_G(color) * lighting, gB = RGB_UNPACK_G(color) * lighting, gC = RGB_UNPACK_G(color) * lighting;
                    uint8_t bA = RGB_UNPACK_B(color) * lighting, bB = RGB_UNPACK_B(color) * lighting, bC = RGB_UNPACK_B(color) * lighting;
                    
                    color = RGBTOUINT(static_cast<uint8_t>(Interpolate(rA, rB, rC, u, v, w)),
                        static_cast<uint8_t>(Interpolate(gA, gB, gC, u, v, w)),
                        static_cast<uint8_t>(Interpolate(bA, bB, bC, u, v, w)));

                    frame->Set(x, y, color);
                }
            }
        }
    }
}
void RasterizeTriangleBoundingBoxTextured(const Triangle& triangle, const ColorTexture2D& texture, ColorTexture2D& frame, DepthImage2D& depth) {
    vec2 a = { triangle.a.position.x, triangle.a.position.y };
    vec2 b = { triangle.b.position.x, triangle.b.position.y };
    vec2 c = { triangle.c.position.x, triangle.c.position.y };

    float totalArea = SignedTriangleArea(a, b, c);

    if (abs(totalArea) < 1.0)
        return;

    float invTotalArea = 1.0f / totalArea;

    float bbMinX = std::min(std::min(a.x, b.x), c.x);
    float bbMinY = std::min(std::min(a.y, b.y), c.y);
    float bbMaxX = std::max(std::max(a.x, b.x), c.x);
    float bbMaxY = std::max(std::max(a.y, b.y), c.y);

    int minX = std::max(0, (int)std::floor(bbMinX));
    int minY = std::max(0, (int)std::floor(bbMinY));
    int maxX = std::min((int)frame.width - 1, (int)std::ceil(bbMaxX));
    int maxY = std::min((int)frame.height - 1, (int)std::ceil(bbMaxY));

    for (int y = minY; y <= maxY; ++y)
    {
        for (int x = minX; x <= maxX; ++x)
        {
            vec2 p = { x, y };

            float u = SignedTriangleArea(b, c, p) * invTotalArea;
            float v = SignedTriangleArea(c, a, p) * invTotalArea;
            float w = SignedTriangleArea(a, b, p) * invTotalArea;

            if (u < 0.0 || v < 0.0 || w < 0.0 || u > 1.0 || v > 1.0 || w > 1.0)
                continue;

            float z = u * triangle.a.position.z + v * triangle.b.position.z + w * triangle.c.position.z;

            if (z >= depth.At(x, y)) continue;

            vec2 uv = triangle.a.uv * u + triangle.b.uv * v + triangle.c.uv * w;

            frame.Set(x, y, texture.At(uv.x * texture.width, (1.0f - uv.y) * texture.height));
            depth.Set(x, y, z);
        }
    }
}