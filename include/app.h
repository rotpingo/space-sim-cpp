#pragma once

#include <raylib.h>
#include "sim.h"

#define WINDOW_WIDTH 1200
#define WINDOW_HEIGHT 720
#define TARGET_FPS 60

class App {
private:
    Camera2D m_camera;
public:
    Sim *m_sim;
    bool should_close();
    void run();

    App();
    ~App();
};
