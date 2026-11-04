#pragma once

#include<vector>
#include<core/math.h>

class Model {
public:
	Model(const char* filePath);
	Model(const Model& model);
	~Model() = default;

	const std::vector<vec3> GetVertices() const { return m_Vertices; }
	const std::vector<uint32_t> GetIndices() const { return m_Indices; }

	size_t GetVerticesCount() const { return m_Vertices.size(); }
	size_t GetIndicesCount() const { return m_Indices.size(); }

private:
	std::vector<vec3> m_Vertices;
	std::vector<vec3> m_Normals;
	std::vector<vec2> m_UVs;
	std::vector<uint32_t> m_Indices;

private:
	void LoadFromObj(const char* filePath);
};