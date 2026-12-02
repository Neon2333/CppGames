#include "tetris.hpp"
#include <raylib.h>
#include "assets.hpp"
#include "render.hpp"
#include <unordered_map>
#include <iostream>

std::unordered_map<KeyboardKey,int> mapKey2Shape
{
   {KEY_ONE, 0},
   {KEY_TWO, 1},
   {KEY_THREE, 2},
   {KEY_FOUR, 3},
   {KEY_FIVE, 4},
};

void TetrisMainLoop()
{
   InitWindow(800,600,"title");
   int shapeIndex=0;
   while(!WindowShouldClose())
   {
      //绘图
      BeginDrawing();
      ClearBackground(WHITE);

      int keyTmp = GetKeyPressed();
      if(keyTmp!=0)
      {
         shapeIndex = mapKey2Shape[(KeyboardKey)keyTmp];
      }


      Render render;
      render.RenderShape(shapes, shapeIndex, Vector2{200, 200}, 50, BLUE);


      EndDrawing();
      //事件注册
   }

}