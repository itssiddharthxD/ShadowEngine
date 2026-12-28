#pragma once
#include <cmath>
#include <cstdint>
#include <optional>

constexpr float PI_F = 3.14159265358979323846f;
constexpr float TWO_PI_F = 6.28318530717958647692f;

struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;

    Vec2 operator+(const Vec2& o) const { return { x + o.x, y + o.y }; }
    Vec2 operator-(const Vec2& o) const { return { x - o.x, y - o.y }; }
    Vec2 operator*(float s) const { return { x * s, y * s }; }
    Vec2 operator/(float s) const { return { x / s, y / s }; }
    Vec2& operator+=(const Vec2& o) { x += o.x; y += o.y; return *this; }
};

inline float Dot(Vec2 a, Vec2 b) { return a.x * b.x + a.y * b.y; }
inline float Cross(Vec2 a, Vec2 b) { return a.x * b.y - a.y * b.x; }
inline float LenSq(Vec2 v) { return v.x * v.x + v.y * v.y; }
inline float Len(Vec2 v) { return std::sqrt(LenSq(v)); }

inline float WrapAngle(float a) {
    while (a <= -PI_F) a += TWO_PI_F;
    while (a > PI_F) a -= TWO_PI_F;
    return a;
}

inline float Clamp(float v, float lo, float hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

struct RGB {
    uint8_t r = 200, g = 200, b = 200;
};

struct Segment {
    Vec2 a, b;
    float minX = 0, minY = 0, maxX = 0, maxY = 0;
    int ownerId = -1; // -1 for screen bounds

    void UpdateBounds() {
        minX = a.x < b.x ? a.x : b.x;
        maxX = a.x > b.x ? a.x : b.x;
        minY = a.y < b.y ? a.y : b.y;
        maxY = a.y > b.y ? a.y : b.y;
    }
};

struct Ray2D {
    Vec2 origin;
    Vec2 dir;
};

struct HitPoint {
    Vec2 point;
    float angle = 0.0f;
    float dist = 0.0f;
};

std::optional<HitPoint> IntersectRaySegment(const Ray2D& ray, const Segment& seg, float angle);
bool PointInPoly(Vec2 p, const Vec2* verts, int count);
