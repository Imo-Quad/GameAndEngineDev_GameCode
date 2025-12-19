#pragma once
#define _USE_MATH_DEFINES
#define SQ(x) ((x) * (x))

#include <math.h>
//#include <algorithm>

#include <iomanip>
#undef min
#undef max

using namespace std;

//templated linear interpolation (lerp)
template<typename T>
static T lerp(const T a, const T b, float t) {
	return a * (1.0f - t) + (b * t);
}

//clamp value between a min and max
template<typename T>
static T clamp(const T value, const T minValue, const T maxValue)
{
	return std::max(std::min(value, maxValue), minValue);
}

//convert degrees to radians
inline float radians(float degrees) {
	return degrees * (3.14159265358979323846f / 180.0f);
}

//basic vec3 class with only 3 components
class Vec3 {
public:
	union {
		float v[3];
		struct { float x, y, z; };
	};

	Vec3() : x(0.0f), y(0.0f), z(0.0f) {}
	Vec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

	//add
	Vec3 operator+(const Vec3& pVec) const {
		return Vec3(v[0] + pVec.v[0], v[1] + pVec.v[1], v[2] + pVec.v[2]);
	}
	Vec3 operator+(const float val) const {
		return Vec3(v[0] + val, v[1] + val, v[2] + val);
	}
	Vec3& operator+=(const Vec3& pVec) {
		v[0] += pVec.v[0];
		v[1] += pVec.v[1];
		v[2] += pVec.v[2];
		return *this;
	}
	Vec3& operator+=(const float val) {
		v[0] += val;
		v[1] += val;
		v[2] += val;
		return *this;
	}

	//multiply
	Vec3 operator*(const float val) const {
		return Vec3(v[0] * val, v[1] * val, v[2] * val);
	}
	Vec3 operator*(const Vec3& pVec) const {
		return Vec3(v[0] * pVec.v[0], v[1] * pVec.v[1], v[2] * pVec.v[2]);
	}
	Vec3& operator*=(const float val) {
		v[0] *= val;
		v[1] *= val;
		v[2] *= val;
		return *this;
	}
	Vec3& operator*=(const Vec3& pVec) {
		v[0] *= pVec.v[0];
		v[1] *= pVec.v[1];
		v[2] *= pVec.v[2];
		return *this;
	}

	//divide
	Vec3 operator/(const float val) const {
		return Vec3(v[0] / val, v[1] / val, v[2] / val);
	}
	Vec3 operator/(const Vec3& pVec) const {
		return Vec3(v[0] / pVec.v[0], v[1] / pVec.v[1], v[2] / pVec.v[2]);
	}
	Vec3 operator/=(const float val) {
		v[0] /= val;
		v[1] /= val;
		v[2] /= val;
		return *this;
	}
	Vec3 operator/=(const Vec3& pVec) {
		v[0] /= pVec.v[0];
		v[1] /= pVec.v[1];
		v[2] /= pVec.v[2];
		return *this;
	}

	//subtract
	Vec3 operator-(const Vec3& pVec) const {
		return Vec3(v[0] - pVec.v[0], v[1] - pVec.v[1], v[2] - pVec.v[2]);
	}
	Vec3 operator-(const float val) const {
		return Vec3(v[0] - val, v[1] - val, v[2] - val);
	}
	Vec3 operator-=(const Vec3& pVec) {
		v[0] -= pVec.v[0];
		v[1] -= pVec.v[1];
		v[2] -= pVec.v[2];
		return *this;
	}
	Vec3 operator-=(const float val) {
		v[0] -= val;
		v[1] -= val;
		v[2] -= val;
		return *this;
	}

	//negate / make opposite
	Vec3 operator-() const {
		return Vec3(-v[0], -v[1], -v[2]);
	}

	//get length
	float Length(void) const {
		return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
	}

	//normalize and return new vector
	Vec3 normalize() const {
		float len = Length();
		if (len == 0.0f) {
			return Vec3(0.0f, 0.0f, 0.0f);
		}
		float invLen = 1.0f / len;
		return Vec3(x * invLen, y * invLen, z * invLen);
	}

	//normalize and return length
	float normalize_GetLength() {
		float length = Length();
		if (length == 0.0f) {
			return 0.0f;
		}
		float len = 1.0f / length;
		v[0] *= len; v[1] *= len; v[2] *= len;
		return length;
	}
	//dot product
	float Dot(const Vec3& pVec) const {
		return v[0] * pVec.v[0] + v[1] * pVec.v[1] + v[2] * pVec.v[2];
	}

	//angle
	float angle(const Vec3& pVec) const {
		float d = Dot(pVec);
		float lengths = Length() * pVec.Length();
		if (lengths == 0.0f) {
			return 0.0f;
		}
		float c = d / lengths;
		if (c > 1.0f) {
			c = 1.0f;
		}
		if (c < -1.0f) {
			c = -1.0f;
		}
		return acosf(c);
	}

	//find perpendicular directions
	Vec3 Cross(const Vec3& pVec) const {
		return Vec3(
			v[1] * pVec.v[2] - v[2] * pVec.v[1],
			v[2] * pVec.v[0] - v[0] * pVec.v[2],
			v[0] * pVec.v[1] - v[1] * pVec.v[0]);
	}

	//max between two vectors
	Vec3 Max(const Vec3& v1, const Vec3& v2) {
		return Vec3(max(v1.v[0], v2.v[0]),
			max(v1.v[1], v2.v[1]),
			max(v1.v[2], v2.v[2]));
	}

	//max component of this vector
	float Max() const {
		return max(x, max(y, z));
	}

