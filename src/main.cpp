#include <iostream>
#include "./game/tetris/tetris.hpp"
#include "./common/logger.hpp"

int main(int argc, char** argv)
{
    InitSpdlog();

    LOGGER_INFO << "system initialize complete..\n";

    InitTetris();
    TetrisMainLoop();

    return 0;
}