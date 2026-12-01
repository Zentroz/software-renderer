#include"renderer.h"

#include<list>
#include<algorithm>

#include<render/render_functions.h>

vec3 lightPosition = { 6, 4.5, -6 };
constexpr uint32_t wireframeColor = Green;

Renderer::Renderer() : output(nullptr), depth(0, 0), camera({ 0, 0, 0 }, 0, 0, 0, 0.1f, 50.0f), lightCamera(lightPosition, 0, 0, 60, 0.1f, 50.0f), renderWireframes(false) {
	lightCamera.forward = lightPosition.Normalized() * -1;
	lightCamera.isOrthographic = true;
}
Renderer::~Renderer() {}

void Renderer::SetOuputTexture(ColorTexture2D* output) {
	this->output = output;

	lightCamera.screenWidth = output->width;
	lightCamera.screenHeight = output->height;

	if (depth.width != output->width || depth.height != output->height) {
		depth.Release();
		depth = DepthImage2D(output->width, output->height);
	}
	if (shadowDepth.width != output->width || shadowDepth.height != output->height) {
		shadowDepth.Release();
		shadowDepth = DepthImage2D(output->width, output->height);
	}
}

void Renderer::SubmitMesh(const std::shared_ptr<Mesh> mesh, const std::shared_ptr<ColorTexture2D> texture, const mat4x4& translation) {
	if (mesh != nullptr) {
		CreateRasterTriangles(*mesh, texture, translation, lightCamera, false, trianglesForShadowDepth);
		CreateRasterTriangles(*mesh, texture, translation, camera, true, trianglesToRaster);
	}
}

void Renderer::Render() {
	ShadowPassRaster(shadowDepth);
	ColorPassRaster(&shadowDepth);
}