	//converts cartesian coordinates into spherical coordinates
	Vec3 SphericalCord() {
		float r = Length(); //radius(distance from origin)
		if (r == 0.0f) {
			return Vec3(0.0f, 0.0f, 0.0f);
		}
		float theta = acosf(z / r); //polar angle (angle from positive Z axis)
		float phi = atan2f(y, x); //azimuth (angle in the X–Y plane from the X axis)
		return Vec3(r, theta, phi);
	}
};

/*
//advanced Vec3 class that has homogenous 4th component representing position/ direction (still 3D)
class Vec3 {
public:
	union {
		float v[4];
		struct { float x, y, z, w; };
	};

	Vec3() : x(0.0f), y(0.0f), z(0.0f), w(1.0f) {} //default w = 1, allows translation via matrix multiplication
	Vec3(float x_, float y_, float z_, float w_ = 1.0f) : x(x_), y(y_), z(z_), w(w_) {
	}

	//add
	Vec3 operator+(const Vec3& pVec) const {
		return Vec3(v[0] + pVec.v[0], v[1] + pVec.v[1], v[2] + pVec.v[2], v[3] + pVec.v[3]);
	}
	Vec3 operator+(const float val) const {
		return Vec3(v[0] + val, v[1] + val, v[2] + val, v[3] + val);
	}
	Vec3& operator+=(const Vec3& pVec) {
		v[0] += pVec.v[0];
		v[1] += pVec.v[1];
		v[2] += pVec.v[2];
		v[3] += pVec.v[3];
		return *this;
	}
	Vec3& operator+=(const float val) {
		v[0] += val;
		v[1] += val;
		v[2] += val;
		v[3] += val;
		return *this;
	}

	//multiply
	Vec3 operator*(const float val) const {
		return Vec3(v[0] * val, v[1] * val, v[2] * val, v[3] * val);
	}
	Vec3 operator*(const Vec3& pVec) const {
		return Vec3(v[0] * pVec.v[0], v[1] * pVec.v[1], v[2] * pVec.v[2], v[3] * pVec.v[3]);
	}
	Vec3& operator*=(const float val) {
		v[0] *= val;
		v[1] *= val;
		v[2] *= val;
		v[3] *= val;
		return *this;
	}
	Vec3& operator*=(const Vec3& pVec) {
		v[0] *= pVec.v[0];
		v[1] *= pVec.v[1];
		v[2] *= pVec.v[2];
		v[3] *= pVec.v[3];
		return *this;
	}

	//divide
	Vec3 operator/(const float val) const {
		return Vec3(v[0] / val, v[1] / val, v[2] / val, v[3] / val);
	}
	Vec3 operator/(const Vec3& pVec) const {
		return Vec3(v[0] / pVec.v[0], v[1] / pVec.v[1], v[2] / pVec.v[2], v[3] / pVec.v[3]);
	}
	Vec3 operator/=(const float val) {
		v[0] /= val;
		v[1] /= val;
		v[2] /= val;
		v[3] /= val;
		return *this;
	}
	Vec3 operator/=(const Vec3& pVec) {
		v[0] /= pVec.v[0];
		v[1] /= pVec.v[1];
		v[2] /= pVec.v[2];
		v[3] /= pVec.v[3];
		return *this;
	}

	//subtract
	Vec3 operator-(const Vec3& pVec) const {
		return Vec3(v[0] - pVec.v[0], v[1] - pVec.v[1], v[2] - pVec.v[2], v[3] - pVec.v[3]);
	}
	Vec3 operator-(const float val) const {
		return Vec3(v[0] - val, v[1] - val, v[2] - val, v[3] - val);
	}
	Vec3 operator-=(const Vec3& pVec) {
		v[0] -= pVec.v[0];
		v[1] -= pVec.v[1];
		v[2] -= pVec.v[2];
		v[3] -= pVec.v[3];
		return *this;
	}
	Vec3 operator-=(const float val) {
		v[0] -= val;
		v[1] -= val;
		v[2] -= val;
		v[3] -= val;
		return *this;
	}

	//negate / make opposite
	Vec3 operator-() const {
		return Vec3(-v[0], -v[1], -v[2], -v[3]);
	}

	//get length
	float length(void) const {
		return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2] + v[3] * v[3]);
	}

	//normalize and return new vector
	Vec3 normalize(void) const {
		float len = length();
		if (len == 0.0f) {
			return Vec3(0.0f, 0.0f, 0.0f, 0.0f);
		}
		float invLen = 1.0f / len;
		return Vec3(x * invLen, y * invLen, z * invLen, w * invLen);
	}

	//normalize and return length
	float normalize_GetLength() {
		float len = length();
		if (len == 0.0f) {
			return 0.0f;
		}
		float invLen = 1.0f / len;
		v[0] *= invLen;
		v[1] *= invLen;
		v[2] *= invLen;
		v[3] *= invLen;
		return len;
	}

	//dot product
	float dot(const Vec3& pVec) const {
		return v[0] * pVec.v[0] + v[1] * pVec.v[1] + v[2] * pVec.v[2] + v[3] * pVec.v[3];
	}

	//angle
	float angle(const Vec3& pVec) const {
		float d = dot(pVec);
		float lengths = length() * pVec.length();
		if (lengths == 0.0f) {
			return 0.0f;
		}
		float c = d / lengths;
		if (c > 1.0f) {
			c = 1.0f;
		}
		if (c < -1.0f) {
			c = -1.0f;
		}
		return acosf(c);
	}

	//find perpendicular directions
	Vec3 cross(const Vec3& pVec) const {
		return Vec3(
			v[1] * pVec.v[2] - v[2] * pVec.v[1],
			v[2] * pVec.v[0] - v[0] * pVec.v[2],
			v[0] * pVec.v[1] - v[1] * pVec.v[0],
			0.0f); //set w = 0 because a cross product represents a direction, not a position
	}

	//max between two vectors
	Vec3 maxOfTwo(const Vec3& v1, const Vec3& v2) {
		return Vec3(
			max(v1.v[0], v2.v[0]),
			max(v1.v[1], v2.v[1]),
			max(v1.v[2], v2.v[2]),
			max(v1.v[3], v2.v[3]));
	}

	//min between two vectors
	Vec3 minOfTwo(const Vec3& pVec1, const Vec3& pVec2) {
		return Vec3(
			min(pVec1.v[0], pVec2.v[0]),
			min(pVec1.v[1], pVec2.v[1]),
			min(pVec1.v[2], pVec2.v[2]),
			min(pVec1.v[3], pVec2.v[3]));
	}

	//max component of this vector
	float maxOfThis() const {
		return max(max(x, y), max(z, w));
	}

	//min component of this vector
	float minOfThis() const {
		return min(min(x, y), min(z, w));
	}

	//print a vector
	void print(const Vec3& pVec) {
		cout << "(" << pVec.v[0] << ", " << pVec.v[1] << ", " << pVec.v[2] << ", " << pVec.v[3] << ")" << std::endl;
	}

	//convert point from homogenous space to 3D cartesian space
	//make objects appear smaller as you move away
	void divisionByW(Vec3& pVec) {
		float inv = 1 / pVec.w;
		pVec.x *= inv;
		pVec.y *= inv;
		pVec.z *= inv;
		pVec.w = 1.0f;
	}

	//convert a vertex from normalized device coordinates(NDC) to screen space coordinates
	Vec3 vertexToScreenSpace(Vec3& pVec, int width, int height)
	{
		return Vec3(
			((1.0f + pVec.x) / 2.0f) * width,
			((1.0f - pVec.y) / 2.0f) * height,
			pVec.z, 1.0f);
	}

	//converts cartesian coordinates into spherical coordinates
	Vec3 sphericalCord() const {
		float r = length(); //radius
		if (r == 0.0f) {
			return Vec3(0.0f, 0.0f, 0.0f, 1.0f); //w = 1 for homogeneous position
		}
		float theta = acosf(z / r); //polar angle
		float phi = atan2f(y, x); //azimuth angle
		return Vec3(r, theta, phi, 1.0f); //homogeneous coordinate w = 1
	}
};*/

