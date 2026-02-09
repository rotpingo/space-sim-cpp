#pragma once

#include "raylib.h"
#include <string>

#define TRAIL_LENGTH 180

class Body {

  public:
    int m_trailIndex;
    int m_trailFilled;
    Vector2 m_trail[180];
    Body *m_parent;
    float m_mass;
    float m_radius;
    std::string m_name;
    Vector2 m_pos;
    Vector2 m_vel;
    Vector2 m_acc;
    Vector2 m_aphelion;
    Vector2 m_perihelion;
    Color m_color;

  public:
    Body(Body *parent, Vector2 aphelion, Vector2 perihelion, float mass,
         float radius, Color color, std::string name);
    Body(Vector2 pos, Vector2 vel, Vector2 acc, float mass, float radius,
         Color color, std::string name);
};
