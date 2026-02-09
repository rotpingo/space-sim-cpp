#pragma once

#include "body.h"

class Sim {
  public:
    int m_bodyCount;
    int m_maxBodies;
    Body **m_bodies;
    double m_simTime;
    double m_timeScale;
    bool m_isPaused;

  public:
    Sim();
    ~Sim();

    void pause();
    void unpause();

    void addBody(Body *body);
    void update(float deltaTime);
    void render();
};
