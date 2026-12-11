#ifndef RENDER_HPP
#define RENDER_HPP
#include "raylib.h"

class Grid;
class Shape;

class Render
{
public:
    Render()=default;
    ~Render()=default;

    void RenderGrid(const Grid& grid, Color borderColor, Color gridColor);
    void RenderShape(const Shape& shape, float gridSize, Color color);
};

#endif