//dot product between two input vectors
static float dot(const Vec3& pVec1, const Vec3& pVec2) {
	return pVec1.x * pVec2.x + pVec1.y * pVec2.y + pVec1.z * pVec2.z;
}

//cross product between two input vectors
static Vec3 Cross(const Vec3& pVec1, const Vec3& pVec2) {
	return Vec3((pVec1.y * pVec2.z) - (pVec1.z * pVec2.y), (pVec1.z * pVec2.x) - (pVec1.x * pVec2.z), (pVec1.x * pVec2.y) - (pVec1.y * pVec2.x));
}

//find max between two vecs
static Vec3 Max(const Vec3& v1, const Vec3& v2) {
	return Vec3(std::max(v1.x, v2.x), std::max(v1.y, v2.y), std::max(v1.z, v2.z));
}

//find min between two vecs
static Vec3 Min(const Vec3& v1, const Vec3& v2) {
	return Vec3(std::min(v1.x, v2.x), std::min(v1.y, v2.y), std::min(v1.z, v2.z));
}


class alignas(64) Matrix {
public:
	union {
		float a[4][4];  //multi-dimmentional array access
		float m[16];    //single array access
	};

	//default constructor - identity matrix 
	Matrix() {
		a[0][0] = 1; a[0][1] = 0; a[0][2] = 0; a[0][3] = 0;
		a[1][0] = 0; a[1][1] = 1; a[1][2] = 0; a[1][3] = 0;
		a[2][0] = 0; a[2][1] = 0; a[2][2] = 1; a[2][3] = 0;
		a[3][0] = 0; a[3][1] = 0; a[3][2] = 0; a[3][3] = 1;
	}

	//constructor to explicitly initialize all elements
	Matrix(float m00, float m01, float m02, float m03,
		float m10, float m11, float m12, float m13,
		float m20, float m21, float m22, float m23,
		float m30, float m31, float m32, float m33) {
		a[0][0] = m00; a[0][1] = m01; a[0][2] = m02; a[0][3] = m03;
		a[1][0] = m10; a[1][1] = m11; a[1][2] = m12; a[1][3] = m13;
		a[2][0] = m20; a[2][1] = m21; a[2][2] = m22; a[2][3] = m23;
		a[3][0] = m30; a[3][1] = m31; a[3][2] = m32; a[3][3] = m33;
	}

	//print matrix
	void print() const {
		for (int i = 0; i < 4; ++i) {
			for (int j = 0; j < 4; ++j)
				std::cout << std::setw(6) << a[i][j] << " ";
			std::cout << std::endl;
		}
	}

	//access individual elements 
	float& operator[](int index) {
		return m[index];
	}

	//multiply vector
	Vec3 mulVec(const Vec3& v) {
		return Vec3(
			(v.x * m[0] + v.y * m[1] + v.z * m[2]),
			(v.x * m[4] + v.y * m[5] + v.z * m[6]),
			(v.x * m[8] + v.y * m[9] + v.z * m[10]));
	}

	Vec3 mulPoint(const Vec3& v) { //multiply a 3D position vector
		Vec3 v1 = Vec3(
			(v.x * m[0] + v.y * m[1] + v.z * m[2]) + m[3],
			(v.x * m[4] + v.y * m[5] + v.z * m[6]) + m[7],
			(v.x * m[8] + v.y * m[9] + v.z * m[10]) + m[11]);
		float w;
		w = (m[12] * v.x) + (m[13] * v.y) + (m[14] * v.z) + m[15];
		w = 1.0f / w;
		return (v1 * w);
	}

