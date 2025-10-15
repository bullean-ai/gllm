#pragma once

#include <cmath>

namespace Engine {
namespace Math {

struct Vector3 {
    float x, y, z;

    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vector3(float x, float y, float z) : x(x), y(y), z(z) {}

    // Basic operations
    Vector3 operator+(const Vector3& other) const;
    Vector3 operator-(const Vector3& other) const;
    Vector3 operator*(float scalar) const;
    Vector3 operator/(float scalar) const;

    // Assignment operations
    Vector3& operator+=(const Vector3& other);
    Vector3& operator-=(const Vector3& other);
    Vector3& operator*=(float scalar);
    Vector3& operator/=(float scalar);

    // Comparison operations
    bool operator==(const Vector3& other) const;
    bool operator!=(const Vector3& other) const;

    // Vector operations
    float Length() const;
    float LengthSquared() const;
    Vector3 Normalize() const;
    float Dot(const Vector3& other) const;
    Vector3 Cross(const Vector3& other) const;
};

} // namespace Math
} // namespace Engine