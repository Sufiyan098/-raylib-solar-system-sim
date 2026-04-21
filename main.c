#include "raylib.h"
#include <math.h>

#define PI 3.141592653589793
#define SCREEN_WIDTH 1200
#define SCREEN_HEIGHT 800
#define SCALE 10.0 // pixels per AU
#define TIME_SCALE 100.0 // days per second
#define DT (TIME_SCALE / 60.0) // days per frame
#define MAX_TRAIL_POINTS 100

typedef struct {
    char name[10];
    double distance_au;
    double period_days;
    double angle;
    double speed;
    float radius;
    Color color;
    Texture2D texture;
    Vector3 trail[MAX_TRAIL_POINTS];
    int trailIndex;
} Planet;

typedef struct {
    char name[10];
    double distance_au;
    double period_days;
    double angle;
    double speed;
    float radius;
    Color color;
    int parentIndex;
} Moon;

Planet planets[8] = {
    {"Mercury", 0.39, 88, 0, 0, 0.8f, GRAY, {0}, {{0}}, 0},
    {"Venus", 0.72, 225, 0, 0, 1.0f, ORANGE, {0}, {{0}}, 0},
    {"Earth", 1.00, 365, 0, 0, 1.0f, BLUE, {0}, {{0}}, 0},
    {"Mars", 1.52, 687, 0, 0, 0.8f, RED, {0}, {{0}}, 0},
    {"Jupiter", 5.20, 4333, 0, 0, 2.0f, GOLD, {0}, {{0}}, 0},
    {"Saturn", 9.58, 10759, 0, 0, 1.8f, BEIGE, {0}, {{0}}, 0},
    {"Uranus", 19.2, 30687, 0, 0, 1.2f, SKYBLUE, {0}, {{0}}, 0},
    {"Neptune", 30.05, 60190, 0, 0, 1.2f, DARKBLUE, {0}, {{0}}, 0}
};

Moon moons[5] = {
    {"Moon", 0.00257, 27.3, 0, 0, 0.27f, GRAY, 2}, // Earth
    {"Io", 0.0028, 1.77, 0, 0, 0.29f, YELLOW, 4}, // Jupiter
    {"Europa", 0.0045, 3.55, 0, 0, 0.25f, WHITE, 4},
    {"Ganymede", 0.0072, 7.15, 0, 0, 0.41f, GRAY, 4},
    {"Callisto", 0.0126, 16.7, 0, 0, 0.38f, DARKGRAY, 4}
};

Vector3 asteroids[100];