	//Vec3 mulVec(const Vec3& v) { //multiply a 3D direction vector
	//	return Vec3((v.x * m[0] + v.y * m[1] + v.z * m[2]), (v.x * m[4] + v.y * m[5] + v.z * m[6]), (v.x * m[8] + v.y * m[9] + v.z * m[10]));
	//}

	//rotation around x
	static Matrix rotX(float theta) {
		Matrix mat;
		float ct = cosf(theta);
		float st = sinf(theta);
		mat.m[5] = ct;
		mat.m[6] = st;
		mat.m[9] = -st;
		mat.m[10] = ct;
		return mat;
	}

	//rotation around y
	static Matrix rotY(float theta) {
		Matrix mat;
		float ct = cosf(theta);
		float st = sinf(theta);
		mat.m[0] = ct;
		mat.m[2] = -st;
		mat.m[8] = st;
		mat.m[10] = ct;
		return mat;
	}

	//rotation around z
	static Matrix rotZ(float theta) {
		Matrix mat;
		float ct = cosf(theta);
		float st = sinf(theta);
		mat.m[0] = ct;
		mat.m[1] = st;
		mat.m[4] = -st;
		mat.m[5] = ct;
		return mat;
	}

	//translation
	static Matrix translation(const Vec3& v) {
		Matrix mat;
		mat.a[0][3] = v.x;
		mat.a[1][3] = v.y;
		mat.a[2][3] = v.z;
		return mat;
	}

	//scaling
	static Matrix scaling(const Vec3& v) {
		Matrix mat;
		mat.m[0] = v.x;
		mat.m[5] = v.y;
		mat.m[10] = v.z;
		return mat;
	}

	//multiplication
	Matrix mul(const Matrix& matrix) const {
		Matrix ret;

		ret.m[0] = m[0] * matrix.m[0] + m[4] * matrix.m[1] + m[8] * matrix.m[2] + m[12] * matrix.m[3];
		ret.m[1] = m[1] * matrix.m[0] + m[5] * matrix.m[1] + m[9] * matrix.m[2] + m[13] * matrix.m[3];
		ret.m[2] = m[2] * matrix.m[0] + m[6] * matrix.m[1] + m[10] * matrix.m[2] + m[14] * matrix.m[3];
		ret.m[3] = m[3] * matrix.m[0] + m[7] * matrix.m[1] + m[11] * matrix.m[2] + m[15] * matrix.m[3];

		ret.m[4] = m[0] * matrix.m[4] + m[4] * matrix.m[5] + m[8] * matrix.m[6] + m[12] * matrix.m[7];
		ret.m[5] = m[1] * matrix.m[4] + m[5] * matrix.m[5] + m[9] * matrix.m[6] + m[13] * matrix.m[7];
		ret.m[6] = m[2] * matrix.m[4] + m[6] * matrix.m[5] + m[10] * matrix.m[6] + m[14] * matrix.m[7];
		ret.m[7] = m[3] * matrix.m[4] + m[7] * matrix.m[5] + m[11] * matrix.m[6] + m[15] * matrix.m[7];

		ret.m[8] = m[0] * matrix.m[8] + m[4] * matrix.m[9] + m[8] * matrix.m[10] + m[12] * matrix.m[11];
		ret.m[9] = m[1] * matrix.m[8] + m[5] * matrix.m[9] + m[9] * matrix.m[10] + m[13] * matrix.m[11];
		ret.m[10] = m[2] * matrix.m[8] + m[6] * matrix.m[9] + m[10] * matrix.m[10] + m[14] * matrix.m[11];
		ret.m[11] = m[3] * matrix.m[8] + m[7] * matrix.m[9] + m[11] * matrix.m[10] + m[15] * matrix.m[11];

		ret.m[12] = m[0] * matrix.m[12] + m[4] * matrix.m[13] + m[8] * matrix.m[14] + m[12] * matrix.m[15];
		ret.m[13] = m[1] * matrix.m[12] + m[5] * matrix.m[13] + m[9] * matrix.m[14] + m[13] * matrix.m[15];
		ret.m[14] = m[2] * matrix.m[12] + m[6] * matrix.m[13] + m[10] * matrix.m[14] + m[14] * matrix.m[15];
		ret.m[15] = m[3] * matrix.m[12] + m[7] * matrix.m[13] + m[11] * matrix.m[14] + m[15] * matrix.m[15];

		return ret;
	}

	//easy access operator to multiply
	Matrix operator*(const Matrix& matrix) {
		return mul(matrix);
	}

	Matrix operator=(const Matrix& matrix) {
		memcpy(m, matrix.m, sizeof(float) * 16);
		return (*this);
	}

	//transpose - flip rows and columns
	Matrix transpose() {
		return Matrix(a[0][0], a[1][0], a[2][0], a[3][0],
			a[0][1], a[1][1], a[2][1], a[3][1],
			a[0][2], a[1][2], a[2][2], a[3][2],
			a[0][3], a[1][3], a[2][3], a[3][3]);
	}

