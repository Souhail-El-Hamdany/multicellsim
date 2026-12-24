#pragma once

#include <cmath>

inline constexpr float PI = 3.14159265359f;

struct Vec2 {
    float x;
    float y;

    Vec2() : x(0.0f), y(0.0f) {}
    Vec2(float x, float y) : x(x), y(y) {}

    Vec2 operator+(const Vec2& other) const {
        return Vec2{x + other.x, y + other.y};
    }

    Vec2 operator-(const Vec2& other) const {
        return Vec2{x - other.x, y - other.y};
    }

    Vec2 operator*(float scalar) const {
        return Vec2{x * scalar, y * scalar};
    }

    Vec2 operator/(float scalar) const {
        return Vec2{x / scalar, y / scalar};
    }

    Vec2& operator+=(const Vec2& other) {
        x += other.x;
        y += other.y;
        return *this;
    }

    float lengthSquared() const {
        return x * x + y * y;
    }

    float length() const {
        return std::sqrt(lengthSquared());
    }

    Vec2 normalize() const {
        const float len = length();
        return len > 1e-12f ? Vec2{x / len, y / len} : Vec2{};
    }

    float dot(const Vec2& other) const {
        return x * other.x + y * other.y;
    }

    float distanceSquared(const Vec2& other) const {
        return (x - other.x) * (x - other.x) + (y - other.y) * (y - other.y);
    }
};

// polar.x = angle in radians, polar.y = range from origin
inline Vec2 polarToCartesian(Vec2 polar, float extraAngle = 0.0f) {
    const float angle = polar.x + extraAngle;
    return Vec2(std::cos(angle) * polar.y, std::sin(angle) * polar.y);
}

// Wrap an angle to [-PI, PI].
inline float wrapAngle(float angle) {
    constexpr float TAU = 2.0f * PI;
    angle = std::fmod(angle + PI, TAU);
    if (angle < 0.0f) {
        angle += TAU;
    }
    return angle - PI;
}

// Shortest wrapped delta from -> to on a toroidal world.
inline Vec2 toroidalDelta(Vec2 from, Vec2 to, float width, float height) {
    Vec2 delta = to - from;
    const float halfWidth = width * 0.5f;
    const float halfHeight = height * 0.5f;
    if (delta.x > halfWidth) delta.x -= width;
    else if (delta.x < -halfWidth) delta.x += width;
    if (delta.y > halfHeight) delta.y -= height;
    else if (delta.y < -halfHeight) delta.y += height;
    return delta;
}

inline float toroidalDistanceSquared(Vec2 a, Vec2 b, float width, float height) {
    const Vec2 delta = toroidalDelta(a, b, width, height);
    return delta.lengthSquared();
}
