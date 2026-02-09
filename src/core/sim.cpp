#include "sim.h"

Sim::Sim() {
    m_simTime = 0;
    m_timeScale = 0.001;
    m_isPaused = false;
    m_maxBodies = 100;
    m_bodyCount = 0;

    m_bodies = new Body *[m_maxBodies];
}

Sim::~Sim() {

    if (m_bodies != NULL) {
        for (int i = 0; i < m_bodyCount; i++) {
            delete m_bodies[i];
        }

        delete m_bodies;
        m_bodies = NULL;
    }
}

void Sim::addBody(Body *body) {
    if (m_bodyCount >= m_maxBodies) {
        if (m_maxBodies == 0) {
            m_maxBodies = 16;
        } else {
            m_maxBodies *= 2;
        }
    }

    m_bodies[m_bodyCount] = body;
    m_bodyCount++;
}

void Sim::pause() { m_isPaused = true; };
void Sim::unpause() { m_isPaused = false; };
// void Sim::setTime(double time) { m_simTime = time; }
// double Sim::getTime() const { return m_simTime; }
// void Sim::setTimeScale(double time) { m_timeScale = time; }
// double Sim::getTimeScale() const { return m_timeScale; }
