#pragma once

#include<vector>

#include<core/math.h>
#include<core/assets.h>
#include<render/model.h>

struct Camera {
	Camera(vec3 position, float screenWidth, float screenHeight, float FOV, float nearPlane, float farPlane)
		: position(position), forward({ 0, 0, 1 }), up({ 0, 1, 0 }), 
		screenWidth(screenWidth), screenHeight(screenHeight), 
		nearPlane(nearPlane), farPlane(farPlane), fov(FOV), isOrthographic(false)
	{
	}

	// Transform
	vec3 position;
	vec3 forward;
	vec3 up;

	// Screen
	float screenWidth, screenHeight;
	float nearPlane, farPlane;
	float fov;
	bool isOrthographic;

	mat4x4 GetViewMatrix() const {
		return ViewLookAtMatrix(position, up, forward);
	}
	mat4x4 GetProjectionMatrix() const {
		if (isOrthographic) {
			float halfH = 5.0f;
			float halfW = halfH * (screenWidth / screenHeight);
			return OrthographicProjectionMatrix(halfH, -halfH, -halfW, halfW, nearPlane, farPlane);
		}

		return ProjectionMatrix(fov, screenWidth / screenHeight, nearPlane, farPlane);
	}
};

class Renderer {
public:
	Renderer();
	~Renderer();

	void SetOuputTexture(ColorTexture2D* output);
	void SetCamera(Camera camera) { this->camera = camera; }

	void SubmitMesh(const std::shared_ptr<Mesh> mesh, const std::shared_ptr<ColorTexture2D> texture, const mat4x4& translation);
	void Render();

private:
	void CreateRasterTriangles(const Mesh& mesh, const std::shared_ptr<ColorTexture2D> texture, const mat4x4& translation, const Camera& camera, bool createMeshRasterData, std::vector<Triangle>& outTriangles);

	void ShadowPassRaster(DepthImage2D& depthWrite);
	void ColorPassRaster(const DepthImage2D* shadowDepthRead);

public:
	bool renderWireframes;

private:
	struct MeshRasterData {
		size_t trianglesStartIndex;
		size_t trianglesEndIndex;
		mat4x4 modelMat;
		const std::shared_ptr<ColorTexture2D> texture;
	};

	ColorTexture2D* output;
	DepthImage2D depth;
	DepthImage2D shadowDepth;

	Camera camera;
	Camera lightCamera;

	std::vector<MeshRasterData> meshRasterData;
	std::vector<Triangle> trianglesToRaster;
	std::vector<Triangle> trianglesForShadowDepth;
};