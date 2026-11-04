#pragma once

#define PI 3.141592
constexpr double Rag2Deg = 180.0 / PI;
constexpr double Deg2Rad = PI / 180.0;

struct vec2 {
	float x, y;

	vec2 operator+(const vec2& other) {
		return { x + other.x, y + other.y };
	}
	vec2 operator+(const float& val) {
		return { x + val, y + val };
	}

	vec2 operator-(const vec2& other) {
		return { x - other.x, y - other.y };
	}
	vec2 operator-(const float& val) {
		return { x - val, y - val };
	}

	vec2 operator*(const int& scalar) {
		return { x * scalar, y * scalar };
	}
};
struct vec3 {
	float x, y, z;

	vec3 operator+(const vec3& other) {
		return { x + other.x, y + other.y, z + other.z };
	}
	vec3 operator+(const float& val) {
		return { x + val, y + val, z + val };
	}

	vec3 operator-(const vec3& other) {
		return { x - other.x, y - other.y, z - other.z };
	}
	vec3 operator-(const float& val) {
		return { x - val, y - val, z - val };
	}

	vec3 operator*(const int& scalar) {
		return { x * scalar, y * scalar, z * scalar };
	}

	inline void Normalize() {
		float l = sqrtf(x * x + y * y + z * z);

		if (l == 0.0f) return;

		x /= l;
		y /= l;
		z /= l;
	}
};
struct vec4 {
	float x, y, z, w;

	vec4 operator+(const vec4& other) {
		return { x + other.x, y + other.y, z + other.z, w + other.w };
	}
	vec4 operator+(const float& val) {
		return { x + val, y + val, z + val, w + val };
	}

	vec4 operator-(const vec4& other) {
		return { x - other.x, y - other.y, z - other.z, w - other.w };
	}
	vec4 operator-(const float& val) {
		return { x - val, y - val, z - val, w - val };
	}

	vec4 operator*(const int& scalar) {
		return { x * scalar, y * scalar, z * scalar, w * scalar };
	}
};

struct mat4x4 {
	float m[16];

	inline size_t indexOf(int row, int column) const {
		return row * 4 + column;
	}
	inline float& at(int row, int column) {
		return m[indexOf(row, column)];
	}
};

inline float DotProduct(const vec3& a, const vec3& b) {
	return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline vec3 CrossProduct(const vec3& a, const vec3& b) {
	return {
		a.y * b.z - a.z * b.y,
		a.z * b.x - a.x * b.z,
		a.x * b.y - a.y * b.x
	};
}

inline vec4 MultiplyMatrixVector(const vec4& v, const mat4x4& m) {
	return { 
		v.x * m.m[m.indexOf(0, 0)] + v.y * m.m[m.indexOf(1, 0)] + v.z * m.m[m.indexOf(2, 0)] + v.w * m.m[m.indexOf(3, 0)],
		v.x * m.m[m.indexOf(0, 1)] + v.y * m.m[m.indexOf(1, 1)] + v.z * m.m[m.indexOf(2, 1)] + v.w * m.m[m.indexOf(3, 1)],
		v.x * m.m[m.indexOf(0, 2)] + v.y * m.m[m.indexOf(1, 2)] + v.z * m.m[m.indexOf(2, 2)] + v.w * m.m[m.indexOf(3, 2)],
		v.x * m.m[m.indexOf(0, 3)] + v.y * m.m[m.indexOf(1, 3)] + v.z * m.m[m.indexOf(2, 3)] + v.w * m.m[m.indexOf(3, 3)]
	};
}

inline mat4x4 ProjectionMatrix(float fov, float aspectRatio,
	float nearZ, float farZ)
{
	float fFovRad = 1.0f / tanf(fov * 0.5f / 180.0f * 3.14159f);
	//float fFov = 1.0f / tanf(fov * 0.5f * Deg2Rad);

	return {
		fFovRad / aspectRatio, 0,     0,                         0,
		0,                  fFovRad,  0,                         0,
		0,                  0,     farZ / (farZ - nearZ),     1,
		0,                  0,    -farZ * nearZ / (farZ - nearZ), 0
	};
}

inline mat4x4 TranslationMatrix(const vec3& translation) {
	return {
		1, 0, 0, 0,
		0, 1, 0, 0,
		0, 0, 1, 0,
		translation.x, translation.y, translation.z, 1
	};
}
inline mat4x4 RotateXMatrix(float angle) {
	float sinA = sin(angle);
	float cosA = cos(angle);

	return {
		1, 0, 0, 0,
		0, cosA, sinA, 0,
		0, -sinA, cosA, 0,
		0, 0, 0, 1
	};
}
inline mat4x4 RotateYMatrix(float angle) {
	float sinA = sin(angle);
	float cosA = cos(angle);

	return {
		cosA, 0, -sinA, 0,
		0, 1, 0, 0,
		sinA, 0, cosA, 0,
		0, 0, 0, 1
	};
}
inline mat4x4 RotateZMatrix(float angle) {
	float sinA = sin(angle);
	float cosA = cos(angle);

	return {
		cosA, sinA, 0, 0,
		-sinA, cosA, 0, 0,
		0, 0, 1, 0,
		0, 0, 0, 1
	};
}