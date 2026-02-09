#include "app.h"
#include "physics.h"
#include "raylib.h"
#include "solarSystem.h"

int main() {

    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);

    // app creation
    const double PHYSICS_DT = 0.0001;
    App *app = new App();
    createSolarSystem(app->m_sim);
    while (!app->should_close()) {
        app->run();
        applyPhysics(app->m_sim, PHYSICS_DT);
    }
    delete app;
}
