#ifndef COLLISION_HPP
#define COLLISION_HPP

#include <vector>
#include "grid.hpp"
#include "config.hpp"

std::vector<bool> gridsCollision;
inline void InitCollision()
{
    Grid::InitGrid(
        configTetris::WINDOW_WIDTH, configTetris::WINDOW_HEIGHT, configTetris::GRIDSIZE);
    auto grid = Grid::GetInstance();
    configTetris::rowCount = grid.GetRowCount();
    configTetris::colCount = grid.GetColCount();
    gridsCollision.resize(configTetris::rowCount*configTetris::colCount);
}


#endif