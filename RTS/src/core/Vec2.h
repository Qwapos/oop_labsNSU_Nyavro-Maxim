#ifndef RTS_VEC2_H
#define RTS_VEC2_H
#include <cmath>

struct Vec2
{
    float x, y;
};
inline Vec2 operator+(Vec2 lhs, Vec2 rhs) { return Vec2{lhs.x + rhs.x, lhs.y + rhs.y}; }
inline Vec2 operator-(Vec2 lhs, Vec2 rhs) { return Vec2{lhs.x - rhs.x, lhs.y - rhs.y}; }
inline Vec2 operator*(Vec2 lhs, float rhs) { return Vec2{lhs.x * rhs, lhs.y * rhs}; }
inline Vec2 operator/(Vec2 lhs, float rhs) { return Vec2{lhs.x / rhs, lhs.y / rhs}; }
inline Vec2& operator+=(Vec2& lhs, Vec2 rhs) { lhs = lhs + rhs; return lhs; }
inline Vec2& operator-=(Vec2& lhs, Vec2 rhs) { lhs = lhs - rhs; return lhs; }
inline Vec2& operator*=(Vec2& lhs, float rhs) { lhs = lhs * rhs; return lhs; }
inline float length(Vec2 v) { return std::hypot(v.x, v.y); }

#endif //RTS_VEC2_H