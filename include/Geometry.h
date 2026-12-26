#pragma once
#include <cmath>
#include <optional>

struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;

    Vec2 operator+(const Vec2& o) const { return { x + o.x, y + o.y }; }
    Vec2 operator-(const Vec2& o) const { return { x - o.x, y - o.y }; }
    Vec2 operator*(float s) const { return { x * s, y * s }; }

};

inline float Cross(const Vec2& a, const Vec2& b){
    return a.x * b.y - a.y * b.x;
};

struct Segment {
    Vec2 a;
    Vec2 b;
};

struct Ray2D {
    Vec2 origin;
    Vec2 dir; // Unit vector
};

struct HitPoint {
    Vec2 point;
    float angle;
    float dist;
};

std::optional<HitPoint> IntersectRaySegment(const Ray2D& ray, const Segment& seg, float angle);

