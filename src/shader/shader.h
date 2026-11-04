#pragma once

#include<tuple>
#include<glm/glm.hpp>

struct IShader {
public:
	virtual std::tuple<bool, glm::vec4> frag() = 0;
};