#pragma once

namespace Engine {
namespace Math {

struct Vector2 {
    float x, y;

    Vector2() : x(0.0f), y(0.0f) {}
    Vector2(float x, float y) : x(x), y(y) {}

    // Basic operations
    Vector2 operator+(const Vector2& other) const;
    Vector2 operator-(const Vector2& other) const;
    Vector2 operator*(float scalar) const;
    Vector2 operator/(float scalar) const;

    // Assignment operations
    Vector2& operator+=(const Vector2& other);
    Vector2& operator-=(const Vector2& other);
    Vector2& operator*=(float scalar);
    Vector2& operator/=(float scalar);

    // Comparison operations
    bool operator==(const Vector2& other) const;
    bool operator!=(const Vector2& other) const;

    // Vector operations
    float Length() const;
    float LengthSquared() const;
    Vector2 Normalize() const;
    float Dot(const Vector2& other) const;
};

} // namespace Math
} // namespace Engine