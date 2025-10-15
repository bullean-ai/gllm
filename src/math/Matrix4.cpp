#include "Math/Matrix4.h"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace Engine {
namespace Math {

Matrix4::Matrix4() {
    // Initialize as zero matrix
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            elements[i][j] = 0.0f;
        }
    }
}

Matrix4::Matrix4(float diagonal) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            elements[i][j] = (i == j) ? diagonal : 0.0f;
        }
    }
}

Matrix4 Matrix4::Identity() {
    return Matrix4(1.0f);
}

Matrix4 Matrix4::Translate(const Vector3& translation) {
    Matrix4 result(1.0f); // Start with identity matrix
    result.elements[0][3] = translation.x;
    result.elements[1][3] = translation.y;
    result.elements[2][3] = translation.z;
    return result;
}

Matrix4 Matrix4::Rotate(float angle, const Vector3& axis) {
    Matrix4 result(1.0f);
    
    float r = angle * M_PI / 180.0f; // Convert to radians
    float c = cos(r);
    float s = sin(r);
    float omc = 1.0f - c; // One minus cosine
    
    Vector3 normalizedAxis = axis.Normalize();
    float x = normalizedAxis.x;
    float y = normalizedAxis.y;
    float z = normalizedAxis.z;
    
    result.elements[0][0] = x * x * omc + c;
    result.elements[0][1] = x * y * omc - z * s;
    result.elements[0][2] = x * z * omc + y * s;
    
    result.elements[1][0] = y * x * omc + z * s;
    result.elements[1][1] = y * y * omc + c;
    result.elements[1][2] = y * z * omc - x * s;
    
    result.elements[2][0] = z * x * omc - y * s;
    result.elements[2][1] = z * y * omc + x * s;
    result.elements[2][2] = z * z * omc + c;
    
    return result;
}

Matrix4 Matrix4::Scale(const Vector3& scale) {
    Matrix4 result(1.0f); // Start with identity matrix
    result.elements[0][0] = scale.x;
    result.elements[1][1] = scale.y;
    result.elements[2][2] = scale.z;
    return result;
}

Matrix4 Matrix4::Perspective(float fov, float aspectRatio, float near, float far) {
    Matrix4 result(0.0f);
    
    float tanHalfFov = tan(fov * M_PI / 360.0f); // tan(fov/2)
    
    result.elements[0][0] = 1.0f / (aspectRatio * tanHalfFov);
    result.elements[1][1] = 1.0f / tanHalfFov;
    result.elements[2][2] = -(far + near) / (far - near);
    result.elements[2][3] = -(2.0f * far * near) / (far - near);
    result.elements[3][2] = -1.0f;
    
    return result;
}

Matrix4 Matrix4::Orthographic(float left, float right, float bottom, float top, float near, float far) {
    Matrix4 result(1.0f);
    
    result.elements[0][0] = 2.0f / (right - left);
    result.elements[1][1] = 2.0f / (top - bottom);
    result.elements[2][2] = -2.0f / (far - near);
    
    result.elements[0][3] = -(right + left) / (right - left);
    result.elements[1][3] = -(top + bottom) / (top - bottom);
    result.elements[2][3] = -(far + near) / (far - near);
    
    return result;
}

Matrix4 Matrix4::LookAt(const Vector3& position, const Vector3& target, const Vector3& up) {
    Vector3 forward = (target - position).Normalize();
    Vector3 right = forward.Cross(up).Normalize();
    Vector3 newUp = right.Cross(forward);
    
    Matrix4 result(1.0f);
    result.elements[0][0] = right.x;
    result.elements[1][0] = right.y;
    result.elements[2][0] = right.z;
    result.elements[0][1] = newUp.x;
    result.elements[1][1] = newUp.y;
    result.elements[2][1] = newUp.z;
    result.elements[0][2] = -forward.x;
    result.elements[1][2] = -forward.y;
    result.elements[2][2] = -forward.z;
    
    result.elements[0][3] = -right.Dot(position);
    result.elements[1][3] = -newUp.Dot(position);
    result.elements[2][3] = forward.Dot(position);
    
    return result;
}

Matrix4 Matrix4::operator*(const Matrix4& other) const {
    Matrix4 result;
    
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            result.elements[i][j] = 0.0f;
            for (int k = 0; k < 4; k++) {
                result.elements[i][j] += elements[i][k] * other.elements[k][j];
            }
        }
    }
    
    return result;
}

Vector3 Matrix4::operator*(const Vector3& vector) const {
    float w = elements[3][0] * vector.x + 
              elements[3][1] * vector.y + 
              elements[3][2] * vector.z + 
              elements[3][3];
    
    if (w == 0.0f) w = 1.0f; // Avoid division by zero
    
    float x = elements[0][0] * vector.x + 
              elements[0][1] * vector.y + 
              elements[0][2] * vector.z + 
              elements[0][3];
              
    float y = elements[1][0] * vector.x + 
              elements[1][1] * vector.y + 
              elements[1][2] * vector.z + 
              elements[1][3];
              
    float z = elements[2][0] * vector.x + 
              elements[2][1] * vector.y + 
              elements[2][2] * vector.z + 
              elements[2][3];
    
    return Vector3(x / w, y / w, z / w);
}

void Matrix4::SetElement(int row, int col, float value) {
    if (row >= 0 && row < 4 && col >= 0 && col < 4) {
        elements[row][col] = value;
    }
}

float Matrix4::GetElement(int row, int col) const {
    if (row >= 0 && row < 4 && col >= 0 && col < 4) {
        return elements[row][col];
    }
    return 0.0f;
}

} // namespace Math
} // namespace Engine