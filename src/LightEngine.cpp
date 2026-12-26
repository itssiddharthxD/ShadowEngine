#include "LightEngine.h"
#include <algorithm>
#include <cmath>
#include <limits>

void LightEngine::SetBounds(float width, float height) {
    worldW = width;
    worldH = height;
    RebuildBounds();
}

void LightEngine::RebuildBounds() {
    // Keep bounds as the first 4 segments if clearing isn't desired
    std::vector<Segment> boundSegs = {
        { {0.0f, 0.0f}, {worldW, 0.0f} },
        { {worldW, 0.0f}, {worldW, worldH} },
        { {worldW, worldH}, {0.0f, worldH} },
        { {0.0f, worldH}, {0.0f, 0.0f} }
    };
    segments = boundSegs;
    endpoints = {
        {0.0f, 0.0f}, {worldW, 0.0f}, {worldW, worldH}, {0.0f, worldH}
    };
}

void LightEngine::ClearBoxes() {
    RebuildBounds();
}

void LightEngine::AddBox(float x, float y, float w, float h) {
    Vec2 p1{x, y};
    Vec2 p2{x + w, y};
    Vec2 p3{x + w, y + h};
    Vec2 p4{x, y + h};

    segments.push_back({p1, p2});
    segments.push_back({p2, p3});
    segments.push_back({p3, p4});
    segments.push_back({p4, p1});

    endpoints.push_back(p1);
    endpoints.push_back(p2);
    endpoints.push_back(p3);
    endpoints.push_back(p4);
}

std::vector<HitPoint> LightEngine::ComputeVisibility(const Vec2& lightPos) const {
    constexpr float EPSILON = 0.0001f;
    std::vector<float> angles;
    angles.reserve(endpoints.size() * 3);

    for (const auto& pt : endpoints) {
        float a = std::atan2(pt.y - lightPos.y, pt.x - lightPos.x);
        angles.push_back(a - EPSILON);
        angles.push_back(a);
        angles.push_back(a + EPSILON);
    }

    std::vector<HitPoint> hits;
    hits.reserve(angles.size());

    for (float angle : angles) {
        Ray2D ray{ lightPos, { std::cos(angle), std::sin(angle) } };
        HitPoint closest{ lightPos, angle, std::numeric_limits<float>::max() };
        bool found = false;

        for (const auto& seg : segments) {
            if (auto hit = IntersectRaySegment(ray, seg, angle)) {
                if (hit->dist < closest.dist) {
                    closest = *hit;
                    found = true;
                }
            }
        }

        if (found) {
            hits.push_back(closest);
        }
    }

    // Sort clockwise around the light source for clean triangle fan rendering
    std::sort(hits.begin(), hits.end(), [](const HitPoint& a, const HitPoint& b) {
        return a.angle < b.angle;
    });

    return hits;
}