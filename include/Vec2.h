#ifndef VEC2_H
#define VEC2_H

#include <cmath>

class Vec2
{
public:
    Vec2(float x = 0.0f, float y = 0.0f) : x(x), y(y) {}

    Vec2 operator+(const Vec2& other) const { return Vec2(x + other.x, y + other.y); }
    Vec2 operator-(const Vec2& other) const { return Vec2(x - other.x, y - other.y); }
    Vec2 operator*(float scalar) const { return Vec2(x * scalar, y * scalar); }
    Vec2& operator+=(const Vec2& other) { x += other.x; y += other.y; return *this; }
    Vec2& operator-=(const Vec2& other) { x -= other.x; y -= other.y; return *this; }

    float Mag() const { return std::sqrt(x * x + y * y); }

    Vec2 Normalized() const {
        float mag = Mag();
        if (mag == 0.0f) return Vec2(0.0f, 0.0f);
        return Vec2(x / mag, y / mag);
    }

    float Dist(const Vec2& other) const {
        return (*this - other).Mag();
    }

    Vec2 GetRotated(float angleRad) const {
        float cs = std::cos(angleRad);
        float sn = std::sin(angleRad);
        return Vec2(x * cs - y * sn, x * sn + y * cs);
    }

    float x, y;
};

#endif
