#include "tetris.hpp"
#include <raylib.h>
#include <assert.h>
#include <iostream>
#include "config.hpp"
#include "assets.hpp"
#include "grid.hpp"
#include "render.hpp"
#include "./common/utils.hpp"

std::unordered_map<KeyboardKey,int> Dir 
{
    {KEY_W,0},
    {KEY_A,1},
    {KEY_D,2},
    {KEY_S,3},
};


void InitTetris()
{
   Grid::InitGrid(Vector2{configTetris::GAMEAREA_POSX,configTetris::GAMEAREA_POSY}, 
      configTetris::GAMEAREA_HEIGHT_GRID_COUNT, configTetris::GAMEAREA_WIDTH_GRID_COUNT, configTetris::GRIDSIZE);
   auto grid = Grid::GetInstance();
}

void TetrisMainLoop()
{
   SetTargetFPS(configTetris::FPS);
   InitWindow(configTetris::WINDOW_WIDTH, configTetris::WINDOW_HEIGHT, "CppGames");
  
   int score = 0;

   // first shape
   Vector2 startPos{configTetris::STARTPOSX, configTetris::STARTPOSY};
   Vector2 posTmp=startPos;
   Shape shape{Grid::GetInstance(), startPos};
   float dropVelocity = configTetris::dropVelocity; 

   // next shape
   Vector2 nextShapePos{configTetris::NEXTSHAPEPOSX, configTetris::NEXTSHAPEPOSY};
   Shape shapeNext{Grid::GetInstance(), nextShapePos};

   Shape::ShapeType nextShapeType = (Shape::ShapeType)GenerateRandom(0,4);
   shape.RegisterResetCallback([&score, &shape, &shapeNext, &nextShapeType, &dropVelocity]{
      // 当前shape重置
      shape.Reset(Vector2{configTetris::STARTPOSX, configTetris::STARTPOSY}, nextShapeType);
      dropVelocity=configTetris::dropVelocity;

      // 下一个shape
      nextShapeType = (Shape::ShapeType)GenerateRandom(0,4);
      shapeNext.SetType(nextShapeType);

      // 消除行
      auto rowIndexs = Grid::GetInstance().GetFullRowIndex();
      if(rowIndexs.has_value())
      {
         for(const auto rowIndex : rowIndexs.value())
         {
            Grid::GetInstance().ClearRow(rowIndex);
         }
         // 计分
         // score+=rowIndexs.value().size();
         switch(score)
         {
         case 1:
            score+=1;
            break;
         case 2:
            score+=3;
            break;
         case 3:
            score+=5;
            break;
         default:
            Assert(false, "wrong score..");
         }

      }
   });

   while(!WindowShouldClose())
   {
      BeginDrawing();
      ClearBackground(WHITE); 

      // UI
      DrawFPS(configTetris::FPSPOSX, configTetris::FPSPOSY);
      DrawRectangleLines(configTetris::NEXTSHAPEPOSX-100, configTetris::NEXTSHAPEPOSY-50, 300, 250, PURPLE);
      DrawText("Next: ", configTetris::NEXTSHAPEPOSX-80, configTetris::NEXTSHAPEPOSY+10, 20, BLACK);        
      DrawText("SCORE: ", configTetris::SCOREPOSX-110, configTetris::SCOREPOSY+10, 20, BLACK);        
      DrawText(std::to_string(score).c_str(), configTetris::SCOREPOSX, configTetris::SCOREPOSY, 40, RED);        



      
      

      /*
       * moving control 
       */
      switch(GetKeyPressed())
      {
         case KEY_W://rotate
            shape.TryRotate90(Grid::GetInstance());
            break;
         case KEY_S:
            dropVelocity*=10;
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
      posTmp.y+=configTetris::DELTA*dropVelocity;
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
      render.RenderGrid(Grid::GetInstance(), GREEN, ORANGE);
      render.RenderShape(shape, configTetris::GRIDSIZE, BLUE);
      render.RenderShape(shapeNext, configTetris::GRIDSIZE, BLUE);



      EndDrawing();
      //事件注册
   }

}