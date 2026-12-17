#include <iostream>
#include "./game/tetris/tetris.hpp"
#include "./common/logger.hpp"
#include <raygui.h>

int main(int argc, char** argv)
{
    InitSpdlog();
    InitWindow(36*30, 36*24, "CppGames");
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
        BeginDrawing();
        ClearBackground(WHITE); 

        GuiSetStyle(DEFAULT, TEXT_SIZE, 22);    // raygui设置全局字体

        // 菜单
        DrawText("Choose Game", 36*15-75, 36*12-300, 20, BLACK);
        int scrollIndex = 0;
        GuiListView({36*15-140, 36*12-250, 300, 500}, "Tetris;Fps", &scrollIndex, &activeGameIndex);
        if(activeGameIndex>=0)
        {
            cursys = (CurSys)activeGameIndex;
            EndDrawing();
            // break;
        }
        else
            EndDrawing();


        // 进入游戏
        switch(cursys)
        {
        case CurSys::Tetris:
            // Tetris
            InitTetris();
            TetrisMainLoop();
            break;
        case CurSys::Fps:
            // FPS
            break;
        default:
            break;
        }


        // q退出游戏
        cursys = CurSys::None;
        activeGameIndex = -1;
    }

    return 0;
}