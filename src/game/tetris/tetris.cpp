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

const int FPS = 2;
const float delta = 1.0f/FPS;
const float velocity = 100.0f;

void TetrisMainLoop()
{
   SetTargetFPS(FPS);
   InitWindow(1080,720,"title");
   
   int shapeIndex=0;
   Vector2 pos{400.0f, 0.0f};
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

      pos.y+=delta*velocity;


      Render render;
      render.RenderShape(pos, shapes, shapeIndex, 50, BLUE);


      EndDrawing();
      //事件注册
   }

}