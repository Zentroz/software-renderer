#include"procedual_world.h"

#include<random>

ProcedualWorld::ProcedualWorld() {}

float GetNoise(float x, float y) {
	return (float)std::rand() / RAND_MAX;
}

void ProcedualWorld::GenerateMesh() {
	mesh = std::make_shared<Mesh>();

	int resolution = 1;
	float scale = 2;
	float size = 10;

	int vertexIndex = 0;

	for (size_t x = 0; x < size; x++)
	{
		for (size_t y = 0; y < size; y++)
		{
			float noise = GetNoise(x, y);
			float height = noise * 2.5f;

			vec3 position = vec3{ x * scale, height, y * scale };
			vec3 normal = { 0.0f, 0.0f, 0.0f };
			vec2 uv = { 0.0f, 0.0f };
			uint32_t color;

			if (height > 2)
				color = RGBTOUINT(220, 220, 225);
			else if (height > 1.25)
				color = RGBTOUINT(25, 200, 50);
			else
				color = RGBTOUINT(50, 50, 200);

			mesh->vertices.push_back({ position, normal, uv, color });

			if (x < size - 1 && y < size - 1) {
				mesh->indices.push_back(vertexIndex);
				mesh->indices.push_back(vertexIndex + 1);
				mesh->indices.push_back(vertexIndex + size);

				mesh->indices.push_back(vertexIndex + 1);
				mesh->indices.push_back(vertexIndex + size + 1);
				mesh->indices.push_back(vertexIndex + size);
			}

			vertexIndex++;
		}
	}
}