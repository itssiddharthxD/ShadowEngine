#include "Renderer.h"
#include <rlgl.h>
#include <algorithm>
#include <cmath>

static const char* vertSrc =
    "#version 330\n"
    "in vec3 vertexPosition;\n"
    "uniform mat4 mvp;\n"
    "out vec2 vPos;\n"
    "void main() {\n"
    "    vPos = vertexPosition.xy;\n"
    "    gl_Position = mvp * vec4(vertexPosition, 1.0);\n"
    "}\n";

static const char* fragSrc =
    "#version 330\n"
    "in vec2 vPos;\n"
    "uniform vec2 uPos;\n"
    "uniform float uRadius;\n"
    "uniform vec3 uColor;\n"
    "uniform float uIntensity;\n"
    "uniform vec2 uDir;\n"
    "uniform float uCone;\n"
    "uniform float uSpot;\n"
    "out vec4 finalColor;\n"
    "void main() {\n"
    "    vec2 d = vPos - uPos;\n"
    "    float dist = length(d);\n"
    "    if (dist >= uRadius) discard;\n"
    "    float t = clamp(1.0 - (dist / uRadius) * (dist / uRadius), 0.0, 1.0);\n"
    "    float falloff = t * t;\n"
    "    float spot = 1.0;\n"
    "    if (uSpot > 0.5 && dist > 0.001) {\n"
    "        spot = smoothstep(uCone, min(1.0, uCone + 0.14), dot(d / dist, uDir));\n"
    "    }\n"
    "    finalColor = vec4(uColor * falloff * spot * uIntensity, 1.0);\n"
    "}\n";

static Color ToCol(RGB c, unsigned char a = 255) {
    return Color{ c.r, c.g, c.b, a };
}

Renderer::~Renderer() {
    Shutdown();
}

void Renderer::Init(int w, int h) {
    Resize(w, h);
    shader = LoadShaderFromMemory(vertSrc, fragSrc);
    hasShader = shader.id != 0 && shader.id != rlGetShaderIdDefault();
    if (hasShader) {
        uPos = GetShaderLocation(shader, "uPos");
        uRadius = GetShaderLocation(shader, "uRadius");
        uColor = GetShaderLocation(shader, "uColor");
        uIntensity = GetShaderLocation(shader, "uIntensity");
        uDir = GetShaderLocation(shader, "uDir");
        uCone = GetShaderLocation(shader, "uCone");
        uSpot = GetShaderLocation(shader, "uSpot");
    }
}

void Renderer::Resize(int w, int h) {
    if (w < 1) w = 1;
    if (h < 1) h = 1;
    if (hasLightmap && lightmap.texture.width == w && lightmap.texture.height == h) return;
    if (hasLightmap) UnloadRenderTexture(lightmap);
    lightmap = LoadRenderTexture(w, h);
    SetTextureFilter(lightmap.texture, TEXTURE_FILTER_BILINEAR);
    hasLightmap = true;
}

void Renderer::Shutdown() {
    if (hasShader) { UnloadShader(shader); hasShader = false; }
    if (hasLightmap) { UnloadRenderTexture(lightmap); hasLightmap = false; }
}

void Renderer::DrawFan(Vec2 origin, const std::vector<HitPoint>& hits, bool closed, const Light& l, float weight) const {
    if (hits.size() < 2) return;

    if (hasShader) {
        rlDrawRenderBatchActive();
        float pos[2] = { origin.x, origin.y };
        float col[3] = { l.color.r / 255.0f, l.color.g / 255.0f, l.color.b / 255.0f };
        float dir[2] = { std::cos(l.dir), std::sin(l.dir) };
        float cone = std::cos(l.halfCone);
        float spot = l.halfCone < PI_F - 1e-4f ? 1.0f : 0.0f;
        float inten = l.intensity * weight;

        SetShaderValue(shader, uPos, pos, SHADER_UNIFORM_VEC2);
        SetShaderValue(shader, uRadius, &l.radius, SHADER_UNIFORM_FLOAT);
        SetShaderValue(shader, uColor, col, SHADER_UNIFORM_VEC3);
        SetShaderValue(shader, uIntensity, &inten, SHADER_UNIFORM_FLOAT);
        SetShaderValue(shader, uDir, dir, SHADER_UNIFORM_VEC2);
        SetShaderValue(shader, uCone, &cone, SHADER_UNIFORM_FLOAT);
        SetShaderValue(shader, uSpot, &spot, SHADER_UNIFORM_FLOAT);
    }

    unsigned char a = (unsigned char)Clamp(l.intensity * weight * 150.0f, 0.0f, 255.0f);
    size_t n = closed ? hits.size() : hits.size() - 1;

    rlBegin(RL_TRIANGLES);
    for (size_t i = 0; i < n; ++i) {
        const auto& h1 = hits[i];
        const auto& h2 = hits[(i + 1) % hits.size()];
        rlColor4ub(l.color.r, l.color.g, l.color.b, a);
        rlVertex2f(origin.x, origin.y);
        rlColor4ub(l.color.r, l.color.g, l.color.b, hasShader ? a : 0);
        rlVertex2f(h2.point.x, h2.point.y);
        rlColor4ub(l.color.r, l.color.g, l.color.b, hasShader ? a : 0);
        rlVertex2f(h1.point.x, h1.point.y);
    }
    rlEnd();
}

