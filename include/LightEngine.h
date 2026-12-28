#pragma once
#include "Geometry.h"
#include <vector>

struct Shape {
    int id = 0;
    Vec2 center{};
    std::vector<Vec2> verts;
};

struct Light {
    Vec2 pos{};
    RGB color{ 255, 212, 148 };
    float radius = 520.0f;
    float intensity = 1.15f;
    float dir = 0.0f;
    float halfCone = PI_F;
};

class LightEngine {
public:
    void SetBounds(float width, float height);

    int AddBox(float x, float y, float w, float h);
    int AddPoly(const std::vector<Vec2>& verts);
    int AddCircle(float cx, float cy, float r, int sides = 20);

    int PickShape(Vec2 p) const;
    void MoveShape(int id, Vec2 delta);
    bool RemoveAt(Vec2 p);
    void Clear();
    void LoadDefaultScene();

    void ComputeVisibility(const Light& light, std::vector<HitPoint>& out) const;
    void ComputeVisibility(Vec2 pos, float radius, float dir, float halfCone, std::vector<HitPoint>& out) const;

    const std::vector<Segment>& GetSegments() const { return segments; }
    const std::vector<Shape>& GetShapes() const { return shapes; }
    float Width() const { return worldW; }
    float Height() const { return worldH; }

private:
    float worldW = 1280.0f;
    float worldH = 720.0f;
    int nextId = 1;

    std::vector<Shape> shapes;
    std::vector<Segment> segments;

    mutable std::vector<int> nearSegs;
    mutable std::vector<float> angles;
    mutable std::vector<float> deduped;

    void Rebuild();
    void PushSeg(Vec2 a, Vec2 b, int ownerId);
};
