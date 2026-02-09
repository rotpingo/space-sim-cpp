#include "app.h"
#include "camera.h"
// #include "physics.h"
#include "render.h"
#include "time.h"
#include "uiHelper.h"
#include <raylib.h>

App::App() {

    m_sim = new Sim();

    m_camera = (Camera2D){0};
    m_camera.zoom = 1.0f;

    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Space Simulation");
    SetTargetFPS(TARGET_FPS);
}

App::~App() {
    delete m_sim;
    m_sim = {nullptr};
    CloseWindow();
}

bool App::should_close() { return WindowShouldClose(); }

void App::run() {

    float dt = GetFrameTime();
    m_sim->m_simTime += dt* m_sim->m_timeScale;
    BeginDrawing();
    ClearBackground(BLACK);
    BeginMode2D(m_camera);

    drawSim(m_sim);
    // applyPhysics(m_sim, 0.0001);

    EndMode2D();
    EndDrawing();

    uiTimeHelper(m_sim->m_simTime, m_sim->m_timeScale);
    speedTime(m_sim);
    cameraControls(&m_camera);
}
