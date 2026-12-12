#include "render.hpp"
#include "./common/utils.hpp"
#include "grid.hpp"
#include "assets.hpp"

void Render::RenderGrid(const Grid& grid, Color borderColor, Color gridColor)
{
    DrawRectangleLines(grid.GetPos().x, grid.GetPos().y, grid.GetGridWidth(), grid.GetGridHeight(), borderColor);
    auto grids = grid.GetGrids();
    auto rectSize = grid.GetGridSize();
    for(auto [pos, status] : grids)
    {
        if(status)
        {
            DrawRectangle(pos.x, pos.y, rectSize, rectSize, gridColor);
        }
    }
}


void Render::RenderShape(const Shape& shape, float gridSize, Color color)
{
    auto pos = shape.GetPos();
    for(int i=0;i<4;++i)
    {
        for(int j=0;j<4;++j)
        {
            if(IsBit1(shape.GetShape(), i*4+j))
            {
                DrawRectangleV(Vector2{pos.x+j*gridSize, pos.y+i*gridSize}, Vector2{gridSize,gridSize}, color);
            }
            // else
            // {
            //     DrawRectangleV(Vector2{pos.x+j*gridSize, pos.y+i*gridSize}, Vector2{gridSize,gridSize}, GRAY);
            // }
        }
    }
}
