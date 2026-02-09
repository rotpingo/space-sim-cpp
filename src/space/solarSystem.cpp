
#include "solarSystem.h"
#include "body.h"
#include "raylib.h"
#include "sim.h"

Body *createSun() {

    double massSolar = 1.0f;
    double sunAuRadius = 0.00465247f;

    return new Body((Vector2){0, 0}, (Vector2){0, 0}, (Vector2){0,0}, massSolar, sunAuRadius, YELLOW, "Sun");
}

Body *createMercury(Body *b){
    Vector2 perihelion = {0.397499f, 0};
    Vector2 aphelion = {0.466697f, 0};

    double massSolar = 1.66e-7;
    double auRadius = 1.63e-5;

    return new Body(b, perihelion, aphelion, massSolar, auRadius, GRAY, "Mercury");
}

Body *createVenus(Body *b){
    Vector2 perihelion = {0.718440f, 0};
    Vector2 aphelion = {0.728213f, 0};
    double massSolar = 2.446e-6;
    double auRadius = 4.045e-5;
    return new Body(b, perihelion, aphelion, massSolar, auRadius, GOLD, "Venus");
}

Body *createEarth(Body *b){
    Vector2 perihelion = {0.98f, 0};
    Vector2 aphelion = {1.01f, 0};

    double massSolar = 3.003e-6;
    double earthAuRadius = 4.2635e-5;

    return new Body(b, perihelion, aphelion, massSolar, earthAuRadius, BLUE, "Earth");
}

Body *createMoon(Body *b){

    Vector2 perihelion = {b->m_pos.x + 0.00257f, b->m_pos.y};
    Vector2 aphelion = {b->m_pos.x + 0.00265f, b->m_pos.y};

    double massSolar = 3.69e-8;
    double moonAuRadius = 1.162e-5;

    return new Body(b, perihelion, aphelion, massSolar, moonAuRadius, LIGHTGRAY, "Moon");
}

Body *createMars(Body *b){

    Vector2 perihelion = {1.38f, 0};
    Vector2 aphelion = {1.67f, 0};

    double massSolar = 3.23e-7f;
    double marsAuRadius = 3.3895e-5;

    return new Body(b, perihelion, aphelion, massSolar, marsAuRadius, MAROON, "Mars");
}

Body *createJupiter(Body *b){
    Vector2 perihelion = {4.95f, 0};
    Vector2 aphelion = {5.46f, 0};
    double massSolar = 9.55e-4;
    double auRadius = 4.67e-4;
    return new Body(b, perihelion, aphelion, massSolar, auRadius, ORANGE, "Jupiter");
}

Body *createSaturn(Body *b){
    Vector2 perihelion = {9.0412f, 0};
    Vector2 aphelion = {10.1238f, 0};
    double massSolar = 2.857e-4;
    double auRadius = 3.89e-4;
    return new Body(b, perihelion, aphelion, massSolar, auRadius, BEIGE, "Saturn");
}

Body *createUranus(Body *b){
    Vector2 perihelion = {18.2861f, 0};
    Vector2 aphelion = {20.0985f, 0};
    double massSolar = 4.367e-5;
    double auRadius = 1.696e-4;
    return new Body(b, perihelion, aphelion, massSolar, auRadius, SKYBLUE, "Uranus");
}

Body *createNeptune(Body *b){
    Vector2 perihelion = {29.81f, 0};
    Vector2 aphelion = {30.33f, 0};
    double massSolar = 5.15e-5;
    double auRadius = 1.646e-4;
    return new Body(b, perihelion, aphelion, massSolar, auRadius, DARKBLUE, "Neptune");
}

Body *createPluto(Body *b){
    Vector2 perihelion = {29.658f, 0};
    Vector2 aphelion = {49.305f, 0};
    double massSolar = 6.58e-9;
    double auRadius = 7.94e-6;
    return new Body(b, perihelion, aphelion, massSolar, auRadius, LIGHTGRAY, "Pluto");
}

void createSolarSystem(Sim *sim){
    sim->m_bodyCount = 0;
    sim->addBody(createSun());
    sim->addBody(createMercury(sim->m_bodies[0]));
    sim->addBody(createVenus(sim->m_bodies[0]));
    sim->addBody(createEarth(sim->m_bodies[0]));
    // sim->addBody(createMoon(sim->m_bodies[3]));
    sim->addBody(createMars(sim->m_bodies[0]));
    sim->addBody(createJupiter(sim->m_bodies[0]));
    sim->addBody(createSaturn(sim->m_bodies[0]));
    sim->addBody(createUranus(sim->m_bodies[0]));
    sim->addBody(createNeptune(sim->m_bodies[0]));
    sim->addBody(createPluto(sim->m_bodies[0]));
}
