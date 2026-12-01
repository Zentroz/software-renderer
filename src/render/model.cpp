#include"model.h"
#include<fstream>
#include<sstream>

Model::Model(const char* filePath) {
	LoadFromObj(filePath);
}
Model::Model(const Model& model) {
	m_Meshes = model.m_Meshes;
}

void Model::LoadFromObj(const char* filePath) {
	std::ifstream file(filePath);

	std::vector<vec3> positions;
	std::vector<vec3> normals;
	std::vector<vec2> uvs;

	Mesh* current = nullptr;
	//std::vector<Vertex> vertices;
	//std::vector<uint16_t> indices;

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

			positions.push_back(vertex);
		}
		else if (type == "vn") {
			vec3 normal;

			iss >> normal.x >> normal.y >> normal.z;

			normals.push_back(normal);
		}
		else if (type == "vt") {
			vec2 uv;

			iss >> uv.x >> uv.y;

			uvs.push_back(uv);
		}
		else if (type == "f") {
			if (current == nullptr) continue;

			uint32_t i[3], uv[3], n[3];
			char slash;

			for (int j = 0; j < 3; j++) {
				iss >> i[j] >> slash >> uv[j];
				//iss >> i[j] >> slash >> uv[j] >> slash >> n[j];

				i[j]--;
				uv[j]--;
				//n[j]--;
			}

			for (int j = 0; j < 3; j++) {
				Vertex vertex;

				vertex.position = positions[i[j]];
				vertex.uv = uvs[uv[j]];
				vertex.color = RGBTOUINT(255, 255, 255);
				//vertex.normal = normals[n[j]];

				current->vertices.push_back(vertex);
				current->indices.push_back(static_cast<uint16_t>(current->vertices.size() - 1));
			}
		}
		else if (type == "o") {
			auto mesh = std::make_shared<Mesh>();
			current = mesh.get();
			iss >> mesh->name;
			m_Meshes.push_back(mesh);
		}
	}

	file.close();
}