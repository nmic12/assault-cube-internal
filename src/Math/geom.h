#pragma once
#include <math.h>
#define PI 3.14159265358f

class Vector2
{
public:
    float x, y;
    Vector2(float x, float y) { this->x = x; this->y = y; }
    Vector2() { this->x = 0; this->y = 0; }
};
class Vector3
{
public:
    float x, y, z;
    Vector3() {};
    Vector3(const float x, const float y, const float z) : x(x), y(y), z(z) {}
    Vector3 operator + (const Vector3& rhs) const { return Vector3(x + rhs.x, y + rhs.y, z + rhs.z); }
    Vector3 operator - (const Vector3& rhs) const { return Vector3(x - rhs.x, y - rhs.y, z - rhs.z); }
    Vector3 operator * (const float& rhs) const { return Vector3(x * rhs, y * rhs, z * rhs); }
    Vector3 operator / (const float& rhs) const { return Vector3(x / rhs, y / rhs, z / rhs); }
    Vector3& operator += (const Vector3& rhs) { return *this = *this + rhs; }
    Vector3& operator -= (const Vector3& rhs) { return *this = *this - rhs; }
    Vector3& operator *= (const float& rhs) { return *this = *this * rhs; }
    Vector3& operator /= (const float& rhs) { return *this = *this / rhs; }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
    Vector3 Normalize() const { return *this * (1 / Length()); }
    float Distance(const Vector3& rhs) const { return (*this - rhs).Length(); }
};
class Vector4
{
public:
    float x, y, z, w;
    Vector4(float x, float y, float z, float w) { this->x = x; this->y = y; this->z = z; this->w = w; }
    Vector4() { this->x = 0; this->y = 0; this->z = 0; this->w = 0; }
};

typedef Vector2 vec2;
typedef Vector2 Vec2;
typedef Vector3 vec3;
typedef Vector3 Vec3;
typedef Vector4 vec4;
typedef Vector4 Vec4;

Vec3 OpenGLWorldToScreen(Vec3& pos, const float matrix[16], int windowWidth, int windowHeight);
bool WorldToScreen(Vector3 ent, Vector2& screen, float matrix[16], int windowWidth, int windowHeight);

Vec3 DegreesToRadians(const Vec3& vec);
float DegreesToRadians(float num);
Vec3 RadiansToDegrees(const Vec3& vec);
float RadiansToDegrees(float num);

Vec3 CalcAngle(const Vec3& origin, const Vec3& target);
