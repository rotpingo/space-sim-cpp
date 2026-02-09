#pragma once

#include "body.h"
#include "sim.h"

void drawSim(Sim *sim);
void drawTrail(Body *body, float AU_TO_PIXELS, Vector2 center);
void draw_trajectory(Body *body);
