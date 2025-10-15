#include "Math/Quaternion.h"
#include "Math/Matrix4.h"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace Engine {
namespace Math {

Quaternion::Quaternion() : x(0.0f), y(0.0f), z(0.0f), w(1.0f) {}

Quaternion::Quaternion(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}

Quaternion Quaternion::Identity() {
    return Quaternion(0.0f, 0.0f, 0.0f, 1.0f);
}

Quaternion Quaternion::FromAxisAngle(const Vector3& axis, float angle) {
    float halfAngle = angle * M_PI / 360.0f; // Convert to radians and halve
    float s = sin(halfAngle);
    
    Vector3 normalizedAxis = axis.Normalize();
    
    return Quaternion(
        normalizedAxis.x * s,
        normalizedAxis.y * s,
        normalizedAxis.z * s,
        cos(halfAngle)
    );
}

Quaternion Quaternion::FromEulerAngles(float pitch, float yaw, float roll) {
    // Convert degrees to radians
    pitch *= M_PI / 180.0f;
    yaw *= M_PI / 180.0f;
    roll *= M_PI / 180.0f;
    
    float pitchOver2 = pitch * 0.5f;
    float yawOver2 = yaw * 0.5f;
    float rollOver2 = roll * 0.5f;
    
    float sinp = sin(pitchOver2);
    float siny = sin(yawOver2);
    float sinr = sin(rollOver2);
    float cosp = cos(pitchOver2);
    float cosy = cos(yawOver2);
    float cosr = cos(rollOver2);
    
    float x = sinr * cosp * cosy - cosr * sinp * siny;
    float y = cosr * sinp * cosy + sinr * cosp * siny;
    float z = cosr * cosp * siny - sinr * sinp * cosy;
    float w = cosr * cosp * cosy + sinr * sinp * siny;
    
    return Quaternion(x, y, z, w);
}

Quaternion Quaternion::FromRotationMatrix(const Matrix4& matrix) {
    float trace = matrix.GetElement(0, 0) + matrix.GetElement(1, 1) + matrix.GetElement(2, 2);
    
    if (trace > 0) {
        float s = sqrt(trace + 1.0f) * 2.0f; // s=4*qw
        float qw = 0.25f * s;
        float qx = (matrix.GetElement(2, 1) - matrix.GetElement(1, 2)) / s;
        float qy = (matrix.GetElement(0, 2) - matrix.GetElement(2, 0)) / s;
        float qz = (matrix.GetElement(1, 0) - matrix.GetElement(0, 1)) / s;
        
        return Quaternion(qx, qy, qz, qw);
    } else if (matrix.GetElement(0, 0) > matrix.GetElement(1, 1) && matrix.GetElement(0, 0) > matrix.GetElement(2, 2)) {
        float s = sqrt(1.0f + matrix.GetElement(0, 0) - matrix.GetElement(1, 1) - matrix.GetElement(2, 2)) * 2.0f; // s=4*qx
        float qx = 0.25f * s;
        float qy = (matrix.GetElement(0, 1) + matrix.GetElement(1, 0)) / s;
        float qz = (matrix.GetElement(0, 2) + matrix.GetElement(2, 0)) / s;
        float qw = (matrix.GetElement(2, 1) - matrix.GetElement(1, 2)) / s;
        
        return Quaternion(qx, qy, qz, qw);
    } else if (matrix.GetElement(1, 1) > matrix.GetElement(2, 2)) {
        float s = sqrt(1.0f + matrix.GetElement(1, 1) - matrix.GetElement(0, 0) - matrix.GetElement(2, 2)) * 2.0f; // s=4*qy
        float qx = (matrix.GetElement(0, 1) + matrix.GetElement(1, 0)) / s;
        float qy = 0.25f * s;
        float qz = (matrix.GetElement(1, 2) + matrix.GetElement(2, 1)) / s;
        float qw = (matrix.GetElement(0, 2) - matrix.GetElement(2, 0)) / s;
        
        return Quaternion(qx, qy, qz, qw);
    } else {
        float s = sqrt(1.0f + matrix.GetElement(2, 2) - matrix.GetElement(0, 0) - matrix.GetElement(1, 1)) * 2.0f; // s=4*qz
        float qx = (matrix.GetElement(0, 2) + matrix.GetElement(2, 0)) / s;
        float qy = (matrix.GetElement(1, 2) + matrix.GetElement(2, 1)) / s;
        float qz = 0.25f * s;
        float qw = (matrix.GetElement(1, 0) - matrix.GetElement(0, 1)) / s;
        
        return Quaternion(qx, qy, qz, qw);
    }
}

Quaternion Quaternion::operator*(const Quaternion& other) const {
    return Quaternion(
        w * other.x + x * other.w + y * other.z - z * other.y,
        w * other.y + y * other.w + z * other.x - x * other.z,
        w * other.z + z * other.w + x * other.y - y * other.x,
        w * other.w - x * other.x - y * other.y - z * other.z
    );
}

Vector3 Quaternion::operator*(const Vector3& vector) const {
    Quaternion vectorQuat(vector.x, vector.y, vector.z, 0.0f);
    Quaternion result = *this * vectorQuat * this->Conjugate();
    return Vector3(result.x, result.y, result.z);
}

Quaternion Quaternion::operator*(float scalar) const {
    return Quaternion(x * scalar, y * scalar, z * scalar, w * scalar);
}

Quaternion Quaternion::operator/(float scalar) const {
    if (scalar != 0.0f) {
        return Quaternion(x / scalar, y / scalar, z / scalar, w / scalar);
    }
    return Quaternion(x, y, z, w); // Return unchanged if scalar is zero to avoid division by zero
}

Quaternion Quaternion::operator+(const Quaternion& other) const {
    return Quaternion(x + other.x, y + other.y, z + other.z, w + other.w);
}

Quaternion& Quaternion::operator*=(const Quaternion& other) {
    *this = *this * other;
    return *this;
}

Quaternion& Quaternion::operator*=(float scalar) {
    x *= scalar;
    y *= scalar;
    z *= scalar;
    w *= scalar;
    return *this;
}

Quaternion& Quaternion::operator/=(float scalar) {
    if (scalar != 0.0f) {
        x /= scalar;
        y /= scalar;
        z /= scalar;
        w /= scalar;
    }
    return *this;
}

Quaternion& Quaternion::operator+=(const Quaternion& other) {
    x += other.x;
    y += other.y;
    z += other.z;
    w += other.w;
    return *this;
}

float Quaternion::Length() const {
    return sqrt(x * x + y * y + z * z + w * w);
}

Quaternion Quaternion::Normalize() const {
    float len = Length();
    if (len > 0.0f) {
        return *this / len;
    }
    return Identity();
}

Quaternion Quaternion::Conjugate() const {
    return Quaternion(-x, -y, -z, w);
}

Quaternion Quaternion::Inverse() const {
    return Conjugate() / (x * x + y * y + z * z + w * w);
}

Matrix4 Quaternion::ToRotationMatrix() const {
    float xx = x * x;
    float yy = y * y;
    float zz = z * z;
    float xy = x * y;
    float xz = x * z;
    float yz = y * z;
    float wx = w * x;
    float wy = w * y;
    float wz = w * z;
    
    Matrix4 result;
    result.SetElement(0, 0, 1.0f - 2.0f * (yy + zz));
    result.SetElement(0, 1, 2.0f * (xy - wz));
    result.SetElement(0, 2, 2.0f * (xz + wy));
    result.SetElement(1, 0, 2.0f * (xy + wz));
    result.SetElement(1, 1, 1.0f - 2.0f * (xx + zz));
    result.SetElement(1, 2, 2.0f * (yz - wx));
    result.SetElement(2, 0, 2.0f * (xz - wy));
    result.SetElement(2, 1, 2.0f * (yz + wx));
    result.SetElement(2, 2, 1.0f - 2.0f * (xx + yy));
    
    return result;
}

} // namespace Math
} // namespace Engine