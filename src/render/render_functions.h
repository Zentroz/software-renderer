#pragma once

#include<core/math.h>
#include<core/assets.h>

struct FragFuncParameters {
	vec2 screenSize;
	vec2 uv;
	float nDotL;
	float shadow;
};

// Returns color packed into uint32
using FragFunc = uint32_t(*)(const FragFuncParameters& param);

// Nearest Neighbour
void UpscaleTextureNN(ColorTexture2D& src, ColorTexture2D& dst);

// Drawing
void DrawLine(int x0, int y0, int x1, int y1, uint32_t color, ColorTexture2D& frame);
void RasterizeTriangleBoundingBox(const Triangle& triangle, const ColorTexture2D* texture,
	const mat4x4& modelMatrix, const mat4x4& invModelMatrix, 
	const mat4x4& cameraMatrix, const mat4x4& invCameraMatrix, 
	const mat4x4& lightMatrix, const mat4x4& invLightMatrix,
	FragFunc frag, ColorTexture2D* frame, DepthImage2D* depth, DepthImage2D* shadowMap
);
void RasterizeTriangleBoundingBoxTextured(const Triangle& triangle, const ColorTexture2D& texture, ColorTexture2D& frame, DepthImage2D& depth);