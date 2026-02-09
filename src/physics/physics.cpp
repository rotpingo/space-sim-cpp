
#include "physics.h"
#include "sim.h"
#include <cmath>
#include <cstdio>

using std::printf;

void applyPhysics(Sim *sim, double frame_dt) {
    double dt = frame_dt * sim->m_timeScale;

    const double SOFTENING = 0.1e-6;

    // reset all accelerations to zero
    // we accumulate new gravitational acceleration each physics step
    for (int i = 0; i < sim->m_bodyCount; i++) {
        sim->m_bodies[i]->m_acc.x = 0;
        sim->m_bodies[i]->m_acc.y = 0;
    }

    // calculate gravitational acceleration between every pari
    for (int i = 0; i < sim->m_bodyCount; i++) {
        for (int j = i + 1; j < sim->m_bodyCount; j++) {

            // Vector from body 1 to body j
            double dx = sim->m_bodies[j]->m_pos.x - sim->m_bodies[i]->m_pos.x;
            double dy = sim->m_bodies[j]->m_pos.y - sim->m_bodies[i]->m_pos.y;

            // Distance squared with a tiny softening to prevent division by
            // zero
            double r_square = dx * dx + dy * dy + SOFTENING;

            // inverse distance
            double inv_r = 1.0 / sqrt(r_square);

            // this is the inverse distance cubed: 1/r^3
            double inv_r_cubed = inv_r * inv_r * inv_r;

            /*
             * Acceleration contribution on body i caused by body j
             * F = G * mass_j / r^2 -> a = F / mass_j / r^2 * dx or
             * dy Direction = dx, dy
             */
            double ax_i = G * sim->m_bodies[j]->m_mass * inv_r_cubed * dx;
            double ay_i = G * sim->m_bodies[j]->m_mass * inv_r_cubed * dy;

            // Apply Newton's third law

            double ax_j = -G * sim->m_bodies[i]->m_mass * inv_r_cubed * dx;
            double ay_j = -G * sim->m_bodies[i]->m_mass * inv_r_cubed * dy;

            // Apply results

            sim->m_bodies[i]->m_acc.x += ax_i;
            sim->m_bodies[i]->m_acc.y += ay_i;

            sim->m_bodies[j]->m_acc.x += ax_j;
            sim->m_bodies[j]->m_acc.y += ay_j;
        }
    }

    // Integrate - Update velocity and position
    // using Semi-implicit Euler (velocity first, then posiiton)
    // much more stable than basic Euler

    for (int i = 0; i < sim->m_bodyCount; i++) {
        Body *b = sim->m_bodies[i];

        // vel = vel + acc * dt
        b->m_vel.x += b->m_acc.x * dt;
        b->m_vel.y += b->m_acc.y * dt;

        // xPos = xPos + vel * dt
        b->m_pos.x += b->m_vel.x * dt;
        b->m_pos.y += b->m_vel.y * dt;

        if (i != 0 && b->m_parent != NULL) {
            b->m_trail[b->m_trailIndex] =
                (Vector2){b->m_pos.x - b->m_parent->m_pos.x,
                          b->m_pos.y - b->m_parent->m_pos.y};
            b->m_trailIndex = (b->m_trailIndex + 1) % TRAIL_LENGTH;
            if (b->m_trailFilled < TRAIL_LENGTH) {
                b->m_trailFilled++;
            }
        }
    }
}
