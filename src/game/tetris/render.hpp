#ifndef RENDER_HPP
#define RENDER_HPP
#include "raylib.h"
#include <array>
#include <vector>


class Render
{
public:
    Render()=default;
    ~Render()=default;

    void RenderGrid(int windowWidth, int windowHeight, int gridSize, Color color);
    void RenderShape(Vector2 pos, const std::array<uint8_t, 5>& shapes, int index, 
        float size, Color color);
private:
    std::array<Vector2,6> CalculateShapeCordinates(Vector2 pos, float size, bool isShapeVertical);
};

#endif