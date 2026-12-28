#pragma once
#include "LightEngine.h"
#include <raylib.h>
#include <vector>

class Renderer {
public:
    ~Renderer();
    void Init(int w, int h);
    void Resize(int w, int h);
    void Shutdown();

    void BuildLightmap(const LightEngine& engine, const Light& light,
                       std::vector<HitPoint>& scratch);
    void DrawLightmap() const;
    void DrawObstacles(const LightEngine& engine) const;
    void DrawLight(const Light& light) const;
    void DrawDragBox(Vec2 a, Vec2 b) const;
    void DrawDragCircle(Vec2 center, Vec2 edge) const;
    void DrawDebugRays(Vec2 pos, const std::vector<HitPoint>& hits) const;

private:
    RenderTexture2D lightmap{};
    Shader shader{};
    bool hasLightmap = false;
    bool hasShader = false;

    int uPos = -1, uRadius = -1, uColor = -1;
    int uIntensity = -1, uDir = -1, uCone = -1, uSpot = -1;

    void DrawFan(Vec2 origin, const std::vector<HitPoint>& hits, bool closed, const Light& l, float weight) const;
};