void Renderer::CreateRasterTriangles(const Mesh& mesh, const std::shared_ptr<ColorTexture2D> texture, const mat4x4& translation, const Camera& camera, bool createMeshRasterData, std::vector<Triangle>& outTriangles) {
	const auto vertices = mesh.vertices;
	const auto indices = mesh.indices;

	int triangleCount = indices.size() / 3;

	mat4x4 viewMat = camera.GetViewMatrix();
	mat4x4 projMat = camera.GetProjectionMatrix();

	size_t startIndex = trianglesToRaster.size();

	for (size_t i = 0; i < triangleCount; i++) {
		int baseIndex = i * 3;
		int iA = indices[baseIndex], iB = indices[baseIndex + 1], iC = indices[baseIndex + 2];
		Vertex vA = vertices[iA], vB = vertices[iB], vC = vertices[iC];

		// Applying translation
		vec4 translatedVertA = MultiplyMatrixVector({ vA.position.x, vA.position.y, vA.position.z, 1.0f }, translation);
		vec4 translatedVertB = MultiplyMatrixVector({ vB.position.x, vB.position.y, vB.position.z, 1.0f }, translation);
		vec4 translatedVertC = MultiplyMatrixVector({ vC.position.x, vC.position.y, vC.position.z, 1.0f }, translation);

		// Back-Face culling
		vec3 normal; vec3 lineA, lineB;
		lineA = (translatedVertB - translatedVertA).ToVec3();
		lineB = (translatedVertC - translatedVertA).ToVec3();
		normal = CrossProduct(lineA, lineB).Normalized();

		vec3 vertAPos = translatedVertA.ToVec3();
		vec3 directionFromCam = vertAPos - camera.position;
		float dotProduct = DotProduct(normal, directionFromCam);

		// Discard triangle if not in vision and facing camera
		if (dotProduct > 0.0f) continue;

		// Applying view transform
		vec4 viewVertA = MultiplyMatrixVector(translatedVertA, viewMat);
		vec4 viewVertB = MultiplyMatrixVector(translatedVertB, viewMat);
		vec4 viewVertC = MultiplyMatrixVector(translatedVertC, viewMat);

		Triangle viewTriangle = {
			{ viewVertA.ToVec3(), vA.normal, vA.uv, 0, vA.color },
			{ viewVertB.ToVec3(), vB.normal, vB.uv, 0, vB.color },
			{ viewVertC.ToVec3(), vC.normal, vC.uv, 0, vC.color },
		};

		// Basic phong lighting
		vec3 dirFromLightA = camera.position + lightPosition - vertAPos;
		float nDotLA = DotProduct(normal, dirFromLightA.Normalized());

		vec3 dirFromLightB = camera.position + lightPosition - translatedVertB.ToVec3();
		float nDotLB = DotProduct(normal, dirFromLightB.Normalized());

		vec3 dirFromLightC = camera.position + lightPosition - translatedVertC.ToVec3();
		float nDotLC = DotProduct(normal, dirFromLightC.Normalized());

		// Clipping triangles that are out of view
		Triangle clippedTriangles[2];
		int nClippedTriangles = TriangleClipAgainstPlane({ 0.0f, 0.0f, 0.1f }, { 0.0f, 0.0f, 1.0f }, viewTriangle, clippedTriangles[0], clippedTriangles[1]);

		for (size_t t = 0; t < nClippedTriangles; t++)
		{
			vec4 projVertA = MultiplyMatrixVector({ clippedTriangles[t].a.position.x, clippedTriangles[t].a.position.y, clippedTriangles[t].a.position.z, 1.0f }, projMat);
			vec4 projVertB = MultiplyMatrixVector({ clippedTriangles[t].b.position.x, clippedTriangles[t].b.position.y, clippedTriangles[t].b.position.z, 1.0f }, projMat);
			vec4 projVertC = MultiplyMatrixVector({ clippedTriangles[t].c.position.x, clippedTriangles[t].c.position.y, clippedTriangles[t].c.position.z, 1.0f }, projMat);

			float aW = projVertA.w;
			float bW = projVertB.w;
			float cW = projVertC.w;

			projVertA = projVertA / projVertA.w;
			projVertB = projVertB / projVertB.w;
			projVertC = projVertC / projVertC.w;

			vec3 rasterPositionA = { (projVertA.x + 1.0f) * 0.5f * output->width, (projVertA.y + 1.0f) * 0.5f * output->height, projVertA.z };
			vec3 rasterPositionB = { (projVertB.x + 1.0f) * 0.5f * output->width, (projVertB.y + 1.0f) * 0.5f * output->height, projVertB.z };
			vec3 rasterPositionC = { (projVertC.x + 1.0f) * 0.5f * output->width, (projVertC.y + 1.0f) * 0.5f * output->height, projVertC.z };

			outTriangles.push_back({
				{ rasterPositionA, viewTriangle.a.normal, viewTriangle.a.uv, aW, nDotLA, viewTriangle.a.color },
				{ rasterPositionB, viewTriangle.b.normal, viewTriangle.b.uv, bW, nDotLB, viewTriangle.b.color },
				{ rasterPositionC, viewTriangle.c.normal, viewTriangle.c.uv, cW, nDotLC, viewTriangle.c.color },
			});
		}
	}

	size_t endIndex = trianglesToRaster.size();
	if (createMeshRasterData && endIndex > startIndex) {
		meshRasterData.push_back({
			.trianglesStartIndex = startIndex,
			.trianglesEndIndex = endIndex,
			.modelMat = translation,
			.texture = texture
		});
	}
}

