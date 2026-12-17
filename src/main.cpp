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

    int activeIndex = -1;
    while(!WindowShouldClose())    
    {
        BeginDrawing();
        ClearBackground(WHITE); 

        GuiSetStyle(DEFAULT, TEXT_SIZE, 22);

        DrawText("Choose Game", 36*15-75, 36*12-300, 20, BLACK);
        int scrollIndex = 0;
        GuiListView({36*15-140, 36*12-250, 300, 500}, "Tetris;Fps", &scrollIndex, &activeIndex);
        if(activeIndex>=0)
        {
            cursys = (CurSys)activeIndex;
            EndDrawing();
            break;
        }
        EndDrawing();
    }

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

    return 0;
}