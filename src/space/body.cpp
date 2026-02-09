#include "body.h"
#include "physics.h"
#include "raylib.h"
#include <cmath>

Body::Body(Body *parent, Vector2 aphelion, Vector2 perihelion, float mass,
           float radius, Color color, std::string name) {
    // Defining body trail length

    if(parent == NULL){
        return;
    }

    m_parent = parent;
    m_perihelion = perihelion;
    m_aphelion = aphelion;
    m_mass = mass;
    m_radius = radius;
    m_color = color;
    m_name = name;

    // Distances from the parent
    float dx_peri = perihelion.x - parent->m_perihelion.x;
    float dy_peri = perihelion.y - parent->m_perihelion.y;

    float dx_aph = aphelion.x - parent->m_aphelion.x;
    float dy_aph = aphelion.y - parent->m_aphelion.y;

    float r_peri = sqrtf(dx_peri * dx_peri + dy_peri * dy_peri);
    float r_aph = sqrtf(dx_aph * dx_aph + dy_aph * dy_aph);

    // compute semi-major axis
    float a = (r_peri + r_aph) / 2.0f;

    // start at perihelion
    m_pos = perihelion;

    // fill the positions of the trail with the initial pos of the object

    for (int i = 0; i < 180; i++) {
        m_trail[i] = m_pos;
    }

    m_trailIndex = 0;
    m_trailFilled = 1;

    // tangential velocity using vis-viva
    float v = sqrtf(G * parent->m_mass * (2.0f / r_peri - 1.0f / a));

    // compute tangential direction perpendicular to radius vector from parent
    Vector2 r_hat = {dx_peri / r_peri, dy_peri / r_peri};

    // relative velocity
    m_vel.x = -r_hat.y * v;
    m_vel.y = r_hat.x * v;

    // add parent's velocity so the child follows the parent in space

    m_vel.x += parent->m_vel.x;
    m_vel.y += parent->m_vel.y;

    // initialize acceleration to zero
    m_acc = (Vector2){0, 0};
}

Body::Body(Vector2 pos, Vector2 vel, Vector2 acc, float mass, float radius,
           Color color, std::string name) {
    m_parent = NULL;
    m_pos = pos;
    m_vel = vel;
    m_acc = acc;
    m_mass = mass;
    m_radius = radius;
    m_color = color;
    m_name = name;
    m_trailFilled = 0;
}

// void Body::setPosition(Vector2 pos) {
//     m_pos.x = pos.x;
//     m_pos.y = pos.y;
// }
// Vector2 Body::getPosition() const { return m_pos; }
//
// void Body::setVelocity(Vector2 vel) { m_vel = vel; }
// Vector2 Body::getVelocity() const { return m_vel; }
//
// void Body::setAcceleration(Vector2 acc) { m_acc = acc; }
// Vector2 Body::getAcceleration() const { return m_acc; }
//
// void Body::setAphelion(Vector2 aph) { m_aphelion = aph; }
// Vector2 Body::getAphelion() const { return m_aphelion; }
//
// void Body::setPerihelion(Vector2 peri) { m_perihelion = peri; }
// Vector2 Body::getPerihelion() const { return m_perihelion; }
//
// void Body::setMass(float mass) { m_mass = mass; }
// float Body::getMass() const { return m_mass; }
//
// void Body::setRadius(float radius) { m_radius = radius; }
// float Body::getRadius() const { return m_radius; }
//
// void Body::setColor(Color color) { m_color = color; }
// Color Body::getColor() const { return m_color; }

// void Body::newOrbitingChild(Body *parent, Vector2 peri, Vector2 aph, float mass,
//                             float radius, Color color, std::string name) {
//
//     if (!parent) {
//         return;
//     }
//
//     m_parent = parent;
//     m_perihelion = peri;
//     m_aphelion = aph;
//     m_mass = mass;
//     m_radius = radius;
//     m_color = color;
//     m_name = name;
// }