	//invert - matrix equivalent of division 
	Matrix invert() {
		Matrix inv;
		inv[0] = m[5] * m[10] * m[15] - m[5] * m[11] * m[14] - m[9] * m[6] * m[15] + m[9] * m[7] * m[14] + m[13] * m[6] * m[11] - m[13] * m[7] * m[10];
		inv[4] = -m[4] * m[10] * m[15] + m[4] * m[11] * m[14] + m[8] * m[6] * m[15] - m[8] * m[7] * m[14] - m[12] * m[6] * m[11] + m[12] * m[7] * m[10];
		inv[8] = m[4] * m[9] * m[15] - m[4] * m[11] * m[13] - m[8] * m[5] * m[15] + m[8] * m[7] * m[13] + m[12] * m[5] * m[11] - m[12] * m[7] * m[9];
		inv[12] = -m[4] * m[9] * m[14] + m[4] * m[10] * m[13] + m[8] * m[5] * m[14] - m[8] * m[6] * m[13] - m[12] * m[5] * m[10] + m[12] * m[6] * m[9];
		inv[1] = -m[1] * m[10] * m[15] + m[1] * m[11] * m[14] + m[9] * m[2] * m[15] - m[9] * m[3] * m[14] - m[13] * m[2] * m[11] + m[13] * m[3] * m[10];
		inv[5] = m[0] * m[10] * m[15] - m[0] * m[11] * m[14] - m[8] * m[2] * m[15] + m[8] * m[3] * m[14] + m[12] * m[2] * m[11] - m[12] * m[3] * m[10];
		inv[9] = -m[0] * m[9] * m[15] + m[0] * m[11] * m[13] + m[8] * m[1] * m[15] - m[8] * m[3] * m[13] - m[12] * m[1] * m[11] + m[12] * m[3] * m[9];
		inv[13] = m[0] * m[9] * m[14] - m[0] * m[10] * m[13] - m[8] * m[1] * m[14] + m[8] * m[2] * m[13] + m[12] * m[1] * m[10] - m[12] * m[2] * m[9];
		inv[2] = m[1] * m[6] * m[15] - m[1] * m[7] * m[14] - m[5] * m[2] * m[15] + m[5] * m[3] * m[14] + m[13] * m[2] * m[7] - m[13] * m[3] * m[6];
		inv[6] = -m[0] * m[6] * m[15] + m[0] * m[7] * m[14] + m[4] * m[2] * m[15] - m[4] * m[3] * m[14] - m[12] * m[2] * m[7] + m[12] * m[3] * m[6];
		inv[10] = m[0] * m[5] * m[15] - m[0] * m[7] * m[13] - m[4] * m[1] * m[15] + m[4] * m[3] * m[13] + m[12] * m[1] * m[7] - m[12] * m[3] * m[5];
		inv[14] = -m[0] * m[5] * m[14] + m[0] * m[6] * m[13] + m[4] * m[1] * m[14] - m[4] * m[2] * m[13] - m[12] * m[1] * m[6] + m[12] * m[2] * m[5];
		inv[3] = -m[1] * m[6] * m[11] + m[1] * m[7] * m[10] + m[5] * m[2] * m[11] - m[5] * m[3] * m[10] - m[9] * m[2] * m[7] + m[9] * m[3] * m[6];
		inv[7] = m[0] * m[6] * m[11] - m[0] * m[7] * m[10] - m[4] * m[2] * m[11] + m[4] * m[3] * m[10] + m[8] * m[2] * m[7] - m[8] * m[3] * m[6];
		inv[11] = -m[0] * m[5] * m[11] + m[0] * m[7] * m[9] + m[4] * m[1] * m[11] - m[4] * m[3] * m[9] - m[8] * m[1] * m[7] + m[8] * m[3] * m[5];
		inv[15] = m[0] * m[5] * m[10] - m[0] * m[6] * m[9] - m[4] * m[1] * m[10] + m[4] * m[2] * m[9] + m[8] * m[1] * m[6] - m[8] * m[2] * m[5];
		float det = m[0] * inv[0] + m[1] * inv[4] + m[2] * inv[8] + m[3] * inv[12];
		if (det == 0) {
			return Matrix(); //return default identity matrix to avoid crashes 
		}
		det = 1.0 / det;
		for (int i = 0; i < 16; i++) {
			inv[i] = inv[i] * det;
		}
		return inv;
	}

	static Matrix perspective(const float _near, const float _far, const float _aspect, const float _fov) {
		Matrix pers;
		memset(pers.m, 0, sizeof(float) * 16);
		float t = 1.0f / (tanf(_fov * 0.5f * 3.141592654f / 180.0f));
		pers.a[0][0] = t / _aspect;
		pers.a[1][1] = t;
		pers.a[2][2] = _far / (_far - _near);
		pers.a[2][3] = -(_far * _near) / (_far - _near);
		pers.a[3][2] = 1.0f;
		return pers;
	}

	static Matrix rotateAxis(const Vec3& axis, float angle) {
		Vec3 u = axis.normalize();
		float c = cosf(angle);
		float s = sinf(angle);
		float t = 1.0f - c;
		return Matrix(
			t * u.x * u.x + c, t * u.x * u.y + s * u.z, t * u.x * u.z - s * u.y, 0,
			t * u.x * u.y - s * u.z, t * u.y * u.y + c, t * u.y * u.z + s * u.x, 0,
			t * u.x * u.z + s * u.y, t * u.y * u.z - s * u.x, t * u.z * u.z + c, 0,
			0, 0, 0, 1);
	}

	static Matrix lookAt(const Vec3& _from, const Vec3& _to, const Vec3& _up) {
		Matrix mat;
		Vec3 dir = (_to - _from).normalize();
		Vec3 left = Cross(_up, dir).normalize();
		Vec3 newUp = Cross(dir, left);
		mat.a[0][0] = left.x;
		mat.a[0][1] = left.y;
		mat.a[0][2] = left.z;
		mat.a[1][0] = newUp.x;
		mat.a[1][1] = newUp.y;
		mat.a[1][2] = newUp.z;
		mat.a[2][0] = dir.x;
		mat.a[2][1] = dir.y;
		mat.a[2][2] = dir.z;
		mat.a[0][3] = -dot(_from, left);
		mat.a[1][3] = -dot(_from, newUp);
		mat.a[2][3] = -dot(_from, dir);
		mat.a[3][3] = 1;
		return mat;
	}

