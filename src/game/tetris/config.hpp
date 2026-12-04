#ifndef CONFIG_HPP
#define CONFIG_HPP


namespace configTetris
{
    const int WINDOW_WIDTH = 1080;
    const int WINDOW_HEIGHT = 720;
    const int GRIDSIZE = 30;
    const int FPS = 60;
    const float DELTA = 1.0f/FPS;

    float dropVelocity = GRIDSIZE;
    float moveVelocity = 10*GRIDSIZE;
    
    int colCount = -1;
    int rowCount = -1; 
}

#endif