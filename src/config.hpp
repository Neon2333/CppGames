#ifndef CONFIG_HPP
#define CONFIG_HPP

namespace configMain
{
    const int GRIDSIZE = 30;
    const int WINDOW_WIDTH_GRID_COUNT=36;
    const int WINDOW_HEIGHT_GRID_COUNT=24;
    const float WINDOW_WIDTH = GRIDSIZE*WINDOW_WIDTH_GRID_COUNT;    //1080
    const float WINDOW_HEIGHT = GRIDSIZE*WINDOW_HEIGHT_GRID_COUNT;  //720

    const float LISTPOSX = 0.5*WINDOW_WIDTH-140;
    const float LISTPOSY = 0.5*WINDOW_HEIGHT-250;
    const float LIST_WIDTH = 300;
    const float LIST_HEIGHT = 500;


}

namespace configTetris
{
    const int GRIDSIZE = configMain::GRIDSIZE;
    const int GAMEAREA_WIDTH_GRID_COUNT=18;
    const int GAMEAREA_HEIGHT_GRID_COUNT=22;
    const float GAMEAREA_POSX=(configMain::WINDOW_WIDTH_GRID_COUNT-GAMEAREA_WIDTH_GRID_COUNT-2)*GRIDSIZE;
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

    const float GAMESTATEPOSX = configMain::WINDOW_WIDTH * 0.65;
    const float GAMESTATEPOSY = configMain::WINDOW_HEIGHT * 0.5;
    
    const float GAMEOVERPOSX = configMain::WINDOW_WIDTH * 0.6;
    const float GAMEOVERPOSY = configMain::WINDOW_HEIGHT * 0.5;

    const float DELTA = 1.0f/FPS;
    const float dropVelocity = GRIDSIZE;
    const float moveVelocity = 10*GRIDSIZE;
}


namespace configFps
{
    const float BLOCKSIZE = 30;
    // screen
    const float SCREEN_FPSPOSX = 5;
    const float SCREEN_FPSPOSY = 5;
    // canvas
    const float SCREEN_CANVAS_ORIGIN_POSX = BLOCKSIZE;
    const float SCREEN_CANVAS_ORIGIN_POSY = 23 * BLOCKSIZE;    // 画布原点在屏幕上的位置
    const float SCREEN_CANVAS_CENTERX = BLOCKSIZE * 18;
    const float SCREEN_CANVAS_CENTERY = BLOCKSIZE * 12;

    const float SCREEN_CANVAS_WIDTH = BLOCKSIZE * 34;
    const float SCREEN_CANVAS_HEIGHT = BLOCKSIZE * 22;
    


    // camera
    inline float CAMERA_ZOOM = 1.0f;   // canvas和相机取景框尺寸之比
    const float WORLD_CAMERA_WIDTH = SCREEN_CANVAS_WIDTH / CAMERA_ZOOM;  // 相机取景框尺寸，受到zoom影响
    const float WORLD_CAMERA_HEIGHT = SCREEN_CANVAS_HEIGHT / CAMERA_ZOOM;

    // map
    const float MAP_TILESIZE = 3;    // map一格对应世界坐标
    const int MAP_WIDTH_BLOCK_COUNT = 15;
    const int MAP_HEIGHT_BLOCK_COUNT = 15;
    const float CANVAS_MAP_ORIGIN_POSX = 27 * BLOCKSIZE;   // 地图原点在画布上的坐标
    const float CANVAS_MAP_ORIGIN_POSY = BLOCKSIZE;

    // world
    const float WORLD_HALFWALL = 1.0f;  //墙高
    const float WALL_DIVIDING_LINE_ANGLE_THRESHOLD= 0.00001f;
    const float WORLD_FOVX = PI * 0.25f;
    const int WORLD_EYE_RAY_COUNT = SCREEN_CANVAS_WIDTH / 2; // 射线数量取屏幕列数，性能瓶颈
    const float WORLD_EYE_RAY_DEPTH_MAX = MAP_HEIGHT_BLOCK_COUNT;   // 最远可视距离？

    inline float WORLD_CAMERA_POSX = 0.0f;
    inline float WORLD_CAMERA_POSY = 0.0f;


    // player
    const float MAP_PLAYERPOSX_INIT = 1.0f;
    const float MAP_PLAYERPOSY_INIT = 1.0f;
    const float WORLD_PLAYER_ANGLE_INIT = 3.1415926 / 4;
    inline float WORLD_PLAYER_VELOCITY = 10.0f; 
    inline float WORLD_PLAYER_ANGULAR_VELOCITY = 4.0f; 
}

#endif