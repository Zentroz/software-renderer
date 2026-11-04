#include"model.h"
#include<fstream>
#include<sstream>

Model::Model(const char* filePath) {
	LoadFromObj(filePath);
}
Model::Model(const Model& model) {
	m_Vertices = model.m_Vertices;
	m_Indices = model.m_Indices;
}

void Model::LoadFromObj(const char* filePath) {
	std::ifstream file(filePath);

	if (!file.is_open()) {
		// WARNING
		return;
	}

	std::string line;

	while (std::getline(file, line)) {

		std::istringstream iss(line);
		std::string type;

		iss >> type;

		if (type == "v") {
			vec3 vertex;

			iss >> vertex.x >> vertex.y >> vertex.z;

			m_Vertices.push_back(vertex);
		}
		else if (type == "vn") {
			vec3 normal;

			iss >> normal.x >> normal.y >> normal.z;

			m_Normals.push_back(normal);
		}
		else if (type == "vt") {
			vec2 uv;

			iss >> uv.x >> uv.y;

			m_UVs.push_back(uv);
		}
		else if (type == "f") {
			uint32_t i0;
			uint32_t i1;
			uint32_t i2;

			iss >> i0 >> i1 >> i2;

			i0--;
			i1--;
			i2--;
			m_Indices.push_back(i0);
			m_Indices.push_back(i1);
			m_Indices.push_back(i2);
		}
	}

	file.close();
}