void Renderer::BuildLightmap(const LightEngine& engine, const Light& l,
                             std::vector<HitPoint>& scratch) {
    if (!hasLightmap) return;

    BeginTextureMode(lightmap);
    ClearBackground(Color{ 26, 26, 28, 255 });
    BeginBlendMode(BLEND_ADDITIVE);
    if (hasShader) BeginShaderMode(shader);

    bool closed = l.halfCone >= PI_F - 1e-4f;
    engine.ComputeVisibility(l, scratch);
    DrawFan(l.pos, scratch, closed, l, 1.0f);

    if (hasShader) {
        rlDrawRenderBatchActive();
        EndShaderMode();
    }
    EndBlendMode();
    EndTextureMode();
}

void Renderer::DrawLightmap() const {
    if (!hasLightmap) return;
    // flip y for opengl render texture
    float w = (float)lightmap.texture.width;
    float h = (float)lightmap.texture.height;
    BeginBlendMode(BLEND_MULTIPLIED);
    DrawTexturePro(lightmap.texture, { 0, 0, w, -h }, { 0, 0, w, h }, { 0, 0 }, 0.0f, WHITE);
    EndBlendMode();
}

void Renderer::DrawObstacles(const LightEngine& engine) const {
    for (const auto& sh : engine.GetShapes()) {
        if (sh.verts.size() < 3) continue;
        rlBegin(RL_TRIANGLES);
        for (size_t i = 0; i < sh.verts.size(); ++i) {
            const auto& v1 = sh.verts[i];
            const auto& v2 = sh.verts[(i + 1) % sh.verts.size()];
            rlColor4ub(18, 18, 20, 255);
            rlVertex2f(sh.center.x, sh.center.y);
            rlVertex2f(v2.x, v2.y);
            rlVertex2f(v1.x, v1.y);
        }
        rlEnd();
    }

    for (const auto& s : engine.GetSegments()) {
        if (s.ownerId == -1) continue;
        DrawLineEx({ s.a.x, s.a.y }, { s.b.x, s.b.y }, 2.5f, Color{ 165, 160, 152, 255 });
    }
}

void Renderer::DrawLight(const Light& l) const {
    BeginBlendMode(BLEND_ADDITIVE);
    DrawCircleV({ l.pos.x, l.pos.y }, 14.0f, ToCol(l.color, 50));
    DrawCircleV({ l.pos.x, l.pos.y }, 6.0f, ToCol(l.color, 185));
    DrawCircleV({ l.pos.x, l.pos.y }, 3.0f, Color{ 255, 250, 238, 255 });
    EndBlendMode();
}

void Renderer::DrawDragBox(Vec2 a, Vec2 b) const {
    float x = std::min(a.x, b.x), y = std::min(a.y, b.y);
    float w = std::fabs(b.x - a.x), h = std::fabs(b.y - a.y);
    if (w < 4 || h < 4) return;
    DrawRectangleLinesEx({ x, y, w, h }, 1.5f, Color{ 210, 200, 185, 200 });
}

void Renderer::DrawDragCircle(Vec2 center, Vec2 edge) const {
    float r = Len(edge - center);
    if (r < 4) return;
    DrawCircleLinesV({ center.x, center.y }, r, Color{ 210, 200, 185, 200 });
}

void Renderer::DrawDebugRays(Vec2 pos, const std::vector<HitPoint>& hits) const {
    for (const auto& h : hits) {
        DrawLineV({ pos.x, pos.y }, { h.point.x, h.point.y }, Color{ 80, 235, 175, 70 });
        DrawCircleV({ h.point.x, h.point.y }, 2.5f, Color{ 255, 85, 80, 220 });
    }
}
