#ifndef CONFIG_HPP
#define CONFIG_HPP


namespace configTetris
{
    const int GRIDSIZE = 30;
    const int WINDOW_WIDTH_GRID_COUNT=36;
    const int WINDOW_HEIGHT_GRID_COUNT=24;
    const int FPS = 60;
    const float DELTA = 1.0f/FPS;
    const float STARTPOSX = 0.0f;
    const float STARTPOSY = 0.0f;

    float dropVelocity = GRIDSIZE;
    float moveVelocity = 10*GRIDSIZE;
}

#endif