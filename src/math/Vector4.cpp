#include "Math/Vector4.h"
#include <cmath>

namespace Engine {
namespace Math {

Vector4 Vector4::operator+(const Vector4& other) const {
    return Vector4(x + other.x, y + other.y, z + other.z, w + other.w);
}

Vector4 Vector4::operator-(const Vector4& other) const {
    return Vector4(x - other.x, y - other.y, z - other.z, w - other.w);
}

Vector4 Vector4::operator*(float scalar) const {
    return Vector4(x * scalar, y * scalar, z * scalar, w * scalar);
}

Vector4 Vector4::operator/(float scalar) const {
    return Vector4(x / scalar, y / scalar, z / scalar, w / scalar);
}

Vector4& Vector4::operator+=(const Vector4& other) {
    x += other.x;
    y += other.y;
    z += other.z;
    w += other.w;
    return *this;
}

Vector4& Vector4::operator-=(const Vector4& other) {
    x -= other.x;
    y -= other.y;
    z -= other.z;
    w -= other.w;
    return *this;
}

Vector4& Vector4::operator*=(float scalar) {
    x *= scalar;
    y *= scalar;
    z *= scalar;
    w *= scalar;
    return *this;
}

Vector4& Vector4::operator/=(float scalar) {
    x /= scalar;
    y /= scalar;
    z /= scalar;
    w /= scalar;
    return *this;
}

bool Vector4::operator==(const Vector4& other) const {
    const float epsilon = 1e-6f;
    return std::abs(x - other.x) < epsilon && 
           std::abs(y - other.y) < epsilon &&
           std::abs(z - other.z) < epsilon &&
           std::abs(w - other.w) < epsilon;
}

bool Vector4::operator!=(const Vector4& other) const {
    return !(*this == other);
}

float Vector4::Length() const {
    return std::sqrt(x * x + y * y + z * z + w * w);
}

float Vector4::LengthSquared() const {
    return x * x + y * y + z * z + w * w;
}

Vector4 Vector4::Normalize() const {
    float len = Length();
    if (len > 0.0f) {
        return *this / len;
    }
    return Vector4(0.0f, 0.0f, 0.0f, 0.0f);
}

float Vector4::Dot(const Vector4& other) const {
    return x * other.x + y * other.y + z * other.z + w * other.w;
}

} // namespace Math
} // namespace Engine