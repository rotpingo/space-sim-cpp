#include "body.h"
#include "raylib.h"
#include "sim.h"

void drawTrail(Body *body, float AU_TO_PIXELS, Vector2 center) {

    if (body->m_trailFilled < 2) {
        return;
    }

    for (int i = 0; i < body->m_trailFilled - 1; i++) {
        int index1 = (body->m_trailIndex + i) % TRAIL_LENGTH;
        int index2 = (body->m_trailIndex + i + 1) % TRAIL_LENGTH;

        Vector2 p1 = body->m_trail[index1];
        Vector2 p2 = body->m_trail[index2];

        p1.x += body->m_parent->m_pos.x;
        p1.y += body->m_parent->m_pos.y;
        p2.x += body->m_parent->m_pos.x;
        p2.x += body->m_parent->m_pos.y;

        Color color = body->m_color;
        color.a = 200 * (float)i / TRAIL_LENGTH;
        DrawLineV((Vector2){p1.x * AU_TO_PIXELS + center.x,
                            p1.y * AU_TO_PIXELS + center.y},
                  (Vector2){p2.x * AU_TO_PIXELS + center.x,
                            p2.y * AU_TO_PIXELS + center.y},
                  color);
    }
}

void drawSim(Sim *sim) {
    const float AU_TO_PIXELS = 50.0f;
    float renderScale = 50.0f;

    Vector2 center = {GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f};

    for (int i = 0; i < sim->m_bodyCount; i++) {
        Body *b = sim->m_bodies[i];

        Vector2 screenPos = {b->m_pos.x * AU_TO_PIXELS + center.x,
                             b->m_pos.y * AU_TO_PIXELS + center.y};

        float radius;

        if (i == 0) {
            radius = b->m_radius * AU_TO_PIXELS * 10.0f;
        } else {
            radius = b->m_radius * AU_TO_PIXELS * renderScale;
        }

        DrawCircleV(screenPos, radius, b->m_color);
        drawTrail(b, AU_TO_PIXELS, center);
    }
}
