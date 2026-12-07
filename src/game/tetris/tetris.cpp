#include "tetris.hpp"
#include <raylib.h>
#include <assert.h>
#include <iostream>
#include "config.hpp"
#include "assets.hpp"
#include "grid.hpp"
#include "render.hpp"

std::unordered_map<KeyboardKey,int> Dir 
{
    {KEY_W,0},
    {KEY_A,1},
    {KEY_D,2},
    {KEY_S,3},
};


void InitTetris()
{
   Grid::InitGrid(configTetris::WINDOW_HEIGHT_GRID_COUNT, configTetris::WINDOW_WIDTH_GRID_COUNT, configTetris::GRIDSIZE);
   auto grid = Grid::GetInstance();
}

void TetrisMainLoop()
{
   SetTargetFPS(configTetris::FPS);
   const int windowWidth = configTetris::WINDOW_WIDTH_GRID_COUNT*configTetris::GRIDSIZE;
   const int windowHeight = configTetris::WINDOW_HEIGHT_GRID_COUNT*configTetris::GRIDSIZE;
   InitWindow(windowWidth, windowHeight, "CppGames");
   
   Vector2 startPos{configTetris::STARTPOSX, configTetris::STARTPOSY};
   Vector2 posTmp{0.0f, 0.0f};

   Shape shape{startPos, Shape::ShapeType::T, 0};

   while(!WindowShouldClose())
   {
      BeginDrawing();
      ClearBackground(WHITE); 
      DrawFPS(windowWidth-100, windowHeight-100);

      
      

      /*
       * moving control 
       */
      switch(GetKeyPressed())
      {
         case KEY_W://rotate
            shape.TryRotate90();
            break;
         case KEY_S:
            configTetris::dropVelocity*=20;
            break;
         default:
            break;
      } 

      if(IsKeyDown((int)KEY_A))
      {
         posTmp.x+=configTetris::DELTA*configTetris::moveVelocity;
         if(posTmp.x>=configTetris::GRIDSIZE)
         {
            // pos.x-=configTetris::GRIDSIZE;
            shape.TryStep(Grid::GetInstance(), 0);
            posTmp.x=0.0f;
         }
      }
      else if(IsKeyDown((int)KEY_D))
      {
         posTmp.x+=configTetris::DELTA*configTetris::moveVelocity;
         if(posTmp.x>=configTetris::GRIDSIZE)
         {
            // pos.x+=configTetris::GRIDSIZE;
            shape.TryStep(Grid::GetInstance(), 1);
            posTmp.x=0.0f;
         }
      }
      

      // if(pos.x<0)
      // {
      //    pos.x = 0;
      // }
      // else if(pos.x>windowWidth-2*configTetris::GRIDSIZE)
      // {
      //    pos.x = windowWidth-2*configTetris::GRIDSIZE;
      // }
      posTmp.y+=configTetris::DELTA*configTetris::dropVelocity;
      if(posTmp.y>=configTetris::GRIDSIZE)
      {
         // pos.y+=configTetris::GRIDSIZE;
         shape.TryStep(Grid::GetInstance(), 2);
         posTmp.y=0.0f;
      }
      // if(pos.y > windowHeight)
      // {
      //    pos.y=0.0f;
      //    shape.TryMove(Grid::GetInstance(), pos);
      // }




      /*
      *  render
      */
      Render render;
      render.RenderGrid(Grid::GetInstance(), PINK);
      render.RenderShape(shape, configTetris::GRIDSIZE, BLUE);



      EndDrawing();
      //事件注册
   }

}