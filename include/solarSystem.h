
#pragma once

#include "body.h"
#include "sim.h"

Body *createSun();
Body *createMercury(Body *b);
Body *createVenus(Body *b);
Body *createEarth(Body *b);
Body *createMoon(Body *b);
Body *createMars(Body *b);
Body *createJupiter(Body *b);
Body *createSaturn(Body *b);
Body *createUranus(Body *b);
Body *createNeptune(Body *b);
Body *createPluto(Body *b);
void createSolarSystem(Sim *sim);
