#include "tetris.hpp"
#include <raylib.h>
#include "assets.hpp"
#include "render.hpp"
#include <unordered_map>
#include <assert.h>
#include <iostream>

std::unordered_map<KeyboardKey,int> mapKeyShape
{
   {KEY_ONE, 0},
   {KEY_TWO, 1},
   {KEY_THREE, 2},
   {KEY_FOUR, 3},
   {KEY_FIVE, 4},
};

namespace
{
   const int WINDOW_WIDTH = 1080;
   const int WINDOW_HEIGHT = 720;
   const int gridSize = 50;
   const int FPS = 60;
   const float delta = 1.0f/FPS;
   float dropVelocity = gridSize;
   float moveVelocity = 10*gridSize;
}

void TetrisMainLoop()
{
   SetTargetFPS(FPS);
   InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "CppGames");
   
   int shapeIndex=0;
   Vector2 pos{400.0f, 0.0f};

   float posYTmp=0.0f;
   float posXTmp=0.0f;

   while(!WindowShouldClose())
   {
      //绘图
      BeginDrawing();
      ClearBackground(WHITE);

      DrawFPS(WINDOW_WIDTH-100, WINDOW_HEIGHT-100);

      // auto keyTmp = mapKey2Shape[(KeyboardKey)GetKeyPressed()];
      switch(GetKeyPressed())
      {
         case KEY_W:
            shapeIndex=(shapeIndex + 1)%5;
            break;
         case KEY_S:
            dropVelocity*=20;
            break;
         default:
            break;
      }

      posYTmp+=delta*dropVelocity;
      if(posYTmp>=gridSize)
      {
         pos.y+=gridSize;
         posYTmp=0.0f;
      }
      if(pos.y > WINDOW_HEIGHT)
         pos.y=0;


      if(IsKeyDown((int)KEY_A))
      {
         posXTmp+=delta*moveVelocity;
         if(posXTmp>=gridSize)
         {
            pos.x-=gridSize;
            posXTmp=0.0f;
         }
      }
      else if(IsKeyDown((int)KEY_D))
      {
         posXTmp+=delta*moveVelocity;
         if(posXTmp>=gridSize)
         {
            pos.x+=gridSize;
            posXTmp=0.0f;
         }
      }
      if(pos.x<0)
      {
         pos.x = 0;
      }
      else if(pos.x>WINDOW_WIDTH-2*gridSize)
      {
         pos.x = WINDOW_WIDTH-2*gridSize;
      }





      Render render;
      // render.RenderGrid(WINDOW_WIDTH, WINDOW_HEIGHT, gridSize, GRAY);
      render.RenderShape(pos, shapes, shapeIndex, gridSize, BLUE);


      EndDrawing();
      //事件注册
   }

}