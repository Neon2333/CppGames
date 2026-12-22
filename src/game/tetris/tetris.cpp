#include "tetris.hpp"
#include <raylib.h>
#include <assert.h>
#include <iostream>
// #include "../../config.hpp"
#include "config.hpp"
#include "assets.hpp"
#include "grid.hpp"
#include "render.hpp"
#include "./common/utils.hpp"
#include <chrono>

std::unordered_map<KeyboardKey,int> Dir 
{
    {KEY_W,0},
    {KEY_A,1},
    {KEY_D,2},
    {KEY_S,3},
};

enum class GameState
{
   Running = 0,
   Pause,
   GameOver
};


void InitTetris()
{
   Grid::InitGrid(Vector2{configTetris::GAMEAREA_POSX,configTetris::GAMEAREA_POSY}, 
      configTetris::GAMEAREA_HEIGHT_GRID_COUNT, configTetris::GAMEAREA_WIDTH_GRID_COUNT, configTetris::GRIDSIZE);

   SetTargetFPS(configTetris::FPS);
   // InitWindow(configTetris::WINDOW_WIDTH, configTetris::WINDOW_HEIGHT, "CppGames");
}

void TetrisMainLoop()
{
   int score = 0;
   GameState gameState = GameState::Running;
   Render render;

   // first shape
   Vector2 startPos{configTetris::STARTPOSX, configTetris::STARTPOSY};
   Vector2 posTmp=startPos;
   Shape::ShapeType shapeType = (Shape::ShapeType)GenerateRandom(0,4);
   Shape shape{Grid::GetInstance(), startPos, shapeType};
   float dropVelocity = configTetris::dropVelocity; 

   // next shape
   Vector2 nextShapePos{configTetris::NEXTSHAPEPOSX, configTetris::NEXTSHAPEPOSY};
   Shape::ShapeType nextShapeType = (Shape::ShapeType)GenerateRandom(0,4);
   Shape shapeNext{Grid::GetInstance(), nextShapePos, nextShapeType};

   shape.RegisterResetCallback([&score, &gameState,&shape, &shapeNext, &nextShapeType, &dropVelocity]{
      // 游戏结束判断
      if(Grid::GetInstance().TouchTop())
         gameState = GameState::GameOver;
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
         switch(rowIndexs.value().size())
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

   auto tBeginFPS = std::chrono::steady_clock::now();
   auto tEndFPS = std::chrono::steady_clock::now();
   while(!WindowShouldClose())
   {
      BeginDrawing();
      ClearBackground(WHITE); 

      // UI
      // DrawFPS(configTetris::FPSPOSX, configTetris::FPSPOSY);
      tEndFPS =  std::chrono::steady_clock::now();
      auto elapsedTime = std::chrono::duration_cast<std::chrono::milliseconds>(tEndFPS - tBeginFPS);
      tBeginFPS = tEndFPS;
      auto FPS = 1000.0f / elapsedTime.count();
      DrawText(std::string("fps: ").append(std::to_string(FPS)).c_str() ,configTetris::FPSPOSX,configTetris::FPSPOSY, 10, BLACK);


      DrawRectangleLines(configTetris::NEXTSHAPEPOSX-100, configTetris::NEXTSHAPEPOSY-50, 300, 250, PURPLE);
      DrawText("Next: ", configTetris::NEXTSHAPEPOSX-80, configTetris::NEXTSHAPEPOSY+10, 20, BLACK);        
      DrawText("Score: ", configTetris::SCOREPOSX-110, configTetris::SCOREPOSY+10, 20, BLACK);        
      DrawText(std::to_string(score).c_str(), configTetris::SCOREPOSX, configTetris::SCOREPOSY, 40, RED);        
      render.RenderGrid(Grid::GetInstance(), GREEN, ORANGE);

      // 退出游戏quit
      if(IsKeyPressed(KEY_Q))
      {
         break; 
      }

      // 游戏结束
      if(gameState==GameState::GameOver)
      {
         DrawText("GAME OVER..", configTetris::GAMEOVERPOSX ,configTetris::GAMEOVERPOSY, 40, RED);
         EndDrawing();
         continue;
      }
      
      // 游戏暂停
      if(IsKeyPressed(KEY_P))
      {
         if(gameState == GameState::Running)
         {
            gameState=GameState::Pause;
         }
         else if(gameState == GameState::Pause)
         {
            gameState=GameState::Running;
         }
      }
      
      // 游戏进行
      if(gameState==GameState::Running)
      {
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
               shape.TryStep(Grid::GetInstance(), 0);
               posTmp.x=0.0f;
            }
         }
         else if(IsKeyDown((int)KEY_D))
         {
            posTmp.x+=configTetris::DELTA*configTetris::moveVelocity;
            if(posTmp.x>=configTetris::GRIDSIZE)
            {
               shape.TryStep(Grid::GetInstance(), 1);
               posTmp.x=0.0f;
            }
         }

         posTmp.y+=configTetris::DELTA*dropVelocity;
         if(posTmp.y>=configTetris::GRIDSIZE)
         {
            shape.TryStep(Grid::GetInstance(), 2);
            posTmp.y=0.0f;
         }
      }
      else if(gameState==GameState::Pause)
      {
         DrawText("Pause..", configTetris::GAMESTATEPOSX ,configTetris::GAMESTATEPOSY, 40, RED);
      }
      


      /*
      *  render
      */

      Color shapeColor;
      switch(shape.GetType())
      {
      case Shape::ShapeType::L:
         shapeColor =  BLUE;
         break;
      case Shape::ShapeType::I:
         shapeColor =  GREEN;
         break;
      case Shape::ShapeType::O:
         shapeColor =  BROWN;
         break;
      case Shape::ShapeType::T:
         shapeColor =  PINK;
         break;
      case Shape::ShapeType::Z:
         shapeColor =  YELLOW;
         break;
      default:
         Assert(false,"wrong shape..");
      }
      render.RenderShape(shape, configTetris::GRIDSIZE, shapeColor);

      Color nextShapeColor;
      switch(shapeNext.GetType())
      {
      case Shape::ShapeType::L:
         nextShapeColor=  RED;
         break;
      case Shape::ShapeType::I:
         nextShapeColor=  GREEN;
         break;
      case Shape::ShapeType::O:
         nextShapeColor=  DARKBLUE;
         break;
      case Shape::ShapeType::T:
         nextShapeColor=  YELLOW;
         break;
      case Shape::ShapeType::Z:
         nextShapeColor=  DARKGREEN;
         break;
      default:
         Assert(false,"wrong shape..");
      }
      render.RenderShape(shapeNext, configTetris::GRIDSIZE, nextShapeColor);

      EndDrawing();
   }

}