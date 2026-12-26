#pragma once
#include "Geometry.h"
#include <vector>

class Renderer {
public:
    void DrawLightPolygon(const Vec2& lightPos, const std::vector<HitPoint>& hits) const;
    void DrawWalls(const std::vector<Segment>& segments) const;
    void DrawDebugRays(const Vec2& lightPos, const std::vector<HitPoint>& hits) const;
};