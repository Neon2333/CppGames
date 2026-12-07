#include "render.hpp"
#include "./common/utils.hpp"
#include "grid.hpp"
#include "assets.hpp"

void Render::RenderGrid(const Grid& grid, Color color)
{
    auto grids = grid.GetGrids();
    auto rectSize = grid.GetGridSize();
    for(auto [pos, status] : grids)
    {
        if(status)
        {
            // DrawRectangleLines(pos.x, pos.y, rectSize, rectSize, color);
            DrawRectangle(pos.x, pos.y, rectSize, rectSize, color);
        }
    }
}


void Render::RenderShape(const Shape& shape, float gridSize, Color color)
{
    for(int i=0;i<4;++i)
    {
        for(int j=0;j<4;++j)
        {
            if(IsBit1(shape.GetShape(), i*4+j))
            {
                auto pos = shape.GetPos();
                DrawRectangleV(Vector2{pos.x+j*gridSize, pos.y+i*gridSize}, Vector2{gridSize,gridSize}, color);
            }
        }
    }
}