	static Matrix Lerp(const Matrix& A, const Matrix& B, float t);
};

//class SphereCoordinates {
//public:
//	float theta, phi;
//
//	//default constructor
//	SphereCoordinates() : theta(0), phi(0) {}
//
//	//spherical coord constructor
//	SphereCoordinates(float _theta, float _phi) : theta(_theta), phi(_phi) {}
//
//	//cartesian coord constructor
//	SphereCoordinates(float x, float y, float z) {
//		FromVec3(x, y, z);
//	}
//
//	//cartesian to spherical
//	void FromVec3(float x, float y, float z) { //obtain theta and phi from vector - z-up shading
//		theta = acos(x / z);
//		phi = atan2f(y, x);
//	}
//
//	//sphereical to cartesian
//	Vec3 ToVec3() { // returns a Vec3 given theta and phi - z-up shading
//		return Vec3(sinf(theta) * cosf(phi), sinf(theta) * sinf(phi), cosf(theta));
//	}
//};

class Quaternion {
public:
	union {
		struct {
			float a, b, c, d;
		};
		float q[4];
	};

	//default constructor
	Quaternion() {
		a = 0;
		b = 0;
		c = 0;
		d = 0;
	}
	//initilised constuctor
	Quaternion(float x, float y, float z, float w) {
		a = x;
		b = y;
		c = z;
		d = w;
	}
	/*
	//add
	Quaternion operator+(const Quaternion& r) const {
		return Quaternion(a + r.a, b + r.b, c + r.c, d + r.d);
	}
	//subtract
	Quaternion operator-(const Quaternion& r) const {
		return Quaternion(a - r.a, b - r.b, c - r.c, d - r.d);
	}
	//multiply
	Quaternion operator*(const Quaternion& r) const {
		return Quaternion(
			a * r.a - b * r.b - c * r.c - d * r.d,
			a * r.b + b * r.a + c * r.d - d * r.c,
			a * r.c - b * r.d + c * r.a + d * r.b,
			a * r.d + b * r.c - c * r.b + d * r.a);
	}

	//scale multiplication
	Quaternion operator*(float s) const {
		return Quaternion(a * s, b * s, c * s, d * s);
	}*/

	Quaternion operator*(Quaternion q1) {
		Quaternion v;
		v.a = ((d * q1.a) + (a * q1.d) + (b * q1.c) - (c * q1.b));
		v.b = ((d * q1.b) - (a * q1.c) + (b * q1.d) + (c * q1.a));
		v.c = ((d * q1.c) + (a * q1.b) - (b * q1.a) + (c * q1.d));
		v.d = ((d * q1.d) - (a * q1.a) - (b * q1.b) - (c * q1.c));
		return v;
	}

	//get length
	float norm() {
		return sqrtf(SQ(a) + SQ(b) + SQ(c) + SQ(d));
	}

	//normalize - returns a unit Quaternion
	void Normalize() {
		float n = 1.0f / sqrtf(SQ(a) + SQ(b) + SQ(c) + SQ(d));
		a *= n;
		b *= n;
		c *= n;
		d *= n;
	}

	//conjugate - invert rotation 
	void Conjugate() {
		a = -a;
		b = -b;
		c = -c;
	}

	void invert() {
		Conjugate();
		Normalize();
	}

	//negate, same rotation
	//Quaternion operator-() const {
	//	return Quaternion{ -a, -b, -c, -d };
	//}

	////dot product
	//float dot(const Quaternion& r) const {
	//	return a * r.a + b * r.b + c * r.c + d * r.d;
	//}

	void rotateAboutAxis(Vec3 pt, float angle, Vec3 axis) {
		Quaternion q1, p, qinv;
		q1.a = sinf(0.5f * angle) * axis.x;
		q1.b = sinf(0.5f * angle) * axis.y;
		q1.c = sinf(0.5f * angle) * axis.z;
		q1.d = cosf(0.5f * angle);
		p.a = pt.x;
		p.b = pt.y;
		p.c = pt.z;
		p.d = 0;
		qinv = q1;
		qinv.invert();
		q1 = q1 * p;
		q1 = q1 * qinv;
		a = q1.a;
		b = q1.b;
		c = q1.c;
		d = q1.d;
	}

	//slerp - smoothly interpolates between two rotations
	static Quaternion slerp(Quaternion q1, Quaternion q2, float t) { //t is interpolation factor
		//if (t < 0.0f) { t = 0.0f; }
		//if (t > 1.0f) { t = 1.0f; }
		//float cosTheta = q1.Dot(q2); //check how much one quat points in the same direction as other quat
		//Quaternion q2Version2 = q2;
		//if (cosTheta < 0.0f) { //if the quats are opposite, invert one to take the shorter path
		//	q2Version2 = q2Version2 * -1.0f;
		//	cosTheta = -cosTheta;
		//}
		//const float EPSILON = 1e-6f; //very small value used to prevent precision errors if q1 and q2 are nearly identical
		//if (cosTheta > 1.0f - EPSILON) {
		//	return (q1 * (1.0f - t) + q2Version2 * t).normalize(); //use lerp instead for very small rotations
		//}
		//float theta = acosf(cosTheta); //the angle between the quats 
		//float sinTheta = sinf(theta); //normalise the interpolation 
		//float w1 = sinf((1.0f - t) * theta) / sinTheta; //calcuate weights of interpolation
		//float w2 = sinf(t * theta) / sinTheta;
		////multiply each quaternion by its weight, add them, and normalize this
		//return (q1 * w1 + q2Version2 * w2).normalize();
		////this represents the rotation between q1 and q2 at fraction t

		Quaternion qr;
		float dp = q1.a * q2.a + q1.b * q2.b + q1.c * q2.c + q1.d * q2.d;
		Quaternion q11 = dp < 0 ? -q1 : q1;
		dp = dp > 0 ? dp : -dp;
		float theta = acosf(clamp(dp, -1.0f, 1.0f));
		if (theta == 0)
		{
			return q1;
		}
		float d = sinf(theta);
		float a = sinf((1 - t) * theta);
		float b = sinf(t * theta);
		float coeff1 = a / d;
		float coeff2 = b / d;
		qr.a = coeff1 * q11.a + coeff2 * q2.a;
		qr.b = coeff1 * q11.b + coeff2 * q2.b;
		qr.c = coeff1 * q11.c + coeff2 * q2.c;
		qr.d = coeff1 * q11.d + coeff2 * q2.d;
		qr.Normalize();
		return qr;
	}

