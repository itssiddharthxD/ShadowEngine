#include "Geometry.h"

std::optional<HitPoint> IntersectRaySegment(const Ray2D& ray, const Segment& seg, float angle) {
    Vec2 s = seg.b - seg.a;
    float denom = Cross(ray.dir, s);
    if (std::fabs(denom) < 1e-6f) return std::nullopt;

    Vec2 diff = seg.a - ray.origin;
    float t = Cross(diff, s) / denom;
    float u = Cross(diff, ray.dir) / denom;

    if (t >= 0.0f && u >= 0.0f && u <= 1.0f) {
        return HitPoint{ ray.origin + ray.dir * t, angle, t };
    }
    return std::nullopt;
}

bool PointInPoly(Vec2 p, const Vec2* verts, int count) {
    bool inside = false;
    for (int i = 0, j = count - 1; i < count; j = i++) {
        Vec2 a = verts[i], b = verts[j];
        if (((a.y > p.y) != (b.y > p.y)) &&
            (p.x < (b.x - a.x) * (p.y - a.y) / (b.y - a.y + 1e-9f) + a.x)) {
            inside = !inside;
        }
    }
    return inside;
}