void Renderer::ShadowPassRaster(DepthImage2D& depthWrite) {
	shadowDepth.Clear(1.0f);
	mat4x4 mat = {};

	for (auto& tri : trianglesForShadowDepth) {
		RasterizeTriangleBoundingBox(tri, nullptr,
			mat, mat, mat, mat, mat, mat,
			nullptr, nullptr, &depthWrite, nullptr);
	}

	trianglesForShadowDepth.clear();
}
const float ambient = 0.35f;
uint32_t FragFunction(const FragFuncParameters& params) {
	float light = ambient + (1.0f - ambient) * params.nDotL * params.shadow;
	return RGBTOUINT(static_cast<uint8_t>(255 * light), static_cast<uint8_t>(255 * light), 0);
}
void Renderer::ColorPassRaster(const DepthImage2D* shadowDepthRead) {
	depth.Clear(1.0f);

#pragma region TriangleDepthSort
	/*
	// Sorting triangles based on z distance
	std::sort(trianglesToRaster.begin(), trianglesToRaster.end(), [](Triangle& a, Triangle& b) {
		float zA = (a.a.z + a.b.z + a.c.z) / 3.0f;
		float zB = (b.a.z + b.b.z + b.c.z) / 3.0f;

		return zA > zB;
	});*/
#pragma endregion

	mat4x4 cameraMat = camera.GetViewMatrix() * camera.GetProjectionMatrix();
	mat4x4 invCameraMat = cameraMat;
	invCameraMat.Invert();

	mat4x4 lightMat = lightCamera.GetViewMatrix() * lightCamera.GetProjectionMatrix();
	mat4x4 invLightMat = lightMat;
	invLightMat.Invert();

	for (size_t m = 0; m < meshRasterData.size(); m++)
	{
		const auto& mesh = meshRasterData[m];

		int triangleCount = trianglesToRaster.size();
		for (size_t i = mesh.trianglesStartIndex; i < mesh.trianglesEndIndex; i++)
		{
			// Clipping triangles outside of screen
			Triangle clipped[2];
			std::list<Triangle> triangleList;
			triangleList.push_back(trianglesToRaster[i]);
			int newTriangleCount = 1;

			for (size_t p = 0; p < 4; p++)
			{
				int nTrisToAdd = 0;
				while (newTriangleCount > 0) {
					Triangle testTriangle = triangleList.front();
					triangleList.pop_front();
					newTriangleCount--;

					switch (p) {
					case 0: nTrisToAdd = TriangleClipAgainstPlane({ 0.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f }, testTriangle, clipped[0], clipped[1]); break;
					case 1: nTrisToAdd = TriangleClipAgainstPlane({ 0.0f, (float)output->height - 1.0f, 0.0f }, { 0.0f, -1.0f, 0.0f }, testTriangle, clipped[0], clipped[1]); break;
					case 2: nTrisToAdd = TriangleClipAgainstPlane({ 0.0f, 0.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }, testTriangle, clipped[0], clipped[1]); break;
					case 3: nTrisToAdd = TriangleClipAgainstPlane({ (float)output->width - 1.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, testTriangle, clipped[0], clipped[1]); break;
					}

					for (size_t w = 0; w < nTrisToAdd; w++)
						triangleList.push_back(clipped[w]);
				}

				newTriangleCount = triangleList.size();
			}

			mat4x4 modelMat = mesh.modelMat;
			mat4x4 invModelMat = modelMat; invModelMat.Invert();

			// Drawing triangles
			for (auto& tri : triangleList) {
				if (renderWireframes) {
					DrawLine(tri.a.position.x, tri.a.position.y, tri.b.position.x, tri.b.position.y, wireframeColor, *output);
					DrawLine(tri.b.position.x, tri.b.position.y, tri.c.position.x, tri.c.position.y, wireframeColor, *output);
					DrawLine(tri.c.position.x, tri.c.position.y, tri.a.position.x, tri.a.position.y, wireframeColor, *output);
				}
				else {
					RasterizeTriangleBoundingBox(tri, mesh.texture.get(),
						modelMat, invModelMat,
						cameraMat, invCameraMat,
						lightMat, invLightMat,
						&FragFunction, output, &depth, &shadowDepth
					);
				}
			}
		}
	}

	meshRasterData.clear();
	trianglesToRaster.clear();
}