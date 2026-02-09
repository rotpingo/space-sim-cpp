#include "uiHelper.h"
#include <cstdio>
#include <raylib.h>
#include <string>

void uiTimeHelper(double time, double timeScale) {
    DrawRectangleRounded((Rectangle){5, 5, 300, 150}, 0.2f, 20,
                         Fade(RED, 0.65f));

    std::string buffer;
    buffer.resize(64);
    std::snprintf(buffer.data(), buffer.size(), "Sim time: %.f", time);
    DrawText(buffer.c_str(), 12, 12, 22, (time > 1e6) ? ORANGE : GREEN);

    std::string scale_str;
    scale_str.resize(64);
    Color speedColor = GREEN;

    if (timeScale > 1e6) {
        speedColor = RED;
        std::snprintf(scale_str.data(), scale_str.size(), "Speed: x%.f",
                      timeScale);
    } else if (timeScale >= 1000) {
        speedColor = ORANGE;
        std::snprintf(scale_str.data(), scale_str.size(), "Speed: x%.f",
                      timeScale);
    } else if (timeScale > 1.0) {
        speedColor = YELLOW;
        std::snprintf(scale_str.data(), scale_str.size(), "Speed: x%.f",
                      timeScale);
    } else if (timeScale > 0.01) {
        speedColor = SKYBLUE;
        std::snprintf(scale_str.data(), scale_str.size(), "Speed: x%.2f",
                      timeScale);
    } else {
        speedColor = DARKGRAY;
        std::snprintf(scale_str.data(), scale_str.size(), "Speed: PAUSED");
    }

    DrawText(scale_str.c_str(), 12, 48, 28, speedColor);
}
