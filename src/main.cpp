#include <raylib.h>
#include "LightEngine.h"
#include "Renderer.h"
#include <algorithm>
#include <cmath>
#include <vector>

int main() {
    int W = 1280;
    int H = 720;

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(W, H, "ShadowEngine");
    SetTargetFPS(144);

    LightEngine engine;
    engine.SetBounds((float)W, (float)H);
    engine.LoadDefaultScene();

    Renderer renderer;
    renderer.Init(W, H);

    Light light;
    bool debugRays = false;
    bool spot = false;

    bool dragging = false;
    bool dragCircle = false;
    int movingId = -1;
    Vec2 lastMouse{};
    Vec2 dragStart{};

    std::vector<HitPoint> scratch, debugHits;

    while (!WindowShouldClose()) {
        if (IsWindowResized()) {
            W = GetScreenWidth();
            H = GetScreenHeight();
            engine.SetBounds((float)W, (float)H);
            renderer.Resize(W, H);
        }

        float dt = GetFrameTime();
        Vector2 m = GetMousePosition();
        Vec2 mouse{ Clamp(m.x, 1.0f, (float)W - 1.0f), Clamp(m.y, 1.0f, (float)H - 1.0f) };
        light.pos = mouse;

        if (IsKeyPressed(KEY_SPACE)) debugRays = !debugRays;
        if (IsKeyPressed(KEY_S)) {
            spot = !spot;
            light.halfCone = spot ? 0.55f : PI_F;
        }
        if (IsKeyPressed(KEY_R)) {
            engine.Clear();
            movingId = -1;
        }

        float wheel = GetMouseWheelMove();
        if (std::fabs(wheel) > 0.01f) light.dir = WrapAngle(light.dir + wheel * 0.14f);
        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) light.dir = WrapAngle(light.dir - 2.2f * dt);
        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) light.dir = WrapAngle(light.dir + 2.2f * dt);

        if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON)) {
            engine.RemoveAt(mouse);
            movingId = -1;
        }

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            int hit = engine.PickShape(mouse);
            if (hit != -1) {
                movingId = hit;
                lastMouse = mouse;
            } else {
                dragging = true;
                dragCircle = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT);
                dragStart = mouse;
            }
        }
        if (movingId != -1) {
            if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
                Vec2 delta = mouse - lastMouse;
                if (LenSq(delta) > 0.0f) {
                    engine.MoveShape(movingId, delta);
                    lastMouse = mouse;
                }
            } else {
                movingId = -1;
            }
        }
        if (dragging && IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
            dragging = false;
            if (dragCircle) {
                float r = Len(mouse - dragStart);
                if (r >= 6.0f) engine.AddCircle(dragStart.x, dragStart.y, r);
            } else {
                float x = std::min(dragStart.x, mouse.x);
                float y = std::min(dragStart.y, mouse.y);
                float w = std::fabs(mouse.x - dragStart.x);
                float h = std::fabs(mouse.y - dragStart.y);
                if (w >= 8 && h >= 8) engine.AddBox(x, y, w, h);
            }
        }

        renderer.BuildLightmap(engine, light, scratch);
        if (debugRays) engine.ComputeVisibility(light, debugHits);

        BeginDrawing();
        ClearBackground(Color{ 46, 44, 42, 255 });

        renderer.DrawLightmap();
        renderer.DrawObstacles(engine);
        renderer.DrawLight(light);

        if (dragging) {
            if (dragCircle) renderer.DrawDragCircle(dragStart, mouse);
            else renderer.DrawDragBox(dragStart, mouse);
        }
        if (debugRays) renderer.DrawDebugRays(light.pos, debugHits);

        DrawFPS(16, 14);
        DrawText("drag: box   shift+drag: circle   right-click: delete   S: spot   space: rays   R: clear",
                 16, H - 26, 15, Color{ 195, 190, 180, 180 });
        EndDrawing();
    }

    renderer.Shutdown();
    CloseWindow();
    return 0;
}
