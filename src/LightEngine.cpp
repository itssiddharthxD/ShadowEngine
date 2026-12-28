#include "LightEngine.h"
#include <algorithm>
#include <cmath>

static bool Overlaps(const Segment& s, Vec2 c, float r) {
    return !(s.maxX < c.x - r || s.minX > c.x + r ||
             s.maxY < c.y - r || s.minY > c.y + r);
}

void LightEngine::SetBounds(float width, float height) {
    worldW = width;
    worldH = height;
    Rebuild();
}

int LightEngine::AddBox(float x, float y, float w, float h) {
    if (w < 4.0f || h < 4.0f) return -1;
    return AddPoly({ {x, y}, {x + w, y}, {x + w, y + h}, {x, y + h} });
}

int LightEngine::AddPoly(const std::vector<Vec2>& verts) {
    if (verts.size() < 3) return -1;

    Vec2 c{};
    for (auto v : verts) c += v;
    c = c / (float)verts.size();

    Shape sh;
    sh.id = nextId++;
    sh.center = c;
    sh.verts = verts;
    shapes.push_back(std::move(sh));
    Rebuild();
    return nextId - 1;
}

int LightEngine::AddCircle(float cx, float cy, float r, int sides) {
    if (r < 4.0f) return -1;
    std::vector<Vec2> pts;
    pts.reserve(sides);
    for (int i = 0; i < sides; ++i) {
        float a = TWO_PI_F * (float)i / (float)sides;
        pts.push_back({ cx + std::cos(a) * r, cy + std::sin(a) * r });
    }
    return AddPoly(pts);
}

int LightEngine::PickShape(Vec2 p) const {
    for (int i = (int)shapes.size() - 1; i >= 0; --i) {
        const auto& v = shapes[i].verts;
        if (PointInPoly(p, v.data(), (int)v.size())) {
            return shapes[i].id;
        }
    }
    return -1;
}

void LightEngine::MoveShape(int id, Vec2 delta) {
    for (auto& sh : shapes) {
        if (sh.id != id) continue;
        sh.center += delta;
        for (auto& v : sh.verts) v += delta;
        Rebuild();
        return;
    }
}

bool LightEngine::RemoveAt(Vec2 p) {
    for (int i = (int)shapes.size() - 1; i >= 0; --i) {
        const auto& v = shapes[i].verts;
        if (PointInPoly(p, v.data(), (int)v.size())) {
            shapes.erase(shapes.begin() + i);
            Rebuild();
            return true;
        }
    }
    return false;
}

void LightEngine::Clear() {
    shapes.clear();
    Rebuild();
}

void LightEngine::LoadDefaultScene() {
    shapes.clear();
    AddBox(200, 170, 130, 95);
    AddBox(580, 110, 76, 200);
    AddBox(870, 270, 175, 80);
    AddBox(350, 445, 145, 125);
    AddBox(915, 495, 100, 100);
    AddCircle(265, 555, 34);
    Rebuild();
}

void LightEngine::PushSeg(Vec2 a, Vec2 b, int ownerId) {
    Segment s;
    s.a = a;
    s.b = b;
    s.ownerId = ownerId;
    s.UpdateBounds();
    segments.push_back(s);
}

void LightEngine::Rebuild() {
    segments.clear();
    PushSeg({ 0, 0 }, { worldW, 0 }, -1);
    PushSeg({ worldW, 0 }, { worldW, worldH }, -1);
    PushSeg({ worldW, worldH }, { 0, worldH }, -1);
    PushSeg({ 0, worldH }, { 0, 0 }, -1);

    for (const auto& sh : shapes) {
        size_t n = sh.verts.size();
        for (size_t i = 0; i < n; ++i) {
            PushSeg(sh.verts[i], sh.verts[(i + 1) % n], sh.id);
        }
    }
}

void LightEngine::ComputeVisibility(const Light& light, std::vector<HitPoint>& out) const {
    ComputeVisibility(light.pos, light.radius, light.dir, light.halfCone, out);
}

void LightEngine::ComputeVisibility(Vec2 pos, float radius, float dir, float halfCone, std::vector<HitPoint>& out) const {
    constexpr float EPS = 0.0004f;
    bool spot = halfCone < PI_F - 1e-4f;

    out.clear();
    nearSegs.clear();
    angles.clear();

    for (int i = 0; i < (int)segments.size(); ++i) {
        if (Overlaps(segments[i], pos, radius)) {
            nearSegs.push_back(i);
        }
    }
    if (nearSegs.empty()) return;

    auto addAngle = [&](float a) {
        a = WrapAngle(a);
        if (!spot || std::fabs(WrapAngle(a - dir)) <= halfCone + 1e-4f) {
            angles.push_back(a);
        }
    };

    for (int idx : nearSegs) {
        const auto& s = segments[idx];
        Vec2 ends[2] = { s.a, s.b };
        for (Vec2 pt : ends) {
            Vec2 d = pt - pos;
            if (LenSq(d) < 1e-4f) continue;
            float a = std::atan2(d.y, d.x);
            addAngle(a - EPS);
            addAngle(a);
            addAngle(a + EPS);
        }
    }

    if (spot) {
        for (int i = 0; i <= 18; ++i) {
            float t = (float)i / 18.0f;
            angles.push_back(WrapAngle(dir - halfCone + t * 2.0f * halfCone));
        }
        std::sort(angles.begin(), angles.end(), [&](float a, float b) {
            return WrapAngle(a - dir) < WrapAngle(b - dir);
        });
    } else {
        for (int i = 0; i < 20; ++i) {
            angles.push_back(WrapAngle(-PI_F + TWO_PI_F * (float)i / 20.0f));
        }
        std::sort(angles.begin(), angles.end());
    }

    deduped.clear();
    for (float a : angles) {
        if (deduped.empty() || std::fabs(WrapAngle(a - deduped.back())) > 1e-5f) {
            deduped.push_back(a);
        }
    }
    if (deduped.size() > 1 && std::fabs(WrapAngle(deduped.front() - deduped.back())) <= 1e-5f) {
        deduped.pop_back();
    }

    out.reserve(deduped.size());
    for (float a : deduped) {
        Ray2D ray{ pos, { std::cos(a), std::sin(a) } };
        HitPoint best{ pos + ray.dir * radius, a, radius };

        for (int idx : nearSegs) {
            if (auto hit = IntersectRaySegment(ray, segments[idx], a)) {
                if (hit->dist < best.dist) best = *hit;
            }
        }
        out.push_back(best);
    }
}
