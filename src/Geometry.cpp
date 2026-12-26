#include "Geometry.h"

std::optional<HitPoint> IntersectRaySegment(const Ray2D& ray, const Segment& seg, float angle) {
    Vec2 s = seg.b - seg.a;
    float denom = Cross(ray.dir, s);

    // Parallel check
    if (std::fabs(denom) < 1e-6f) {
        return std::nullopt;
    }

    Vec2 diff = seg.a - ray.origin;
    float t = Cross(diff, s) / denom;
    float u = Cross(diff, ray.dir) / denom;

    if (t >= 0.0f && u >= 0.0f && u <= 1.0f) {
        return HitPoint{
            ray.origin + ray.dir * t,
            angle,
            t
        };
    }

    return std::nullopt;
}