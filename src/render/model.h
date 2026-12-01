#pragma once

#include<vector>
#include<core/math.h>
#include<core/assets.h>

class Model {
public:
	Model(const char* filePath);
	Model(const Model& model);
	~Model() = default;

	const std::shared_ptr<Mesh> GetMesh(int index) const { return m_Meshes[index]; }
	size_t GetMeshCount() const { return m_Meshes.size(); }

private:
	std::vector<std::shared_ptr<Mesh>> m_Meshes;

private:
	void LoadFromObj(const char* filePath);
};