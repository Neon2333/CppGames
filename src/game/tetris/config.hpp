#ifndef CONFIG_HPP
#define CONFIG_HPP


namespace configTetris
{
    const int GRIDSIZE = 30;
    const int WINDOW_WIDTH_GRID_COUNT=36;
    const int WINDOW_HEIGHT_GRID_COUNT=24;
    const float WINDOW_WIDTH = GRIDSIZE*WINDOW_WIDTH_GRID_COUNT;
    const float WINDOW_HEIGHT = GRIDSIZE*WINDOW_HEIGHT_GRID_COUNT;

    const int GAMEAREA_WIDTH_GRID_COUNT=18;
    const int GAMEAREA_HEIGHT_GRID_COUNT=22;
    const float GAMEAREA_POSX=(WINDOW_WIDTH_GRID_COUNT-GAMEAREA_WIDTH_GRID_COUNT-2)*GRIDSIZE;
    const float GAMEAREA_POSY=GRIDSIZE;

    const int FPS = 60;
    const float FPSPOSX = 5;
    const float FPSPOSY = 5;

    const float STARTPOSX = GAMEAREA_POSX+GRIDSIZE;
    const float STARTPOSY = GAMEAREA_POSY;
    const float NEXTSHAPEPOSX = GRIDSIZE * 5;
    const float NEXTSHAPEPOSY = GRIDSIZE * 3;

    const float SCOREPOSX = GRIDSIZE * 6;
    const float SCOREPOSY = GRIDSIZE * 7;

    const float GAMESTATEPOSX = WINDOW_WIDTH * 0.65;
    const float GAMESTATEPOSY = WINDOW_HEIGHT * 0.5;
    
    const float GAMEOVERPOSX = WINDOW_WIDTH * 0.6;
    const float GAMEOVERPOSY = WINDOW_HEIGHT * 0.5;

    const float DELTA = 1.0f/FPS;
    const float dropVelocity = GRIDSIZE;
    const float moveVelocity = 10*GRIDSIZE;
}

#endif