	Quaternion operator-() {
		return Quaternion(-a, -b, -c, -d);
	}

	//convert quaternion to 4x4 rotation matrix
	Matrix toMatrix() {
		float aa = a * a;
		float ab = a * b;
		float ac = a * c;
		float bb = b * b;
		float cc = c * c;
		float bc = b * c;
		float da = d * a;
		float db = d * b;
		float dc = d * c;
		Matrix matrix;
		matrix[0] = 1.0f - 2.0f * (bb + cc);
		matrix[1] = 2.0f * (ab - dc);
		matrix[2] = 2.0f * (ac + db);
		matrix[3] = 0.0;
		matrix[4] = 2.0f * (ab + dc);
		matrix[5] = 1.0f - 2.0f * (aa + cc);
		matrix[6] = 2.0f * (bc - da);
		matrix[7] = 0.0;
		matrix[8] = 2.0f * (ac - db);
		matrix[9] = 2.0f * (bc + da);
		matrix[10] = 1.0f - 2.0f * (aa + bb);
		matrix[11] = 0.0;
		matrix[12] = 0;
		matrix[13] = 0;
		matrix[14] = 0;
		matrix[15] = 1;
		return matrix;
	}

	static Quaternion fromMatrix(const Matrix& m) {
		Quaternion q;
		float trace = m.a[0][0] + m.a[1][1] + m.a[2][2];

		if (trace > 0.0f) {
			float s = sqrtf(trace + 1.0f) * 2.0f;
			q.d = 0.25f * s;
			q.a = (m.a[2][1] - m.a[1][2]) / s;
			q.b = (m.a[0][2] - m.a[2][0]) / s;
			q.c = (m.a[1][0] - m.a[0][1]) / s;
		}
		else if (m.a[0][0] > m.a[1][1] && m.a[0][0] > m.a[2][2]) {
			float s = sqrtf(1.0f + m.a[0][0] - m.a[1][1] - m.a[2][2]) * 2.0f;
			q.d = (m.a[2][1] - m.a[1][2]) / s;
			q.a = 0.25f * s;
			q.b = (m.a[0][1] + m.a[1][0]) / s;
			q.c = (m.a[0][2] + m.a[2][0]) / s;
		}
		else if (m.a[1][1] > m.a[2][2]) {
			float s = sqrtf(1.0f + m.a[1][1] - m.a[0][0] - m.a[2][2]) * 2.0f;
			q.d = (m.a[0][2] - m.a[2][0]) / s;
			q.a = (m.a[0][1] + m.a[1][0]) / s;
			q.b = 0.25f * s;
			q.c = (m.a[1][2] + m.a[2][1]) / s;
		}
		else {
			float s = sqrtf(1.0f + m.a[2][2] - m.a[0][0] - m.a[1][1]) * 2.0f;
			q.d = (m.a[1][0] - m.a[0][1]) / s;
			q.a = (m.a[0][2] + m.a[2][0]) / s;
			q.b = (m.a[1][2] + m.a[2][1]) / s;
			q.c = 0.25f * s;
		}

		q.Normalize();
		return q;
	}

	////multiple two quaternions together
	//Quaternion quatMul(const Quaternion& q1, const Quaternion& q2) {
	//	return Quaternion(
	//		q1.d * q2.d - q1.a * q2.a - q1.b * q2.b - q1.c * q2.c,
	//		q1.d * q2.a + q1.a * q2.d + q1.b * q2.c - q1.c * q2.b,
	//		q1.d * q2.b - q1.a * q2.c + q1.b * q2.d + q1.c * q2.a,
	//		q1.d * q2.c + q1.a * q2.b - q1.b * q2.a + q1.c * q2.d);
	//}

	////build quaternion from axis-angle
	//Quaternion FromAxisAngle(const Vec3& axis, float angleRadians) {
	//	Vec3 v = axis.normalize(); //normalise the vector so unit quaternion or rotation is invalid
	//	float halfAngle = angleRadians * 0.5f; //halve the radians angle
	//	float s = sin(halfAngle); //set up sin (radians angle / 2)
	//	float w = cos(halfAngle); //set up cos (radians angle / 2)
	//	return Quaternion(
	//		v.x * s, //vector x * sin half angle
	//		v.y * s, //vector y * sin half angle
	//		v.z * s, //vector z * sin half angle
	//		w); //just cos angle
	//}
};

