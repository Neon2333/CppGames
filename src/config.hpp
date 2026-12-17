#ifndef CONFIG_HPP
#define CONFIG_HPP

namespace configMain
{
    const int GRIDSIZE = 30;
    const int WINDOW_WIDTH_GRID_COUNT=36;
    const int WINDOW_HEIGHT_GRID_COUNT=24;
    const float WINDOW_WIDTH = GRIDSIZE*WINDOW_WIDTH_GRID_COUNT;
    const float WINDOW_HEIGHT = GRIDSIZE*WINDOW_HEIGHT_GRID_COUNT;

    const float LISTPOSX = 0.5*WINDOW_WIDTH-140;
    const float LISTPOSY = 0.5*WINDOW_HEIGHT-250;
    const float LIST_WIDTH = 300;
    const float LIST_HEIGHT = 500;
}

namespace configTetris
{
    // const int GRIDSIZE = 30;
    // const int WINDOW_WIDTH_GRID_COUNT=36;
    // const int WINDOW_HEIGHT_GRID_COUNT=24;
    // const float WINDOW_WIDTH = GRIDSIZE*WINDOW_WIDTH_GRID_COUNT;
    // const float WINDOW_HEIGHT = GRIDSIZE*WINDOW_HEIGHT_GRID_COUNT;

    const int GAMEAREA_WIDTH_GRID_COUNT=18;
    const int GAMEAREA_HEIGHT_GRID_COUNT=22;
    const float GAMEAREA_POSX=(configMain::WINDOW_WIDTH_GRID_COUNT-GAMEAREA_WIDTH_GRID_COUNT-2)*configMain::GRIDSIZE;
    const float GAMEAREA_POSY=configMain::GRIDSIZE;

    const int FPS = 60;
    const float FPSPOSX = 5;
    const float FPSPOSY = 5;

    const float STARTPOSX = GAMEAREA_POSX+configMain::GRIDSIZE;
    const float STARTPOSY = GAMEAREA_POSY;
    const float NEXTSHAPEPOSX = configMain::GRIDSIZE * 5;
    const float NEXTSHAPEPOSY = configMain::GRIDSIZE * 3;

    const float SCOREPOSX = configMain::GRIDSIZE * 6;
    const float SCOREPOSY = configMain::GRIDSIZE * 7;

    const float GAMESTATEPOSX = configMain::WINDOW_WIDTH * 0.65;
    const float GAMESTATEPOSY = configMain::WINDOW_HEIGHT * 0.5;
    
    const float GAMEOVERPOSX = configMain::WINDOW_WIDTH * 0.6;
    const float GAMEOVERPOSY = configMain::WINDOW_HEIGHT * 0.5;

    const float DELTA = 1.0f/FPS;
    const float dropVelocity = configMain::GRIDSIZE;
    const float moveVelocity = 10*configMain::GRIDSIZE;
}

#endif