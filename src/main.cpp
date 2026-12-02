#include <iostream>
#include "./game/tetris/tetris.hpp"
#include "./common/logger.hpp"

int main()
{
    InitSpdlog();

    LOG_INFO << "system initialize complete..\n";

    TetrisMainLoop();

    return 0;
}