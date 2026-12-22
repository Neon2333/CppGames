#include <iostream>
#include "./common/logger.hpp"
#include <raygui.h>
#include "config.hpp"
#include "./game/tetris/tetris.hpp"
#include "./game/fps/fps.hpp"

int main(int argc, char** argv)
{
    InitSpdlog();
    InitWindow(configMain::WINDOW_WIDTH, configMain::WINDOW_HEIGHT, "CppGames");
    LOGGER_INFO << "system initialize complete..\n";

    // 子系统选择
    enum class CurSys
    {
        None=-1,
        Tetris,
        Fps
    };
    CurSys cursys=CurSys::None;

    int activeGameIndex = -1;
    while(!WindowShouldClose())    
    {
        // BeginDrawing();
        // ClearBackground(WHITE); 

        // GuiSetStyle(DEFAULT, TEXT_SIZE, 22);    // raygui设置全局字体

        // // 菜单
        // const float halfWidth = configMain::WINDOW_WIDTH*0.5;
        // const float halfHeight = configMain::WINDOW_HEIGHT*0.5;
        // // DrawText("Choose Game", halfWidth-75, halfHeight-300, 20, BLACK);
        // DrawText("Choose Game", configMain::LISTPOSX+configMain::LIST_WIDTH*0.5, configMain::LISTPOSY-50, 20, BLACK);
        // int scrollIndex = 0;
        // GuiListView(
        //     {configMain::LISTPOSX, configMain::LISTPOSY, configMain::LIST_WIDTH, configMain::LIST_HEIGHT}, 
        //     "Tetris;Fps", &scrollIndex, &activeGameIndex);
        // if(activeGameIndex>=0)
        // {
        //     cursys = (CurSys)activeGameIndex;
        //     EndDrawing();
        //     // break;
        // }
        // else
        //     EndDrawing();


        // // 进入游戏
        // switch(cursys)
        // {
        // case CurSys::Tetris:
        //     // Tetris
        //     InitTetris();
        //     TetrisMainLoop();
        //     break;
        // case CurSys::Fps:
        //     // FPS
        //     InitFps();
        //     FpsMainLoop();
        //     break;
        // default:
        //     break;
        // }


        // // q退出游戏
        // cursys = CurSys::None;
        // activeGameIndex = -1;
            InitFps();
            FpsMainLoop();
    }

    return 0;
}