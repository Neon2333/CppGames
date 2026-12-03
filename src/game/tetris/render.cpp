#include "render.hpp"
#include "./common/utils.hpp"

std::array<Vector2,6> Render::CalculateShapeCordinates(Vector2 pos, float size, bool isShapeVertical)
{
    std::array<Vector2,6> cordinatesTmp;
    Vector2 sizeV{size, size};

    if(isShapeVertical)
    {
        for(int i=0;i<3;++i)
        {
            float yTmp = pos.y+i*size;
            for(int j=0;j<2;++j)
            {
                float xTmp = pos.x+j*size;
                Vector2 cubeNext = Vector2{xTmp, yTmp};
                cordinatesTmp.at(j+i*2)=cubeNext; 
            }
        }
    }
    else
    {
        for(int i=0;i<2;++i)
        {
            float yTmp = pos.y+i*size;
            for(int j=0;j<3;++j)
            {
                float xTmp = pos.x+j*size;
                Vector2 cubeNext = Vector2{xTmp, yTmp};
                cordinatesTmp.at(j+i*3)=cubeNext; 
            }
        }
    }

    return cordinatesTmp;
}

void Render::RenderGrid(int windowWidth, int windowHeight, int gridSize, Color color)
{
    int gridHY=0;
    int gridVX=0;
    for(int i=0;i<windowHeight;++i)
    {
        for(int j=0;j<windowWidth;++j)
        {
            DrawLine(0, gridHY, windowWidth, gridHY, color);    //横线
            DrawLine(gridVX, 0, gridVX, windowHeight, color);    //竖线
            if(gridHY < windowHeight)
                gridHY += gridSize;
            if(gridVX < windowWidth)
                gridVX += gridSize;
        }
    }
}


void Render::RenderShape(Vector2 pos, const std::array<uint8_t, 5>& shapes, int index, 
    float size, Color color)
{
    if(index>=5)
        return;

    bool isShapeVertical = GetBit(shapes.at(index), 6);
    std::array<Vector2,6> elementsCordinates = CalculateShapeCordinates(pos, size, isShapeVertical);
    for(int i=0;i<6;++i)
    {
        if(GetBit(shapes.at(index),i))
        {
            Vector2 cubeCordinate = elementsCordinates.at(i);
            DrawRectangleV(cubeCordinate, Vector2{size,size}, color);
        }
    }

    // DrawRectangleLines(x + i * size, y+j*size, size, size, WHITE);
}