inline Matrix Matrix::Lerp(const Matrix& A, const Matrix& B, float t) {
	t = clamp(t, 0.0f, 1.0f);

	//extract translation
	Vec3 posA(A.a[0][3], A.a[1][3], A.a[2][3]);
	Vec3 posB(B.a[0][3], B.a[1][3], B.a[2][3]);

	//extract scale
	Vec3 scaleA(
		Vec3(A.a[0][0], A.a[0][1], A.a[0][2]).Length(),
		Vec3(A.a[1][0], A.a[1][1], A.a[1][2]).Length(),
		Vec3(A.a[2][0], A.a[2][1], A.a[2][2]).Length());

	Vec3 scaleB(
		Vec3(B.a[0][0], B.a[0][1], B.a[0][2]).Length(),
		Vec3(B.a[1][0], B.a[1][1], B.a[1][2]).Length(),
		Vec3(B.a[2][0], B.a[2][1], B.a[2][2]).Length());

	//remove scale to get pure rotation
	Matrix rotA = A;
	Matrix rotB = B;

	if (scaleA.x != 0) { rotA.a[0][0] /= scaleA.x; rotA.a[0][1] /= scaleA.x; rotA.a[0][2] /= scaleA.x; }
	if (scaleA.y != 0) { rotA.a[1][0] /= scaleA.y; rotA.a[1][1] /= scaleA.y; rotA.a[1][2] /= scaleA.y; }
	if (scaleA.z != 0) { rotA.a[2][0] /= scaleA.z; rotA.a[2][1] /= scaleA.z; rotA.a[2][2] /= scaleA.z; }

	if (scaleB.x != 0) { rotB.a[0][0] /= scaleB.x; rotB.a[0][1] /= scaleB.x; rotB.a[0][2] /= scaleB.x; }
	if (scaleB.y != 0) { rotB.a[1][0] /= scaleB.y; rotB.a[1][1] /= scaleB.y; rotB.a[1][2] /= scaleB.y; }
	if (scaleB.z != 0) { rotB.a[2][0] /= scaleB.z; rotB.a[2][1] /= scaleB.z; rotB.a[2][2] /= scaleB.z; }

	//convert to quaternions
	Quaternion qA = Quaternion::fromMatrix(rotA);
	Quaternion qB = Quaternion::fromMatrix(rotB);

	//interpolate
	Vec3 pos = lerp(posA, posB, t);
	Vec3 scale = lerp(scaleA, scaleB, t);
	Quaternion rot = Quaternion::slerp(qA, qB, t);

	//recompose
	return Matrix::scaling(scale) *
		rot.toMatrix() *
		Matrix::translation(pos);
}

class Frame {
public:
	Vec3 u;
	Vec3 v;
	Vec3 w;
	void fromVector(const Vec3& n) {
		// Gram-Schmit
		w = n.normalize();
		if (fabsf(w.x) > fabsf(w.y)) {
			float l = 1.0f / sqrtf(w.x * w.x + w.z * w.z);
			u = Vec3(w.z * l, 0.0f, -w.x * l);
		}
		else {
			float l = 1.0f / sqrtf(w.y * w.y + w.z * w.z);
			u = Vec3(0, w.z * l, -w.y * l);
		}
		v = Cross(w, u);
	}
	void fromVectorTangent(const Vec3& n, const Vec3& t) {
		w = n.normalize();
		u = t.normalize();
		v = Cross(w, u);
	}
	Vec3 toLocal(const Vec3& vec) const {
		return Vec3(dot(vec, u), dot(vec, v), dot(vec, w));
	}
	Vec3 toWorld(const Vec3& vec) const {
		return ((u * vec.x) + (v * vec.y) + (w * vec.z));
	}
};

Vec3 sphericalToVector(const float theta, const float phi) {
	float ct = cosf(theta);
	float st = sqrtf(1.0f - (ct * ct));
	return Vec3(sinf(phi) * st, ct, cosf(phi) * st);
}

/*
//colour class with 3 components
class Colour {
public:
	union {
		struct {
			float r;
			float g;
			float b;
		};
		float c[3];
	};

	Colour() : r(0.0f), g(0.0f), b(0.0f) {}
	Colour(float r_, float g_, float b_) : r(r_), g(g_), b(b_) {}

	Colour(unsigned char r_, unsigned char g_, unsigned char b_) {
		r = r_ / 255.0f;
		g = g_ / 255.0f;
		b = b_ / 255.0f;
	}

	Colour operator+(const Colour& colour) const {
		return Colour(r + colour.r, g + colour.g, b + colour.b);
	}

	Colour operator +=(const Colour& colour) {
		r += colour.r;
		g += colour.g;
		b += colour.b;
		return *this;
	}

	Colour operator*(const Colour& colour) const {
		return Colour(r * colour.r, g * colour.g, b * colour.b);
	}

	Colour operator*=(const float s) {
		r *= s; g *= s; b *= s;
		return *this;
	}

	Colour operator/(const float s) const {
		float inv = 1.0f / s;
		return Colour(r * inv, g * inv, b * inv);
	}
};

//colour class with 4 components including a for alpha
class Colour2 {
public:
	union {
		struct {
			float r;
			float g;
			float b;
			float a;
		};
		float c[4];
	};

	Colour2() : r(0.0f), g(0.0f), b(0.0f), a(1.0f) {}
	Colour2(float r_, float g_, float b_, float a_ = 1.0f) : r(r_), g(g_), b(b_), a(a_) {}

	Colour2(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_) {
		r = r_ / 255.0f;
		g = g_ / 255.0f;
		b = b_ / 255.0f;
		a = a_ / 255.0f;
	}

	Colour2 operator+(const Colour2& colour) const {
		return Colour2(r + colour.r, g + colour.g, b + colour.b, a + colour.a);
	}

	Colour2 operator +=(const Colour2& colour) {
		r += colour.r;
		g += colour.g;
		b += colour.b;
		a += colour.a;
		return *this;
	}

	Colour2 operator*(const Colour2& colour) const {
		return Colour2(r * colour.r, g * colour.g, b * colour.b, a * colour.a);
	}

	Colour2 operator*=(const float s) {
		r *= s; g *= s; b *= s; a *= s;
		return *this;
	}

	Colour2 operator/(const float s) const {
		float inv = 1.0f / s;
		return Colour2(r * inv, g * inv, b * inv, a * inv);
	}
}; */