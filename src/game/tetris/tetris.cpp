#include "tetris.hpp"
#include <raylib.h>
#include "assets.hpp"
#include "render.hpp"
#include <assert.h>
#include <iostream>
#include "config.hpp"
#include "collision.hpp"
#include "grid.hpp"

extern std::vector<bool> gridsCollision;

// std::unordered_map<KeyboardKey,int> mapKeyShape
// {
// };


void TetrisMainLoop()
{
   SetTargetFPS(configTetris::FPS);
   InitWindow(configTetris::WINDOW_WIDTH, configTetris::WINDOW_HEIGHT, "CppGames");
   
   int shapeIndex=0;
   Vector2 pos{400.0f, 0.0f};

   float posYTmp=0.0f;
   float posXTmp=0.0f;

   while(!WindowShouldClose())
   {
      BeginDrawing();
      ClearBackground(WHITE); 



      DrawFPS(configTetris::WINDOW_WIDTH-100, configTetris::WINDOW_HEIGHT-100);
      // auto keyTmp = mapKey2Shape[(KeyboardKey)GetKeyPressed()];

      
      

      /*
       * 控制移动
       */
      switch(GetKeyPressed())
      {
         case KEY_W:
            shapeIndex=(shapeIndex + 1)%5;
            break;
         case KEY_S:
            configTetris::dropVelocity*=20;
            break;
         default:
            break;
      }
      posYTmp+=configTetris::DELTA*configTetris::dropVelocity;
      if(posYTmp>=configTetris::GRIDSIZE)
      {
         pos.y+=configTetris::GRIDSIZE;
         posYTmp=0.0f;
      }
      if(pos.y > configTetris::WINDOW_WIDTH)
         pos.y=0;


      if(IsKeyDown((int)KEY_A))
      {
         posXTmp+=configTetris::DELTA*configTetris::moveVelocity;
         if(posXTmp>=configTetris::GRIDSIZE)
         {
            pos.x-=configTetris::GRIDSIZE;
            posXTmp=0.0f;
         }
      }
      else if(IsKeyDown((int)KEY_D))
      {
         posXTmp+=configTetris::DELTA*configTetris::moveVelocity;
         if(posXTmp>=configTetris::GRIDSIZE)
         {
            pos.x+=configTetris::GRIDSIZE;
            posXTmp=0.0f;
         }
      }
      if(pos.x<0)
      {
         pos.x = 0;
      }
      else if(pos.x>configTetris::WINDOW_WIDTH-2*configTetris::GRIDSIZE)
      {
         pos.x = configTetris::WINDOW_WIDTH-2*configTetris::GRIDSIZE;
      }


      /*
      * 渲染图形 
      */
      Render render;
      // render.RenderGrid(WINDOW_WIDTH, WINDOW_HEIGHT, GRIDSIZE, GRAY);
      render.RenderShape(pos, shapes.at(shapeIndex), configTetris::GRIDSIZE, BLUE);
      render.RenderGrid(Grid::GetInstance(), BLACK);

      

      /*
       * 碰撞检测
       */
      InitCollision();
      auto grids = Grid::GetInstance().GetGrids();
      for(int i=0;i<configTetris::rowCount*configTetris::colCount;++i)
      {
         if(gridsCollision.at(i))
         {
            auto [posGrid, status] = grids.at(i);
            DrawRectangle(posGrid.x, posGrid.y, configTetris::GRIDSIZE, configTetris::GRIDSIZE, LIGHTGRAY);
         }
      }

      EndDrawing();
      //事件注册
   }

}