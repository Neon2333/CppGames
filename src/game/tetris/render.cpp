#include "render.hpp"
#include "./common/utils.hpp"
#include "grid.hpp"

void Render::RenderGrid(Grid grid, Color color)
{
    auto grids = grid.GetGrids();
    auto rectSize = grid.GetGridSize();
    for(auto [pos, status] : grids)
    {
        if(status)
            DrawRectangleLines(pos.x, pos.y, rectSize, rectSize, color);
    }
}


void Render::RenderShape(const Vector2& pos, const uint16_t shape, float gridSize, Color color)
{
    for(int i=0;i<4;++i)
    {
        for(int j=0;j<4;++j)
        {
            if(GetBit(shape, i*4+j))
            {
                DrawRectangleV(Vector2{pos.x+j*gridSize, pos.y+i*gridSize}, Vector2{gridSize,gridSize}, color);
            }
        }
    }

    // DrawRectangleLines(x + i * size, y+j*size, size, size, WHITE);
}
