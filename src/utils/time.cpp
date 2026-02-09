#include "raylib.h"
#include "time.h"

void speedTime(Sim *sim){
    
    if(IsKeyDown(KEY_RIGHT)){
        sim->m_timeScale += 10;
    }
    if(IsKeyDown(KEY_LEFT)){
        sim->m_timeScale -= 10;
    }
    if(IsKeyDown(KEY_UP)){
        sim->m_timeScale += 1;
    }
    if(IsKeyDown(KEY_DOWN)){
        sim->m_timeScale -= 1;
    }

    if(sim->m_timeScale <= 0.0001){
        sim->m_timeScale = 0;
    }
}
