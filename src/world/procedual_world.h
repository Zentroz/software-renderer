#pragma once

#include<memory>
#include<unordered_map>

#include<core/assets.h>
#include<core/math.h>

class ProcedualWorld {
public:
	ProcedualWorld();
	~ProcedualWorld() = default;

	std::shared_ptr<Mesh> GetMesh() { return mesh; }

	void GenerateMesh();

private:
	std::shared_ptr<Mesh> mesh;
	//std::unordered_map<vec2, std::shared_ptr<Mesh>> m_Meshes;
};