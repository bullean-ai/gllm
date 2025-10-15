#pragma once

#include "Vector3.h"

namespace Engine {
namespace Math {

struct Vector4 {
    float x, y, z, w;

    Vector4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
    Vector4(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
    Vector4(const Vector3& xyz, float w) : x(xyz.x), y(xyz.y), z(xyz.z), w(w) {}

    // Basic operations
    Vector4 operator+(const Vector4& other) const;
    Vector4 operator-(const Vector4& other) const;
    Vector4 operator*(float scalar) const;
    Vector4 operator/(float scalar) const;

    // Assignment operations
    Vector4& operator+=(const Vector4& other);
    Vector4& operator-=(const Vector4& other);
    Vector4& operator*=(float scalar);
    Vector4& operator/=(float scalar);

    // Comparison operations
    bool operator==(const Vector4& other) const;
    bool operator!=(const Vector4& other) const;

    // Vector operations
    float Length() const;
    float LengthSquared() const;
    Vector4 Normalize() const;
    float Dot(const Vector4& other) const;
};

} // namespace Math
} // namespace Engine