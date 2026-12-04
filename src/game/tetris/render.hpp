#ifndef RENDER_HPP
#define RENDER_HPP
#include "raylib.h"
#include <vector>

class Grid;
class Render
{
public:
    Render()=default;
    ~Render()=default;

    void RenderGrid(Grid grid, Color color);
    void RenderShape(const Vector2& pos, const uint16_t shape, float gridSize, Color color);
};

#endif