#pragma once

#include "Vector3.h"

namespace Engine {
namespace Math {

struct Matrix4 {
    float elements[4][4];

    Matrix4();
    Matrix4(float diagonal);

    static Matrix4 Identity();
    static Matrix4 Translate(const Vector3& translation);
    static Matrix4 Rotate(float angle, const Vector3& axis);
    static Matrix4 Scale(const Vector3& scale);
    static Matrix4 Perspective(float fov, float aspectRatio, float near, float far);
    static Matrix4 Orthographic(float left, float right, float bottom, float top, float near, float far);
    static Matrix4 LookAt(const Vector3& position, const Vector3& target, const Vector3& up);

    Matrix4 operator*(const Matrix4& other) const;
    Vector3 operator*(const Vector3& vector) const;

    void SetElement(int row, int col, float value);
    float GetElement(int row, int col) const;
};

} // namespace Math
} // namespace Engine