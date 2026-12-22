#include "fps.hpp"
#include "./common/utils.hpp"
#include "./common/logger.hpp"
#include <raylib.h>
#include "map.hpp"
#include "config.hpp"
#include "render.hpp"
#include <raymath.h>
#include <chrono>
#include <algorithm>
#include <sstream>

void InitFps()
{
   Map::InitMap(Vector2{0.0f, 0.0f}, 
      configFps::MAP_WIDTH_BLOCK_COUNT, configFps::MAP_HEIGHT_BLOCK_COUNT, configFps::BLOCKSIZE);
   SetTargetFPS(60);
}

void FpsMainLoop()
{
    // map
    bool strMap[configFps::MAP_WIDTH_BLOCK_COUNT * configFps::MAP_HEIGHT_BLOCK_COUNT]
    {
        1, 1, 1, 1, 1,
        1, 0, 0, 0, 1,
        1, 0, 0, 1, 1,
        1, 0, 1, 0, 1,
        1, 0, 0, 0, 1,

        1, 0, 0, 0, 1,
        1, 0, 0, 0, 1,
        1, 1, 0, 0, 1,
        1, 0, 0, 0, 1,
        1, 1, 1, 1, 1
   };

    for(int r = 0; r < configFps::MAP_HEIGHT_BLOCK_COUNT; ++r)
    {
        for(int c = 0; c < configFps::MAP_WIDTH_BLOCK_COUNT; ++c)
        {
            int index = c + configFps::MAP_WIDTH_BLOCK_COUNT * r;
            if(strMap[index])
            {
                Map::GetInstance().SetBlockStatus(index, true);
            }
        }
    } 


    auto tBeginFPS = std::chrono::steady_clock::now();
    auto tEndFPS = std::chrono::steady_clock::now();
    
    Vector2 playerPosInMap{3.0f, 6.0f};
    float playerAngle = 0.0f;
    const float eyeStep = 0.1f; // 单位:block
    const float eyeRayDepthMax = configFps::MAP_HEIGHT_BLOCK_COUNT;




    while(!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(WHITE);

        // calculate FPS
        tEndFPS =  std::chrono::steady_clock::now();
        auto elapsedTimeMS = std::chrono::duration_cast<std::chrono::milliseconds>(tEndFPS - tBeginFPS);   //ms
        tBeginFPS = tEndFPS;
        auto FPS = 1000.0f / elapsedTimeMS.count();
        std::stringstream oss;
        oss << "fps:" << FPS << "\nPlayer=(" << playerPosInMap.x << "," << playerPosInMap.y << "), PlayerA=" << playerAngle << " rad";
        DrawText(oss.str().c_str() ,configFps::FPSPOSX,configFps::FPSPOSY, 10, BLACK);

        // eye ray direction, scan the field of vision on each pixel column, not the map
        for(float screenX = configFps::GAMEAREA_POSX; screenX < (configFps::GAMEAREA_POSX+configFps::GAMEAREA_WIDTH); ++screenX) 
        {
            float distanceEyeRay = 0.0f; // reset distance before calculate each eye ray
            bool eyeRayHitWall = false;
            float eyeRayAngle = 0.0f;

            while(!eyeRayHitWall && distanceEyeRay < eyeRayDepthMax)
            {
                // DDA, eye ray step
                distanceEyeRay += eyeStep;
                eyeRayAngle = playerAngle - 0.5 * configFps::FOVX + configFps::FOVX * (screenX / configFps::GAMEAREA_WIDTH);
                // std::cout<<"distanceEyeRay="<< distanceEyeRay <<",  eyeRayAngle="<<eyeRayAngle<<std::endl;
                Vector2 eyeRay{cosf(eyeRayAngle), sinf(eyeRayAngle)};
                Vector2 mapHitPoint;
                mapHitPoint.x = (int)(playerPosInMap.x + distanceEyeRay * eyeRay.x);
                mapHitPoint.y = (int)(playerPosInMap.y + distanceEyeRay * eyeRay.y);

                // check the end point of each eye ray
                if(mapHitPoint.x <= 0 || mapHitPoint.x >= configFps::MAP_WIDTH_BLOCK_COUNT 
                    || mapHitPoint.y <= 0 || mapHitPoint.y >= configFps::MAP_HEIGHT_BLOCK_COUNT)
                {
                    // hit map boundary
                    eyeRayHitWall = true;
                    distanceEyeRay = eyeRayDepthMax;
                }
                else
                {
                    // inside the map and check block
                    auto blockStatus = Map::GetInstance().GetBlockStatus(mapHitPoint.x + mapHitPoint.y * configFps::MAP_WIDTH_BLOCK_COUNT);
                    if(blockStatus.value())
                    {
                        // stop current eye ray step and judge that if there is a block
                        eyeRayHitWall = true;
                    }
                }
            }


            // moving control 
            float xMoveTmp = playerPosInMap.x;
            float yMoveTmp = playerPosInMap.y;
            float elapsedTimeS = elapsedTimeMS.count() / 1000.0f;
            if(IsKeyDown(KEY_W)) 
            {
                xMoveTmp = (int)(xMoveTmp - 1 * sin(playerAngle) * elapsedTimeS);  // 每帧移动量=速度*一帧时间
                yMoveTmp = (int)(yMoveTmp - 1 * cos(playerAngle) * elapsedTimeS);  
                // std::cout<<"xMoveTmp="<<xMoveTmp<<std::endl;
                // std::cout<<"yMoveTmp="<<yMoveTmp<<std::endl;
                // std::cout<<"playerA="<<playerAngle<<std::endl;
                // std::cout<<"elapsedTimeS="<<elapsedTimeS<<std::endl;
                // if(!Map::GetInstance().GetBlockStatus(xMoveTmp + yMoveTmp * configFps::MAP_WIDTH_BLOCK_COUNT))
                {
                    // not (wall collision and rollback)
                    playerPosInMap.x = xMoveTmp;
                    playerPosInMap.y = yMoveTmp;
                }
            }
            if(IsKeyDown(KEY_S)) 
            {
                xMoveTmp = (int)(xMoveTmp + 1 * sin(playerAngle) * elapsedTimeS);  // 每帧移动量=速度*一帧时间
                yMoveTmp = (int)(yMoveTmp + 1 * cos(playerAngle) * elapsedTimeS);  
                // std::cout<<"xMoveTmp="<<xMoveTmp<<std::endl;
                // std::cout<<"yMoveTmp="<<yMoveTmp<<std::endl;
                // std::cout<<"playerA="<<playerAngle<<std::endl;
                // std::cout<<"elapsedTimeS="<<elapsedTimeS<<std::endl;
                // if(!Map::GetInstance().GetBlockStatus(xMoveTmp + yMoveTmp * configFps::MAP_WIDTH_BLOCK_COUNT))
                {
                    playerPosInMap.x = xMoveTmp;
                    playerPosInMap.y = yMoveTmp;
                }
 
            }
            if(IsKeyDown(KEY_A)) 
            {
                playerAngle -= 0.1f * elapsedTimeS;  // anticlock
            //     std::cout<<"xMoveTmp="<<xMoveTmp<<std::endl;
            //     std::cout<<"yMoveTmp="<<yMoveTmp<<std::endl;
            //     std::cout<<"playerA="<<playerAngle<<std::endl;
            //     std::cout<<"elapsedTimeS="<<elapsedTimeS<<std::endl;
            }
            if(IsKeyDown(KEY_D)) 
            {
                playerAngle += 0.1f * elapsedTimeS;
            //     std::cout<<"xMoveTmp="<<xMoveTmp<<std::endl;
            //     std::cout<<"yMoveTmp="<<yMoveTmp<<std::endl;
            //     std::cout<<"playerA="<<playerAngle<<std::endl;
            //     std::cout<<"elapsedTimeS="<<elapsedTimeS<<std::endl;
            }
            int n = playerAngle / (2.0f*PI);
            playerAngle = playerAngle - n * (2.0f*PI);


            // calculate floor and ceiling
            float f = (configFps::GAMEAREA_WIDTH / 2) / tan(configFps::FOVX / 2);
            float distanceEyeRayPrjOnScreenDir = (distanceEyeRay * cos(eyeRayAngle - playerAngle));
            float ceilingPrjOnScreen = f * (configFps::HWALL_BLOCK_COUNT / distanceEyeRayPrjOnScreenDir);
            float ceilingPosY = configFps::GAMEAREA_HEIGHT / 2 - ceilingPrjOnScreen;
            float floorPosY = configFps::GAMEAREA_HEIGHT - ceilingPosY;

            // LOGGER_INFO<<"ceilingPrjOnScreen="<<ceilingPrjOnScreen;
            // LOGGER_INFO<< "ceilingPosY="<<ceilingPosY; 


            // render wall, floor and ceiling
            Color nearColor = {210, 240, 255, 255};  
            Color farColor  = {50, 110, 180, 255}; 
            float t = std::clamp(distanceEyeRay / eyeRayDepthMax, 0.0f, 1.0f);  //calculate wall color by d_ray
            unsigned char r = static_cast<unsigned char>((1 - t)*nearColor.r + t*farColor.r);
            unsigned char g = static_cast<unsigned char>((1 - t)*nearColor.g + t*farColor.g);
            unsigned char b = static_cast<unsigned char>((1 - t)*nearColor.b + t*farColor.b);
            Color colorWall{r, g, b, 255};

            for(int screenY = configFps::GAMEAREA_POSY; screenY < (configFps::GAMEAREA_POSY+configFps::GAMEAREA_HEIGHT); ++screenY)
            {
                // if(-screenY < ceilingPosY)
                if(screenY < ceilingPosY)
                {
                    // ceiling
                    DrawPixel(screenX, screenY , SKYBLUE);
                }
                // else if(-screenY > floorPosY)
                else if(screenY > floorPosY)
                {
                    // floor
                    DrawPixel(screenX, screenY , BROWN);
                }
                else 
                {
                    // wall
                    DrawPixel(screenX, screenY , GRAY);
                }
            }


            
        }


        // render map
        for(int mapRowIndex = 0; mapRowIndex < configFps::MAP_HEIGHT_BLOCK_COUNT; ++mapRowIndex)
        {
            for(int mapColIndex = 0; mapColIndex < configFps::MAP_WIDTH_BLOCK_COUNT; ++mapColIndex)
            {
                if(Map::GetInstance().GetBlockStatus(mapColIndex + mapRowIndex*configFps::MAP_WIDTH_BLOCK_COUNT))
                {
                    DrawText("#", 
                        configFps::MAP_POSX + mapColIndex * configFps::BLOCKSIZE,
                        configFps::MAP_POSY + mapRowIndex * configFps::BLOCKSIZE, 
                        10, ORANGE);
                }
            }
        }

        DrawText("P", 
            configFps::MAP_POSX + playerPosInMap.x * configFps::BLOCKSIZE, 
            configFps::MAP_POSY + playerPosInMap.y * configFps::BLOCKSIZE,
        20, RED);
        

        // RenderWalls(Map::GetInstance(), GREEN, GRAY);
        EndDrawing();
    }
}