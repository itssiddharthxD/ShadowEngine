#include "Renderer.h"
#include <raylib.h>

void Renderer::DrawLightPolygon(const Vec2& lightPos, const std::vector<HitPoint>& hits) const {
    if (hits.size() < 2) return;

    Vector2 origin{ lightPos.x, lightPos.y };
    Color lightColor{ 255, 235, 180, 110 }; // Warm golden glow

    BeginBlendMode(BLEND_ADDITIVE);
    for (size_t i = 0; i < hits.size(); ++i) {
        const auto& curr = hits[i];
        const auto& next = hits[(i + 1) % hits.size()];

        Vector2 v1{ curr.point.x, curr.point.y };
        Vector2 v2{ next.point.x, next.point.y };

        // Draw both winding orders or ensure CCW for safety
        DrawTriangle(origin, v2, v1, lightColor);
    }
    EndBlendMode();

    // Draw bright core at cursor
    DrawCircleV(origin, 7.0f, Color{ 255, 250, 220, 255 });
}

void Renderer::DrawWalls(const std::vector<Segment>& segments) const {
    for (const auto& s : segments) {
        DrawLineEx({s.a.x, s.a.y}, {s.b.x, s.b.y}, 3.0f, Color{ 190, 200, 220, 255 });
    }
}

void Renderer::DrawDebugRays(const Vec2& lightPos, const std::vector<HitPoint>& hits) const {
    Vector2 origin{ lightPos.x, lightPos.y };
    for (const auto& h : hits) {
        Vector2 end{ h.point.x, h.point.y };
        DrawLineV(origin, end, Color{ 0, 255, 180, 90 });
        DrawCircleV(end, 3.0f, Color{ 255, 80, 80, 220 });
    }
}