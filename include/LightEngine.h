#pragma once
#include "Geometry.h"
#include <vector>

class LightEngine {
public:
    void SetBounds(float width, float height);
    void AddBox(float x, float y, float w, float h);
    void ClearBoxes();

    std::vector<HitPoint> ComputeVisibility(const Vec2& lightPos) const;
    const std::vector<Segment>& GetSegments() const { return segments; }

private:
    std::vector<Segment> segments;
    std::vector<Vec2> endpoints;
    float worldW = 1280.0f;
    float worldH = 720.0f;

    void RebuildBounds();
};