#pragma once

#include<cmath>

#define PI 3.141592
constexpr double Rag2Deg = 180.0 / PI;
constexpr double Deg2Rad = PI / 180.0;

#define RGBTOUINT( r, g, b ) r << 16 | g << 8 | b
#define RGB_UNPACK_R( val ) ((val >> 16) & 0xFF)
#define RGB_UNPACK_G( val ) ((val >> 8) & 0xFF)
#define RGB_UNPACK_B( val ) (val & 0xFF)

constexpr uint32_t Black = 0 << 16 | 0 << 8 | 0;
constexpr uint32_t White = 255 << 16 | 255 << 8 | 255;
constexpr uint32_t Red = 255 << 16 | 0 << 8 | 0;
constexpr uint32_t Green = 0 << 16 | 255 << 8 | 0;
constexpr uint32_t Blue = 0 << 16 | 0 << 8 | 255;

struct vec2 {
	float x, y;

	vec2 operator+(const vec2& other) const {
		return { x + other.x, y + other.y };
	}
	vec2 operator+(const float& val) const {
		return { x + val, y + val };
	}

	vec2 operator-(const vec2& other) const {
		return { x - other.x, y - other.y };
	}
	vec2 operator-(const float& val) const {
		return { x - val, y - val };
	}

	vec2 operator*(const int& scalar) const {
		return { x * scalar, y * scalar };
	}
	vec2 operator*(const float& scalar) const {
		return { x * scalar, y * scalar };
	}

	vec2 operator/(const float& scalar) const {
		return { x / scalar, y / scalar };
	}

	bool operator==(const vec2& other) const {
		return x == other.x && y == other.y;
	}
	bool operator!=(const vec2& other) const {
		return x == other.x && y == other.y;
	}
};
struct vec3 {
	float x, y, z;

	vec3 operator+(const vec3& other) const {
		return { x + other.x, y + other.y, z + other.z };
	}
	vec3 operator+(const float& val) const {
		return { x + val, y + val, z + val };
	}

	vec3 operator-(const vec3& other) const {
		return { x - other.x, y - other.y, z - other.z };
	}
	vec3 operator-(const float& val) const {
		return { x - val, y - val, z - val };
	}

	vec3 operator*(const int& scalar) const {
		return { x * scalar, y * scalar, z * scalar };
	}
	vec3 operator*(const float& scalar) const {
		return { x * scalar, y * scalar, z * scalar };
	}

	vec3 operator/(const float& scalar) const {
		return { x / scalar, y / scalar, z / scalar };
	}

	inline vec2 ToVec2() const { return { x, y }; }

	inline void Normalize() {
		float l = sqrtf(x * x + y * y + z * z);

		if (l == 0.0f) return;

		x /= l;
		y /= l;
		z /= l;
	}
	inline vec3 Normalized() const {
		float l = sqrtf(x * x + y * y + z * z);

		if (l == 0.0f) return { x, y, z };

		return {
			x / l,
			y / l,
			z / l
		};
	}
};
struct vec4 {
	float x, y, z, w;

	vec4 operator+(const vec4& other) const {
		return { x + other.x, y + other.y, z + other.z, w + other.w };
	}
	vec4 operator+(const float& val) const {
		return { x + val, y + val, z + val, w + val };
	}

	vec4 operator-(const vec4& other) const {
		return { x - other.x, y - other.y, z - other.z, w - other.w };
	}
	vec4 operator-(const float& val) const {
		return { x - val, y - val, z - val, w - val };
	}

	vec4 operator*(const int& scalar) const {
		return { x * scalar, y * scalar, z * scalar, w * scalar };
	}
	vec4 operator/(const float& scalar) const {
		return { x / scalar, y / scalar, z / scalar, w / scalar };
	}

	inline vec3 ToVec2() const { return { x, y }; }
	inline vec3 ToVec3() const { return { x, y, z }; }
};