int main(void) {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Solar System Simulation - 3D");
    SetTargetFPS(60);

    // Enable lighting
    // rlEnableDepthTest();
    // rlEnableBackfaceCulling();
    // rlEnableSmoothLines();

    // Load planet textures (assuming images exist in same directory)
    planets[0].texture = LoadTexture("mercury.png"); // or use procedural
    planets[1].texture = LoadTexture("venus.png");
    planets[2].texture = LoadTexture("earth.png");
    planets[3].texture = LoadTexture("mars.png");
    planets[4].texture = LoadTexture("jupiter.png");
    planets[5].texture = LoadTexture("saturn.png");
    planets[6].texture = LoadTexture("uranus.png");
    planets[7].texture = LoadTexture("neptune.png");

    // If textures fail to load, use colors
    for (int i = 0; i < 8; i++) {
        if (planets[i].texture.id == 0) {
            planets[i].texture = LoadTextureFromImage(GenImageColor(64, 64, planets[i].color));
        }
    }

    // Initialize asteroids
    for (int i = 0; i < 100; i++) {
        float dist = 3.0f + (float)GetRandomValue(0, 100) / 100.0f * 2.0f; // between Mars and Jupiter
        float angle = (float)GetRandomValue(0, 360) * DEG2RAD;
        asteroids[i] = (Vector3){dist * SCALE * cosf(angle), (float)GetRandomValue(-5, 5) / 10.0f, dist * SCALE * sinf(angle)};
    }
    Camera3D camera = { 0 };
    camera.position = (Vector3){ 0.0f, 50.0f, 50.0f }; // Camera position
    camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };     // Camera looking at origin (Sun)
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };          // Camera up vector
    camera.fovy = 45.0f;                                // Camera field-of-view Y
    camera.projection = CAMERA_PERSPECTIVE;             // Camera mode type

    int cameraMode = 0; // 0: orbiting, 1: top-down, 2: follow planet
    int selectedPlanet = -1;

    // Initialize speeds
    for (int i = 0; i < 8; i++) {
        planets[i].speed = 2 * PI / planets[i].period_days;
    }
    for (int i = 0; i < 5; i++) {
        moons[i].speed = 2 * PI / moons[i].period_days;
    }

    float timeScale = TIME_SCALE;
    bool paused = false;
    float cameraAngleX = 0.0f;
    float cameraAngleY = 0.0f;
    float cameraDistance = 50.0f;

    while (!WindowShouldClose()) {
        // Handle input
        if (IsKeyPressed(KEY_SPACE)) paused = !paused;
        if (IsKeyPressed(KEY_EQUAL) || IsKeyPressed(KEY_KP_ADD)) timeScale *= 2.0f;
        if (IsKeyPressed(KEY_MINUS) || IsKeyPressed(KEY_KP_SUBTRACT)) timeScale /= 2.0f;
        if (IsKeyPressed(KEY_R)) {
            timeScale = TIME_SCALE;
            paused = false;
            cameraAngleX = 0.0f;
            cameraAngleY = 0.0f;
            cameraDistance = 50.0f;
            camera.position = (Vector3){ 0.0f, 50.0f, 50.0f };
            camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };
            cameraMode = 0;
            selectedPlanet = -1;
        }
        if (IsKeyPressed(KEY_ONE)) cameraMode = 0; // Orbiting
        if (IsKeyPressed(KEY_TWO)) cameraMode = 1; // Top-down
        if (IsKeyPressed(KEY_THREE)) cameraMode = 2; // Follow selected planet

        // Planet selection on click (simplified, click on planet name in UI)
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Vector2 mousePos = GetMousePosition();
            if (mousePos.x > SCREEN_WIDTH - 250 && mousePos.x < SCREEN_WIDTH - 10) {
                int planetIndex = (int)((mousePos.y - 45) / 18);
                if (planetIndex >= 0 && planetIndex < 8) {
                    selectedPlanet = planetIndex;
                } else {
                    selectedPlanet = -1;
                }
            } else {
                selectedPlanet = -1;
            }
        }

        // Camera controls
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            Vector2 mouseDelta = GetMouseDelta();
            cameraAngleX += mouseDelta.x * 0.01f;
            cameraAngleY += mouseDelta.y * 0.01f;
            if (cameraAngleY < -PI/2 + 0.1f) cameraAngleY = -PI/2 + 0.1f;
            if (cameraAngleY > PI/2 - 0.1f) cameraAngleY = PI/2 - 0.1f;
        }
        cameraDistance -= GetMouseWheelMove() * 5.0f;
        if (cameraDistance < 10.0f) cameraDistance = 10.0f;
        if (cameraDistance > 200.0f) cameraDistance = 200.0f;

        // Update camera position
        if (cameraMode == 0) { // Orbiting
            camera.position.x = camera.target.x + cameraDistance * cosf(cameraAngleY) * cosf(cameraAngleX);
            camera.position.y = camera.target.y + cameraDistance * sinf(cameraAngleY);
            camera.position.z = camera.target.z + cameraDistance * cosf(cameraAngleY) * sinf(cameraAngleX);
        } else if (cameraMode == 1) { // Top-down
            camera.position = (Vector3){0.0f, cameraDistance, 0.0f};
            camera.target = (Vector3){0.0f, 0.0f, 0.0f};
            camera.up = (Vector3){0.0f, 0.0f, -1.0f};
        } else if (cameraMode == 2 && selectedPlanet >= 0) { // Follow planet
            Vector3 planetPos = {
                planets[selectedPlanet].distance_au * SCALE * cosf(planets[selectedPlanet].angle),
                0.0f,
                planets[selectedPlanet].distance_au * SCALE * sinf(planets[selectedPlanet].angle)
            };
            camera.target = planetPos;
            camera.position.x = planetPos.x + cameraDistance * cosf(cameraAngleY) * cosf(cameraAngleX);
            camera.position.y = planetPos.y + cameraDistance * sinf(cameraAngleY);
            camera.position.z = planetPos.z + cameraDistance * cosf(cameraAngleY) * sinf(cameraAngleX);
        }

        // Update planets
        if (!paused) {
            for (int i = 0; i < 8; i++) {
                planets[i].angle += planets[i].speed * (timeScale / 60.0f);
                // Update trail
                Vector3 pos = {
                    planets[i].distance_au * SCALE * cosf(planets[i].angle),
                    0.0f,
                    planets[i].distance_au * SCALE * sinf(planets[i].angle)
                };
                planets[i].trail[planets[i].trailIndex] = pos;
                planets[i].trailIndex = (planets[i].trailIndex + 1) % MAX_TRAIL_POINTS;
            }
            // Update moons
            for (int i = 0; i < 5; i++) {
                moons[i].angle += moons[i].speed * (timeScale / 60.0f);
            }
        }

        // Draw
        BeginDrawing();
        ClearBackground(BLACK);

        BeginMode3D(camera);

        // Enable lighting
        // rlEnableShader(rlGetShaderDefault());
        // rlSetShaderValue(rlGetShaderDefault(), rlGetShaderLocation(rlGetShaderDefault(), "lightPosition"), (float[3]){0.0f, 0.0f, 0.0f}, RL_SHADER_UNIFORM_VEC3);
        // rlSetShaderValue(rlGetShaderDefault(), rlGetShaderLocation(rlGetShaderDefault(), "lightColor"), (float[4]){1.0f, 1.0f, 0.8f, 1.0f}, RL_SHADER_UNIFORM_VEC4);

        // Draw stars (twinkling)
        for (int i = 0; i < 500; i++) {
            Vector3 starPos = {
                GetRandomValue(-1000, 1000),
                GetRandomValue(-1000, 1000),
                GetRandomValue(-1000, 1000)
            };
            float twinkle = 0.5f + 0.5f * sinf(GetTime() * 2.0f + i);
            DrawPoint3D(starPos, Fade(WHITE, twinkle));
        }

        // Draw orbit lines
        for (int i = 0; i < 8; i++) {
            int segments = 100;
            for (int j = 0; j < segments; j++) {
                float angle1 = (2 * PI * j) / segments;
                float angle2 = (2 * PI * (j + 1)) / segments;
                Vector3 p1 = {
                    planets[i].distance_au * SCALE * cosf(angle1),
                    0.0f,
                    planets[i].distance_au * SCALE * sinf(angle1)
                };
                Vector3 p2 = {
                    planets[i].distance_au * SCALE * cosf(angle2),
                    0.0f,
                    planets[i].distance_au * SCALE * sinf(angle2)
                };
                DrawLine3D(p1, p2, GRAY);
            }
        }

        // Draw sun
        DrawSphere((Vector3){0.0f, 0.0f, 0.0f}, 1.0f, YELLOW);
        // Glow effect
        for (int i = 1; i <= 3; i++) {
            DrawSphereWires((Vector3){0.0f, 0.0f, 0.0f}, 1.0f + i * 0.2f, 8, 16, Fade(YELLOW, 0.3f / i));
        }

        // Draw planets
        for (int i = 0; i < 8; i++) {
            Vector3 pos = {
                planets[i].distance_au * SCALE * cosf(planets[i].angle),
                0.0f,
                planets[i].distance_au * SCALE * sinf(planets[i].angle)
            };
            // Draw trail
            for (int j = 0; j < MAX_TRAIL_POINTS - 1; j++) {
                int idx1 = (planets[i].trailIndex - j - 1 + MAX_TRAIL_POINTS) % MAX_TRAIL_POINTS;
                int idx2 = (planets[i].trailIndex - j + MAX_TRAIL_POINTS) % MAX_TRAIL_POINTS;
                Vector3 p1 = planets[i].trail[idx1];
                Vector3 p2 = planets[i].trail[idx2];
                if (p1.x != 0 || p1.y != 0 || p1.z != 0) { // Simple check if initialized
                    DrawLine3D(p1, p2, Fade(planets[i].color, 0.5f * (1.0f - (float)j / MAX_TRAIL_POINTS)));
                }
            }
            // Draw planet with texture
            DrawSphere(pos, planets[i].radius, planets[i].color);
            // If texture loaded, apply it (simplified, Raylib DrawSphere doesn't directly support textures, so use model)
            // For now, keep color
            
            // Draw planet labels
            Vector2 screenPos = GetWorldToScreen(pos, camera);
            if (screenPos.x > 0 && screenPos.x < SCREEN_WIDTH && screenPos.y > 0 && screenPos.y < SCREEN_HEIGHT) {
                DrawText(planets[i].name, screenPos.x - MeasureText(planets[i].name, 10)/2, screenPos.y - 20, 10, WHITE);
            }
        }

        // Draw moons
        for (int i = 0; i < 5; i++) {
            int parent = moons[i].parentIndex;
            Vector3 parentPos = {
                planets[parent].distance_au * SCALE * cosf(planets[parent].angle),
                0.0f,
                planets[parent].distance_au * SCALE * sinf(planets[parent].angle)
            };
            Vector3 moonPos = {
                parentPos.x + moons[i].distance_au * SCALE * 100 * cosf(moons[i].angle), // Scaled for visibility
                parentPos.y,
                parentPos.z + moons[i].distance_au * SCALE * 100 * sinf(moons[i].angle)
            };
            DrawSphere(moonPos, moons[i].radius, moons[i].color);
        }

        // Draw asteroids
        for (int i = 0; i < 100; i++) {
            DrawSphere(asteroids[i], 0.1f, GRAY);
        }

        EndMode3D();

        // Draw UI
        DrawText("Solar System Simulation - 3D", 10, 10, 20, WHITE);
        DrawText(TextFormat("Time Scale: %.1f days/sec | Paused: %s | Camera: %s", timeScale, paused ? "Yes" : "No", 
                  cameraMode == 0 ? "Orbiting" : cameraMode == 1 ? "Top-Down" : "Follow"), 10, 40, 15, GRAY);
        DrawText("Controls:", 10, 70, 15, LIGHTGRAY);
        DrawText("Left Click: Select planet | Mouse Drag: Rotate view", 10, 90, 12, LIGHTGRAY);
        DrawText("Mouse Wheel: Zoom | Space: Pause/Resume", 10, 105, 12, LIGHTGRAY);
        DrawText("+/-: Speed up/down time | 1/2/3: Camera modes", 10, 120, 12, LIGHTGRAY);
        DrawText("R: Reset | ESC: Exit", 10, 135, 12, LIGHTGRAY);

        // Draw planet info panel
        DrawRectangle(SCREEN_WIDTH - 250, 10, 240, 200, Fade(BLACK, 0.7f));
        DrawRectangleLines(SCREEN_WIDTH - 250, 10, 240, 200, WHITE);
        DrawText("Planets:", SCREEN_WIDTH - 240, 20, 15, WHITE);
        for (int i = 0; i < 8; i++) {
            DrawText(TextFormat("%s: %.2f AU", planets[i].name, planets[i].distance_au), SCREEN_WIDTH - 240, 45 + i*18, 12, planets[i].color);
        }

        // Draw selected planet details
        if (selectedPlanet >= 0) {
            DrawRectangle(10, SCREEN_HEIGHT - 150, 300, 140, Fade(BLACK, 0.8f));
            DrawRectangleLines(10, SCREEN_HEIGHT - 150, 300, 140, planets[selectedPlanet].color);
            DrawText(TextFormat("Selected: %s", planets[selectedPlanet].name), 20, SCREEN_HEIGHT - 140, 18, planets[selectedPlanet].color);
            DrawText(TextFormat("Distance: %.2f AU", planets[selectedPlanet].distance_au), 20, SCREEN_HEIGHT - 120, 14, WHITE);
            DrawText(TextFormat("Orbital Period: %.0f days", planets[selectedPlanet].period_days), 20, SCREEN_HEIGHT - 105, 14, WHITE);
            DrawText(TextFormat("Current Angle: %.1f°", planets[selectedPlanet].angle * 180 / PI), 20, SCREEN_HEIGHT - 90, 14, WHITE);
            DrawText("Click elsewhere to deselect", 20, SCREEN_HEIGHT - 75, 12, GRAY);
        }

        EndDrawing();
    }

    // Unload textures
    for (int i = 0; i < 8; i++) {
        UnloadTexture(planets[i].texture);
    }

    CloseWindow();
    return 0;
}