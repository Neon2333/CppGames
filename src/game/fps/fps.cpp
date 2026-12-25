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
    // 2.5D ray_casting

    // 约定：
    // 1. map左下角对应世界坐标(0,0)，map向右向上分别为世界坐标的x和y正向，以格子左下角坐标作为格子坐标
    // 2. playerAngle为与x轴正向夹角
    // 3. camera参考点选择相机取景框中心点
    // 4. camera参考点在canvas中心
    // 5. DDA射线使用中心采样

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
    for(int r = configFps::MAP_HEIGHT_BLOCK_COUNT - 1; r >= 0 ; --r)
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


    
    Vector2 world_playerPos{3.0f, 6.0f};
    float world_playerAngle = 0.0f;  // 摄像机取景框法向量（光轴方向）
    const float map_eyeStep = 0.1f;  // 1次步进1格


    auto tBeginFPS = std::chrono::steady_clock::now();
    auto tEndFPS = std::chrono::steady_clock::now();
    while(!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(WHITE);

        // calculate FPS
        tEndFPS = std::chrono::steady_clock::now();
        auto elapsedTimeMS = std::chrono::duration_cast<std::chrono::milliseconds>(tEndFPS - tBeginFPS);   //ms
        tBeginFPS = tEndFPS;
        auto FPS = 1000.0f / elapsedTimeMS.count();
        std::stringstream oss;
        oss << "fps:" << FPS << "\nPlayer=(" << world_playerPos.x << "," 
        << world_playerPos.y << "), PlayerA=" << world_playerAngle << " rad";
        DrawText(oss.str().c_str() ,configFps::FPSPOSX,configFps::FPSPOSY, 10, BLACK);

        // // moving control 
        // float xMoveTmp = 0.0f;
        // float yMoveTmp = 0.0f;
        // float elapsedTimeS = elapsedTimeMS.count() / 1000.0f;
        // if(IsKeyDown(KEY_W)) 
        // {
        //     xMoveTmp = 1 * sin(playerAngle) * elapsedTimeS;  // 每帧移动量=速度*一帧时间
        //     yMoveTmp = 1 * cos(playerAngle) * elapsedTimeS;  
        //     int xMapBlock = static_cast<int>(playerPosInMap.x + xMoveTmp);
        //     int yMapBlock = static_cast<int>(playerPosInMap.y + yMoveTmp);
        //     // LOGGER_INFO<<"xMoveTmp="<<xMoveTmp;
        //     // LOGGER_INFO<<"yMoveTmp="<<yMoveTmp;
        //     // LOGGER_INFO<<"elapsedTimeS="<<elapsedTimeS;
        //     auto status = Map::GetInstance().GetBlockStatus(xMapBlock + yMapBlock * configFps::MAP_WIDTH_BLOCK_COUNT);
        //     if(!status.has_value())
        //         break;
        //     if(!status.value())
        //     {
        //         // not (wall collision and rollback)
        //         playerPosInMap.x += xMoveTmp;
        //         playerPosInMap.y += yMoveTmp;
        //     }
        // }
        // if(IsKeyDown(KEY_S)) 
        // {
        //     xMoveTmp = 1 * sin(playerAngle) * elapsedTimeS;  // 每帧移动量=速度*一帧时间
        //     yMoveTmp = 1 * cos(playerAngle) * elapsedTimeS;  
        //     int xMapBlock = static_cast<int>(playerPosInMap.x - xMoveTmp);
        //     int yMapBlock = static_cast<int>(playerPosInMap.y - yMoveTmp);
        //     // LOGGER_INFO<<"xMoveTmp="<<xMoveTmp;
        //     // LOGGER_INFO<<"yMoveTmp="<<yMoveTmp;
        //     // LOGGER_INFO<<"elapsedTimeS="<<elapsedTimeS;
        //     auto status = Map::GetInstance().GetBlockStatus(xMapBlock + yMapBlock * configFps::MAP_WIDTH_BLOCK_COUNT);
        //     if(!status.has_value())
        //         break;
        //     if(!status.value())
        //     {
        //         // not (wall collision and rollback)
        //         playerPosInMap.x -= xMoveTmp;
        //         playerPosInMap.y -= yMoveTmp;
        //     }
        // }
        // if(IsKeyDown(KEY_A)) 
        // {
        //     playerAngle -= 0.5f * elapsedTimeS;  // anticlock
        // }
        // if(IsKeyDown(KEY_D)) 
        // {
        //     playerAngle += 0.5f * elapsedTimeS;
        // }
        // int n = playerAngle / (2.0f*PI);
        // playerAngle = playerAngle - n * (2.0f*PI);




        // eye ray direction, scan the field of vision on each pixel column, not the map
        // for(float screenX = configFps::GAMEAREA_POSX; screenX < (configFps::GAMEAREA_POSX+configFps::GAMEAREA_WIDTH); ++screenX) 
        // {
        //     float distanceEyeRay = 0.0f; // reset distance before calculate each eye ray
        //     bool eyeRayHitWall = false;
        //     float eyeRayAngle = 0.0f;

        //     while(!eyeRayHitWall && distanceEyeRay < configFps::eyeRayDepthMax)
        //     {
        //         // DDA, eye ray step
        //         distanceEyeRay += eyeStep;
        //         eyeRayAngle = playerAngleWorld - 0.5 * configFps::FOVX + configFps::FOVX * (screenX / configFps::GAMEAREA_WIDTH);
        //         // std::cout<<"distanceEyeRay="<< distanceEyeRay <<",  eyeRayAngle="<<eyeRayAngle<<std::endl;
        //         Vector2 eyeRay{sinf(eyeRayAngle), cosf(eyeRayAngle)};
        //         Vector2 mapHitPoint;
        //         mapHitPoint.x = (int)(playerPosWorld.x + distanceEyeRay * eyeRay.x);
        //         mapHitPoint.y = (int)(playerPosWorld.y + distanceEyeRay * eyeRay.y);

        //         // check the end point of each eye ray
        //         if(mapHitPoint.x <= 0 || mapHitPoint.x >= configFps::MAP_WIDTH_BLOCK_COUNT 
        //             || mapHitPoint.y <= 0 || mapHitPoint.y >= configFps::MAP_HEIGHT_BLOCK_COUNT)
        //         {
        //             // hit map boundary
        //             eyeRayHitWall = true;
        //             distanceEyeRay = configFps::eyeRayDepthMax;
        //         }
        //         else
        //         {
        //             // inside the map and check block
        //             auto blockStatus = Map::GetInstance().GetBlockStatus(mapHitPoint.x + mapHitPoint.y * configFps::MAP_WIDTH_BLOCK_COUNT);
        //             if(blockStatus.value())
        //             {
        //                 // stop current eye ray step and judge that if there is a block
        //                 eyeRayHitWall = true;
        //             }
        //         }
        //     }

            
        //     // calculate floor and ceiling
        //     float f = (configFps::GAMEAREA_WIDTH / 2) / tan(configFps::FOVX / 2);
        //     float distanceEyeRayPrjOnScreenDir = (distanceEyeRay * cos(eyeRayAngle - playerAngleWorld));
        //     float ceilingPrjOnScreen = f * (configFps::HWALL_BLOCK_COUNT / distanceEyeRayPrjOnScreenDir);
        //     float ceilingPosY = configFps::GAMEAREA_HEIGHT / 2 - ceilingPrjOnScreen;
        //     float floorPosY = configFps::GAMEAREA_HEIGHT - ceilingPosY;

        //     // LOGGER_INFO<<"ceilingPrjOnScreen="<<ceilingPrjOnScreen;
        //     // LOGGER_INFO<< "ceilingPosY="<<ceilingPosY; 


        //     // render wall, floor and ceiling
        //     Color nearColor = {210, 240, 255, 255};  
        //     Color farColor  = {50, 110, 180, 255}; 
        //     float t = std::clamp(distanceEyeRay / configFps::eyeRayDepthMax, 0.0f, 1.0f);  //calculate wall color by d_ray
        //     unsigned char r = static_cast<unsigned char>((1 - t)*nearColor.r + t*farColor.r);
        //     unsigned char g = static_cast<unsigned char>((1 - t)*nearColor.g + t*farColor.g);
        //     unsigned char b = static_cast<unsigned char>((1 - t)*nearColor.b + t*farColor.b);
        //     Color colorWall{r, g, b, 255};

        //     for(int screenY = configFps::GAMEAREA_POSY; screenY < (configFps::GAMEAREA_POSY+configFps::GAMEAREA_HEIGHT); ++screenY)
        //     {
        //         if(screenY < ceilingPosY)
        //         {
        //             // ceiling
        //             DrawPixel(screenX, screenY , SKYBLUE);
        //         }
        //         else if(screenY > floorPosY)
        //         {
        //             // floor
        //             DrawPixel(screenX, screenY , BROWN);
        //         }
        //         else 
        //         {
        //             // wall
        //             DrawPixel(screenX, screenY , colorWall);
        //         }
        //     }
        // }



        for(int eyeRayIndex = 0; eyeRayIndex < configFps::WORLD_EYE_RAY_COUNT; ++eyeRayIndex)
        {
            float world_eyeRayAngle = 0.0f;
            float map_distanceEyeRay = 0.0f; // reset distance before calculate each eye ray
            bool isEyeRayHitWall = false;

            while(!isEyeRayHitWall && map_distanceEyeRay < configFps::WORLD_EYE_RAY_DEPTH_MAX)
            {
                // DDA, eye ray step
                map_distanceEyeRay += map_eyeStep;
                // 射线中心采样
                world_eyeRayAngle = world_playerAngle - 0.5 * configFps::WORLD_FOVX 
                                    + (eyeRayIndex + 0.5) * (configFps::WORLD_FOVX / configFps::WORLD_EYE_RAY_COUNT);
                // std::cout<<"distanceEyeRay="<< distanceEyeRay <<",  eyeRayAngle="<<eyeRayAngle<<std::endl;

                // 到map上进行射线碰撞检测
                Vector2 world_eyeRayNorm{cosf(world_eyeRayAngle), sinf(world_eyeRayAngle)};
                Vector2 map_hitPoint;
                map_hitPoint.x = (world_playerPos.x / configFps::MAP_TILESIZE + map_distanceEyeRay * world_eyeRayNorm.x); // 单位向量表示方向无量纲
                map_hitPoint.y = (world_playerPos.y / configFps::MAP_TILESIZE + map_distanceEyeRay * world_eyeRayNorm.y); 

                // check the end point of each eye ray On Map
                if(map_hitPoint.x <= 0 || map_hitPoint.x >= configFps::MAP_WIDTH_BLOCK_COUNT 
                    || map_hitPoint.y <= 0 || map_hitPoint.y >= configFps::MAP_HEIGHT_BLOCK_COUNT)
                {
                    // hit map boundary
                    isEyeRayHitWall = true;
                }
                else
                {
                    // inside the map and query
                    int map_tileX = std::floor(map_hitPoint.x);  // 约定了map上tile坐标为左下角
                    int map_tileY = std::floor(map_hitPoint.y);
                    int map_tileIndex = map_tileX + configFps::MAP_WIDTH_BLOCK_COUNT * map_tileY;
                    auto isTileBlock = Map::GetInstance().GetBlockStatus(map_tileIndex); // query the tile on map
                    if(isTileBlock.value())
                    {
                        // stop current eye ray step and judge that if there is a block
                        isEyeRayHitWall = true;
                    }
                }
            }

            // 射线和墙产生碰撞表示已经进入墙体内部，需后退一个eyeStep
            map_distanceEyeRay -= map_eyeStep;


            // calculate floor and ceiling
            float world_f = (configFps::CAMERA_WIDTH / 2) / tan(configFps::WORLD_FOVX / 2);
            float world_distanceEyeRay = configFps::MAP_TILESIZE * map_distanceEyeRay;
            float world_distanceEyeRayPrjOnPlayerDir = (world_distanceEyeRay * cos(world_eyeRayAngle - world_playerAngle));  // 消鱼眼
            float world_ceilingPrjOnCamera = world_f * (configFps::WORLD_HALFWALL / world_distanceEyeRayPrjOnPlayerDir);
            float camera_ceilingPosY = configFps::CAMERA_HEIGHT / 2 - world_ceilingPrjOnCamera;
            float camera_floorPosY = configFps::CAMERA_HEIGHT - camera_ceilingPosY;

            // LOGGER_INFO<<"ceilingPrjOnScreen="<<ceilingPrjOnScreen;
            // LOGGER_INFO<< "ceilingPosY="<<ceilingPosY; 

            // render wall, floor and ceiling
            Color nearColor = {210, 240, 255, 255};  
            Color farColor  = {50, 110, 180, 255}; 
            float t = std::clamp(world_distanceEyeRay / configFps::WORLD_EYE_RAY_DEPTH_MAX, 0.0f, 1.0f);  //calculate wall color by d_ray
            unsigned char r = static_cast<unsigned char>((1 - t)*nearColor.r + t*farColor.r);
            unsigned char g = static_cast<unsigned char>((1 - t)*nearColor.g + t*farColor.g);
            unsigned char b = static_cast<unsigned char>((1 - t)*nearColor.b + t*farColor.b);
            Color colorWall{r, g, b, 255};

            
            // 相机坐标到画布坐标
            float camera_ceilingPosX = eyeRayIndex * configFps::CANVAS_WIDTH;
            Vector2 canvas_ceilingPos = Camera2Canvas(Vector2{camera_ceilingPosX,camera_ceilingPosY}, 
                                                    Vector2{configFps::CANVAS_CENTERX,configFps::CANVAS_CENTERY},
                                                    configFps::CAMERA_ZOOM);
            float camera_floorPosX = camera_ceilingPosX;
            Vector2 canvas_floorPos = Camera2Canvas(Vector2{camera_floorPosX,camera_floorPosY}, 
                                                    Vector2{configFps::CANVAS_CENTERX,configFps::CANVAS_CENTERY},
                                                    configFps::CAMERA_ZOOM);


            // 画布坐标到屏幕坐标，屏幕y轴正向向下，和画布y轴相反，且有偏移
            Vector2 screen_ceilingPos = Canvas2Screen(canvas_ceilingPos, 
                                                    Vector2{configFps::CANVAS_POSX,configFps::CANVAS_POSY},
                                                    configFps::CANVAS_HEIGHT, true);

            Vector2 screen_floorPos = Canvas2Screen(canvas_floorPos, 
                                                    Vector2{configFps::CANVAS_POSX,configFps::CANVAS_POSY},
                                                    configFps::CANVAS_HEIGHT, true);


            // 该射线在屏幕上投影的x坐标
            int screenX = configFps::CANVAS_POSX + eyeRayIndex;
            int screen_ceiling_floor_posX = screen_ceilingPos.x;
            float screen_ceilingPosY = screen_ceilingPos.y;
            float screen_floorPosY = screen_floorPos.y;
            for(int screenY = 0; screenY < configMain::WINDOW_HEIGHT; ++screenY)
            {
                if(screenY < screen_ceilingPosY)
                {
                    // ceiling
                    DrawPixel(screen_ceiling_floor_posX, screenY , SKYBLUE);
                }
                else if(screenY > screen_floorPosY)
                {
                    // floor
                    DrawPixel(screen_ceiling_floor_posX, screenY , BROWN);
                }
                else 
                {
                    // wall
                    DrawPixel(screen_ceiling_floor_posX, screenY , colorWall);
                }
            }

            LOGGER_INFO << "screen_ceiling_floor_posX = " << screen_ceiling_floor_posX << ", screenX = " << screenX;
        }








        // render map 
        for(int mapRowIndex = 0; mapRowIndex < configFps::MAP_HEIGHT_BLOCK_COUNT; ++mapRowIndex)
        {
            for(int mapColIndex = 0; mapColIndex < configFps::MAP_WIDTH_BLOCK_COUNT; ++mapColIndex)
            {
                int index = mapColIndex + mapRowIndex*configFps::MAP_WIDTH_BLOCK_COUNT;
                if(Map::GetInstance().GetBlockStatus(index).value())
                {
                    DrawText("#", 
                        configFps::MAP_POSX + mapColIndex * configFps::BLOCKSIZE,
                        configFps::MAP_POSY + mapRowIndex * configFps::BLOCKSIZE, 
                        10, ORANGE);
                }
            }
        }


        // DrawText("P", 
        //     configFps::MAP_POSX + playerPosInMap.x * configFps::BLOCKSIZE, 
        //     configFps::MAP_POSY + playerPosInMap.y * configFps::BLOCKSIZE,
        // 20, RED);

        // render player
        const float w = 10.0f;
        Vector2 vertexCenter{configFps::MAP_POSX + world_playerPos.x * configFps::BLOCKSIZE, configFps::MAP_POSY + world_playerPos.y * configFps::BLOCKSIZE};
        float s = sinf(world_playerAngle);
        float c = cosf(world_playerAngle);
        float k = 2.0f + sqrtf(3.0f);   // tan(75°)

        float ax =  w * k / 3.0f * s;
        float ay =  w * k / 3.0f * c;

        float bx = -w * k / 6.0f * s + w * 0.5f * c;
        float by = -w * k / 6.0f * c - w * 0.5f * s;

        float cx = -w * k / 6.0f * s - w * 0.5f * c;
        float cy = -w * k / 6.0f * c + w * 0.5f * s;

        Vector2 vertex1{ vertexCenter.x + ax, vertexCenter.y + ay };
        Vector2 vertex2{ vertexCenter.x + bx, vertexCenter.y + by };
        Vector2 vertex3{ vertexCenter.x + cx, vertexCenter.y + cy };

        DrawTriangle(vertex1, vertex2, vertex3, ORANGE);

        

        // RenderWalls(Map::GetInstance(), GREEN, GRAY);
        EndDrawing();
    }




}