struct TriangleVertex {
	vec3 position;
	vec3 normal;
	vec2 uv;
	float w;
	float nDotL;
	uint32_t color;
};

struct Triangle {
	TriangleVertex a, b, c;
};

struct mat4x4 {
	float m[16];

	static inline size_t indexOf(int row, int column) {
		return row * 4 + column;
	}
	inline float& at(int row, int column) {
		return m[indexOf(row, column)];
	}

	mat4x4 operator*(const mat4x4 mat) const {
		mat4x4 result;

		for (size_t r = 0; r < 4; r++)
		{
			for (size_t c = 0; c < 4; c++)
			{
				result.m[indexOf(r, c)] = 0;
			}
		}

		for (size_t i = 0; i < 4; i++)
		{
			for (size_t j = 0; j < 4; j++)
			{
				for (size_t k = 0; k < 4; k++)
				{
					result.m[indexOf(i, j)] += m[indexOf(i, k)] * mat.m[indexOf(k, j)];
				}
			}
		}

		return result;
	}

	bool Invert()
	{
		mat4x4 inv;
		double det;
		int i;

		
		inv.m[0] = m[5] * m[10] * m[15] -
			m[5] * m[11] * m[14] -
			m[9] * m[6] * m[15] +
			m[9] * m[7] * m[14] +
			m[13] * m[6] * m[11] -
			m[13] * m[7] * m[10];

		inv.m[4] = -m[4] * m[10] * m[15] +
			m[4] * m[11] * m[14] +
			m[8] * m[6] * m[15] -
			m[8] * m[7] * m[14] -
			m[12] * m[6] * m[11] +
			m[12] * m[7] * m[10];

		inv.m[8] = m[4] * m[9] * m[15] -
			m[4] * m[11] * m[13] -
			m[8] * m[5] * m[15] +
			m[8] * m[7] * m[13] +
			m[12] * m[5] * m[11] -
			m[12] * m[7] * m[9];

		inv.m[12] = -m[4] * m[9] * m[14] +
			m[4] * m[10] * m[13] +
			m[8] * m[5] * m[14] -
			m[8] * m[6] * m[13] -
			m[12] * m[5] * m[10] +
			m[12] * m[6] * m[9];

		inv.m[1] = -m[1] * m[10] * m[15] +
			m[1] * m[11] * m[14] +
			m[9] * m[2] * m[15] -
			m[9] * m[3] * m[14] -
			m[13] * m[2] * m[11] +
			m[13] * m[3] * m[10];

		inv.m[5] = m[0] * m[10] * m[15] -
			m[0] * m[11] * m[14] -
			m[8] * m[2] * m[15] +
			m[8] * m[3] * m[14] +
			m[12] * m[2] * m[11] -
			m[12] * m[3] * m[10];

		inv.m[9] = -m[0] * m[9] * m[15] +
			m[0] * m[11] * m[13] +
			m[8] * m[1] * m[15] -
			m[8] * m[3] * m[13] -
			m[12] * m[1] * m[11] +
			m[12] * m[3] * m[9];

		inv.m[13] = m[0] * m[9] * m[14] -
			m[0] * m[10] * m[13] -
			m[8] * m[1] * m[14] +
			m[8] * m[2] * m[13] +
			m[12] * m[1] * m[10] -
			m[12] * m[2] * m[9];

		inv.m[2] = m[1] * m[6] * m[15] -
			m[1] * m[7] * m[14] -
			m[5] * m[2] * m[15] +
			m[5] * m[3] * m[14] +
			m[13] * m[2] * m[7] -
			m[13] * m[3] * m[6];

		inv.m[6] = -m[0] * m[6] * m[15] +
			m[0] * m[7] * m[14] +
			m[4] * m[2] * m[15] -
			m[4] * m[3] * m[14] -
			m[12] * m[2] * m[7] +
			m[12] * m[3] * m[6];

		inv.m[10] = m[0] * m[5] * m[15] -
			m[0] * m[7] * m[13] -
			m[4] * m[1] * m[15] +
			m[4] * m[3] * m[13] +
			m[12] * m[1] * m[7] -
			m[12] * m[3] * m[5];

		inv.m[14] = -m[0] * m[5] * m[14] +
			m[0] * m[6] * m[13] +
			m[4] * m[1] * m[14] -
			m[4] * m[2] * m[13] -
			m[12] * m[1] * m[6] +
			m[12] * m[2] * m[5];

		inv.m[3] = -m[1] * m[6] * m[11] +
			m[1] * m[7] * m[10] +
			m[5] * m[2] * m[11] -
			m[5] * m[3] * m[10] -
			m[9] * m[2] * m[7] +
			m[9] * m[3] * m[6];

		inv.m[7] = m[0] * m[6] * m[11] -
			m[0] * m[7] * m[10] -
			m[4] * m[2] * m[11] +
			m[4] * m[3] * m[10] +
			m[8] * m[2] * m[7] -
			m[8] * m[3] * m[6];

		inv.m[11] = -m[0] * m[5] * m[11] +
			m[0] * m[7] * m[9] +
			m[4] * m[1] * m[11] -
			m[4] * m[3] * m[9] -
			m[8] * m[1] * m[7] +
			m[8] * m[3] * m[5];

		inv.m[15] = m[0] * m[5] * m[10] -
			m[0] * m[6] * m[9] -
			m[4] * m[1] * m[10] +
			m[4] * m[2] * m[9] +
			m[8] * m[1] * m[6] -
			m[8] * m[2] * m[5];

		
		det = m[0] * inv.m[0] + m[1] * inv.m[4] + m[2] * inv.m[8] + m[3] * inv.m[12];

		if (det == 0)
			return false;

		det = 1.0 / det;

		for (i = 0; i < 16; i++)
			m[i] = inv.m[i] * det;

		return true;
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

inline mat4x4 ProjectionMatrix(float fov, float aspectRatio, float nearZ, float farZ)
{
	//float fFovRad = 1.0f / tanf(fov * 0.5f / 180.0f * 3.14159f);
	float fFov = 1.0f / tanf(fov * 0.5f * Deg2Rad);

	return {
		fFov/ aspectRatio, 0,     0,                         0,
		0,                  fFov,  0,                         0,
		0,                  0,     farZ / (farZ - nearZ),     1,
		0,                  0,    -farZ * nearZ / (farZ - nearZ), 0
	};
}
inline mat4x4 OrthographicProjectionMatrix(float top, float bottom, float left, float right, float nearZ, float farZ)
{
	/*
	return {
		2.0f / (right - left), 0, 0, -(right + left)/ (right - left),
		0, 2.0f / (top - bottom), 0, -(top + bottom) / (top - bottom),
		0, 0, -2.0f / (farZ - nearZ), -(farZ + nearZ) / (farZ - nearZ),
		0, 0, 0, 1
	};
	return {
		2.0f / (right - left), 0, 0, 0,
		0, 2.0f / (top - bottom), 0, 0,
		0, 0, -2.0f / (farZ - nearZ), 0,
		-(right + left) / (right - left), -(top + bottom) / (top - bottom), -(farZ + nearZ) / (farZ - nearZ), 1
	};
	*/
	return {
		2.0f / (right - left), 0, 0, 0,
		0, 2.0f / (top - bottom), 0, 0,
		0, 0, 1.0f / (farZ - nearZ), 0,
		-(right + left) / (right - left), -(top + bottom) / (top - bottom), -nearZ / (farZ - nearZ), 1
	};
}
inline mat4x4 ViewLookAtMatrix(const vec3& eye, const vec3& up, const vec3& forward) {
	vec3 f = forward.Normalized();
	vec3 r = CrossProduct(up.Normalized(), f);
	vec3 u = CrossProduct(f, r);

	return {
		r.x, u.x, f.x, 0,
		r.y, u.y, f.y, 0,
		r.z, u.z, f.z, 0,
		-DotProduct(r, eye), -DotProduct(u, eye), -DotProduct(f, eye), 1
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
inline mat4x4 ScalingMatrix(const vec3& scale) {
	return {
		scale.x, 0, 0, 0,
		0, scale.y, 0, 0,
		0, 0, scale.z, 0,
		0, 0, 0, 1
	};
}

inline vec3 PlaneLineIntersection(vec3& planePos, vec3& planeNormal, vec3& lineStart, vec3& lineEnd) {
	planeNormal.Normalize();

	float pnDotPp = -DotProduct(planeNormal, planePos);
	float ad = DotProduct(lineStart, planeNormal);
	float bd = DotProduct(lineEnd, planeNormal);

	float t = (-pnDotPp - ad) / (bd - ad);

	vec3 lineStartToEnd = lineEnd - lineStart;
	vec3 lineToIntersect = lineStartToEnd * t;

	return lineStart + lineToIntersect;
}
inline int TriangleClipAgainstPlane(vec3 planePos, vec3 planeNormal, Triangle& inTriangle, Triangle& outTriangle0, Triangle& outTriangle1) {
	planeNormal.Normalize();

	auto dist = [&](vec3& p) -> float {
		vec3 n = p.Normalized();
		return (planeNormal.x * p.x + planeNormal.y * p.y + planeNormal.z * p.z - DotProduct(planeNormal, planePos));
	};

	vec3* insidePoints[3]; int insidePointsCount = 0;
	vec3* outsidePoints[3]; int outsidePointsCount = 0;

	float d0 = dist(inTriangle.a.position);
	float d1 = dist(inTriangle.b.position);
	float d2 = dist(inTriangle.c.position);

	// Checking which points are inside and outside of the plane
	if (d0 >= 0)
		insidePoints[insidePointsCount++] = &inTriangle.a.position;
	else
		outsidePoints[outsidePointsCount++] = &inTriangle.a.position;

	if (d1 >= 0)
		insidePoints[insidePointsCount++] = &inTriangle.b.position;
	else
		outsidePoints[outsidePointsCount++] = &inTriangle.b.position;

	if (d2 >= 0)
		insidePoints[insidePointsCount++] = &inTriangle.c.position;
	else
		outsidePoints[outsidePointsCount++] = &inTriangle.c.position;

	// All points outside don't draw
	if (insidePointsCount == 0)
		return 0;
	// All points inside draw
	if (insidePointsCount == 3) {
		///*
		outTriangle0.a = inTriangle.a;
		outTriangle0.b = inTriangle.b;
		outTriangle0.c = inTriangle.c;
		//*/
		//outTriangle0 = inTriangle;

		return 1;
	}

	// 1 inside point and 2 outside points 1 triangle is formed
	if (insidePointsCount == 1 && outsidePointsCount == 2) {

		outTriangle0.a = inTriangle.a; outTriangle0.a.position = *insidePoints[0];
		outTriangle0.b = inTriangle.b; outTriangle0.b.position = PlaneLineIntersection(planePos, planeNormal, *insidePoints[0], *outsidePoints[0]);
		outTriangle0.c = inTriangle.c; outTriangle0.c.position = PlaneLineIntersection(planePos, planeNormal, *insidePoints[0], *outsidePoints[1]);

		/*
		outTriangle0.a = *insidePoints[0];
		outTriangle0.b = PlaneLineIntersection(planePos, planeNormal, *insidePoints[0], *outsidePoints[0]);
		outTriangle0.c = PlaneLineIntersection(planePos, planeNormal, *insidePoints[0], *outsidePoints[1]);
		outTriangle0.color = inTriangle.color;
		outTriangle0.aZ = inTriangle.aZ;
		outTriangle0.bZ = inTriangle.bZ;
		outTriangle0.cZ = inTriangle.cZ;
		outTriangle0.aW = inTriangle.aW;
		outTriangle0.bW = inTriangle.bW;
		outTriangle0.cW = inTriangle.cW;
		*/
		return 1;
	}
	// 2 inside point and 1 outside points 2 triangles are formed
	if (insidePointsCount == 2 && outsidePointsCount == 1) {
		vec3 int0 = PlaneLineIntersection(planePos, planeNormal, *insidePoints[0], *outsidePoints[0]);
		vec3 int1 = PlaneLineIntersection(planePos, planeNormal, *insidePoints[1], *outsidePoints[0]);

		outTriangle0.a = inTriangle.a; outTriangle0.a.position = *insidePoints[0];
		outTriangle0.b = inTriangle.b; outTriangle0.b.position = *insidePoints[1];
		outTriangle0.c = inTriangle.c; outTriangle0.c.position = int0;

		outTriangle1.a = inTriangle.a; outTriangle1.a.position = *insidePoints[1];
		outTriangle1.b = inTriangle.b; outTriangle1.b.position = int1;
		outTriangle1.c = inTriangle.c; outTriangle1.c.position = int0;

		/*
		outTriangle0.a = *insidePoints[0];
		outTriangle0.b = *insidePoints[1];
		outTriangle0.c = int0;
		outTriangle0.color = inTriangle.color;
		outTriangle0.aZ = inTriangle.aZ;
		outTriangle0.aZ = inTriangle.aZ;
		outTriangle0.bZ = inTriangle.bZ;
		outTriangle0.bW = inTriangle.bW;
		outTriangle0.cW = inTriangle.cW;
		outTriangle0.cW = inTriangle.cW;

		outTriangle1.a = *insidePoints[1];
		outTriangle1.b = int1;
		outTriangle1.c = int0;
		outTriangle1.color = inTriangle.color;
		outTriangle1.aZ = inTriangle.aZ;
		outTriangle1.bZ = inTriangle.bZ;
		outTriangle1.cZ = inTriangle.cZ;
		outTriangle1.aW = inTriangle.aW;
		outTriangle1.bW = inTriangle.bW;
		outTriangle1.cW = inTriangle.cW;
		*/

		return 2;
	}
}

// Barycentric Interpolation
inline float Interpolate(const float& a, const float& b, const float& c, float& u, float& v, float& w) {
	return a * u + b * v + c * w;
}
inline vec2 Interpolate(const vec2& a, const vec2& b, const vec2& c, float& u, float& v, float& w) {
	return a * u + b * v + c * w;
}
inline vec3 Interpolate(const vec3& a, const vec3& b, const vec3& c, float& u, float& v, float& w) {
	return a * u + b * v + c * w;
}

// Barycentric Interpolation : Perspective
inline float Interpolate(
	const float& a, const float& b, const float& c,
	float& u, float& v, float& w,
	float& invZA, float& invZB, float& invZC)
{
	float denominator = u * invZA + v * invZB + w * invZC;
	float numerator = a * u * invZA + b * v * invZB + c * w * invZC;

	return numerator / denominator;
}
inline vec2 Interpolate(
	const vec2& a, const vec2& b, const vec2& c,
	float& u, float& v, float& w,
	float& invZA, float& invZB, float& invZC)
{
	float denominator = u * invZA + v * invZB + w * invZC;
	vec2 numerator = a * u * invZA + b * v * invZB + c * w * invZC;

	return numerator / denominator;
}
inline vec3 Interpolate(
	const vec3& a, const vec3& b, const vec3& c,
	float& u, float& v, float& w,
	float& invZA, float& invZB, float& invZC)
{
	float denominator = u * invZA + v * invZB + w * invZC;
	vec3 numerator = a * u * invZA + b * v * invZB + c * w * invZC;

	return numerator / denominator;
}