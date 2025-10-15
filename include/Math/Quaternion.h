#pragma once

#include "Vector3.h"

namespace Engine {
namespace Math {

struct Quaternion {
    float x, y, z, w;

    Quaternion();
    Quaternion(float x, float y, float z, float w);

    static Quaternion Identity();
    static Quaternion FromAxisAngle(const Vector3& axis, float angle);
    static Quaternion FromEulerAngles(float pitch, float yaw, float roll);
    static Quaternion FromRotationMatrix(const class Matrix4& matrix);

    Quaternion operator*(const Quaternion& other) const;
    Vector3 operator*(const Vector3& vector) const;
    Quaternion operator*(float scalar) const;
    Quaternion operator/(float scalar) const;
    Quaternion operator+(const Quaternion& other) const;

    Quaternion& operator*=(const Quaternion& other);
    Quaternion& operator*=(float scalar);
    Quaternion& operator/=(float scalar);
    Quaternion& operator+=(const Quaternion& other);

    float Length() const;
    Quaternion Normalize() const;
    Quaternion Conjugate() const;
    Quaternion Inverse() const;

    Matrix4 ToRotationMatrix() const;
};

} // namespace Math
} // namespace Engine