#include <raylib.h>
#include "LightEngine.h"
#include "Renderer.h"

int main() {
    const int screenWidth = 1280;
    const int screenHeight = 720;

    InitWindow(screenWidth, screenHeight, "ShadowEngine2D - C++ Raycasting & Dynamic Shadows");
    SetTargetFPS(144);

    LightEngine engine;
    engine.SetBounds(static_cast<float>(screenWidth), static_cast<float>(screenHeight));

    // Initial scene layout
    engine.AddBox(220, 180, 140, 100);
    engine.AddBox(600, 120, 90, 220);
    engine.AddBox(860, 280, 180, 90);
    engine.AddBox(380, 440, 160, 140);
    engine.AddBox(900, 500, 100, 100);

    Renderer renderer;
    bool showDebug = false;

    while (!WindowShouldClose()) {
        Vector2 mouse = GetMousePosition();
        Vec2 lightPos{ mouse.x, mouse.y };

        if (IsKeyPressed(KEY_SPACE)) {
            showDebug = !showDebug;
        }
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            engine.AddBox(mouse.x - 40.0f, mouse.y - 40.0f, 80.0f, 80.0f);
        }
        if (IsKeyPressed(KEY_R)) {
            engine.ClearBoxes();
        }

        auto visibilityHits = engine.ComputeVisibility(lightPos);

        BeginDrawing();
        ClearBackground(Color{ 14, 16, 22, 255 });

        renderer.DrawLightPolygon(lightPos, visibilityHits);
        if (showDebug) {
            renderer.DrawDebugRays(lightPos, visibilityHits);
        }
        renderer.DrawWalls(engine.GetSegments());

        // Minimal HUD for video recording
        DrawFPS(20, 20);
        DrawText(TextFormat("Rays: %d | Segments: %d", (int)visibilityHits.size(), (int)engine.GetSegments().size()), 20, 45, 18, RAYWHITE);
        DrawText("[SPACE] Debug Rays   [LEFT CLICK] Drop Box   [R] Clear", 20, screenHeight - 35, 18, GRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}