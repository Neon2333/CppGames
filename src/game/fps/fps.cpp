#include "fps.hpp"
#include "./common/utils.hpp"
#include "./common/logger.hpp"
#include <raylib.h>
#include "map.hpp"
#include "config.hpp"
#include <raymath.h>
#include <chrono>
#include <algorithm>
#include <sstream>
#include "cordinateSpaceTransform.hpp"

void RenderMapOnScreen(const Vector2& canvas_mapOriginPos)
{
    const Vector2 canvasOriginScreen
    {
        configFps::SCREEN_CANVAS_ORIGIN_POSX,
        configFps::SCREEN_CANVAS_ORIGIN_POSY 
    };
    Vector2 screen_mapOriginPos = Canvas2Screen(canvas_mapOriginPos, canvasOriginScreen);
    //以mapOrigin向上为mapRowIndex增加方向
    for(int mapRowIndex = 0; mapRowIndex < configFps::MAP_HEIGHT_BLOCK_COUNT; ++mapRowIndex)
    {
        for(int mapColIndex = 0; mapColIndex < configFps::MAP_WIDTH_BLOCK_COUNT; ++mapColIndex)
        {
            int map_tileIndex = mapColIndex + mapRowIndex * configFps::MAP_WIDTH_BLOCK_COUNT;//从原点开始数的index
            float map_tileX = mapColIndex * configFps::BLOCKSIZE;
            float map_tileY = mapRowIndex * configFps::BLOCKSIZE;
            if(Map::GetInstance().GetTileStatus(map_tileIndex).value())
            {
                Vector2 screen_tilePos
                {
                    screen_mapOriginPos.x + map_tileX,
                    screen_mapOriginPos.y - map_tileY
                };

                DrawRectangleLines(
                    static_cast<int>(screen_tilePos.x),
                    static_cast<int>(screen_tilePos.y) - configFps::BLOCKSIZE,
                    configFps::BLOCKSIZE,
                    configFps::BLOCKSIZE,
                    BLACK
                );
            }
        }
    }
}

void RenderPlayerOnScreen(const Vector2& world_playerPos, float world_playerAngle, Vector2 canvas_mapOriginPos)
{
    const Vector2 canvasOriginScreen
    {
        configFps::SCREEN_CANVAS_ORIGIN_POSX,
        configFps::SCREEN_CANVAS_ORIGIN_POSY 
    };
    const float w = 10.0f;
    // 在map上的坐标
    Vector2 map_vertexCenter
    {
        (world_playerPos.x / configFps::MAP_TILESIZE) * configFps::BLOCKSIZE,
        (world_playerPos.y / configFps::MAP_TILESIZE) * configFps::BLOCKSIZE
    };
    // 在canvas上的坐标
    Vector2 canvas_vertexCenter
    {
        map_vertexCenter.x + canvas_mapOriginPos.x,
        map_vertexCenter.y + canvas_mapOriginPos.y
    };

    float s = sinf(world_playerAngle);
    float c = cosf(world_playerAngle);
    float k = 2.0f + sqrtf(3.0f);   // tan(75°)

    float ax =  w * k / 3.0f * c;
    float ay =  w * k / 3.0f * s;

    float bx = -w * k / 6.0f * c + w * 0.5f * s;
    float by = -w * k / 6.0f * s - w * 0.5f * c;

    float cx = -w * k / 6.0f * c - w * 0.5f * s;
    float cy = -w * k / 6.0f * s + w * 0.5f * c;

    Vector2 screen_vertexCenter = Canvas2Screen(canvas_vertexCenter, canvasOriginScreen);
    Vector2 screen_vertex1 = Canvas2Screen(Vector2{canvas_vertexCenter.x + ax, canvas_vertexCenter.y + ay}, canvasOriginScreen);
    Vector2 screen_vertex2 = Canvas2Screen(Vector2{canvas_vertexCenter.x + bx, canvas_vertexCenter.y + by}, canvasOriginScreen);
    Vector2 screen_vertex3 = Canvas2Screen(Vector2{canvas_vertexCenter.x + cx, canvas_vertexCenter.y + cy}, canvasOriginScreen);
    DrawCircle(screen_vertexCenter.x, screen_vertexCenter.y, 2, BLACK);
    DrawTriangle(screen_vertex1, screen_vertex3, screen_vertex2, ORANGE);
}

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
    // 2. playerAngle为与x轴正向夹角，逆时针为正（角度增大）
    // 3. camera参考点在canvas中心
    // 4. DDA射线使用中心采样

    // init map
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
    // 按照相对于原点的index作为数组的index，从strMap的最后一行开始存
    for(int r = configFps::MAP_HEIGHT_BLOCK_COUNT - 1; r >= 0 ; --r)
    {
        for(int c = 0; c < configFps::MAP_WIDTH_BLOCK_COUNT; ++c)
        {
            int index = c + configFps::MAP_WIDTH_BLOCK_COUNT * r;
            if(strMap[index])
            {
                Map::GetInstance().SetTileStatus(index, true);
            }
        }
    } 


    
    Vector2 world_playerPos
    {
        configFps::MAP_PLAYERPOSX_INIT * configFps::MAP_TILESIZE, 
        configFps::MAP_PLAYERPOSY_INIT * configFps::MAP_TILESIZE, 
    };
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
        DrawText(oss.str().c_str() ,configFps::SCREEN_FPSPOSX,configFps::SCREEN_FPSPOSY, 10, BLACK);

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



        // moving control 
        float world_xMoveTmp = 0.0f;
        float world_yMoveTmp = 0.0f;
        float elapsedTimeS = elapsedTimeMS.count() / 1000.0f;

        if(IsKeyDown(KEY_W))    //前进
        {
            world_xMoveTmp = configFps::WORLD_PLAYER_VELOCITY * cos(world_playerAngle) * elapsedTimeS;  // 每帧移动量=速度*一帧时间
            world_yMoveTmp = configFps::WORLD_PLAYER_VELOCITY * sin(world_playerAngle) * elapsedTimeS;  
            // LOGGER_INFO<<"world_xMoveTmp="<<world_xMoveTmp;
            // LOGGER_INFO<<"world_yMoveTmp="<<world_yMoveTmp;
            // LOGGER_INFO<<"elapsedTimeS="<<elapsedTimeS;
        }
        if(IsKeyDown(KEY_S))    //后退
        {
            world_xMoveTmp = -configFps::WORLD_PLAYER_VELOCITY * cos(world_playerAngle) * elapsedTimeS;  // 每帧移动量=速度*一帧时间
            world_yMoveTmp = -configFps::WORLD_PLAYER_VELOCITY * sin(world_playerAngle) * elapsedTimeS;
        }
        int map_x = std::floor((world_playerPos.x + world_xMoveTmp) / configFps::MAP_TILESIZE);
        int map_y = std::floor((world_playerPos.y + world_yMoveTmp) / configFps::MAP_TILESIZE);
        // int tileIndex = map_x + (configFps::MAP_HEIGHT_BLOCK_COUNT - 1 -map_y) * configFps::MAP_WIDTH_BLOCK_COUNT;
        int map_tileIndex = map_x + map_y * configFps::MAP_WIDTH_BLOCK_COUNT;
        auto status = Map::GetInstance().GetTileStatus(map_tileIndex);
        if(!status.has_value())
            break;
        if(!status.value())
        {
            // not (wall collision and rollback)
            world_playerPos.x += world_xMoveTmp;
            world_playerPos.y += world_yMoveTmp;
        }

        float angularVelocity = 0; 
        if(IsKeyDown(KEY_A))    // 逆时针转
        {
            angularVelocity = configFps::WORLD_PLAYER_ANGULAR_VELOCITY;
        }
        if(IsKeyDown(KEY_D))    //顺时针转 
        {
            angularVelocity = -configFps::WORLD_PLAYER_ANGULAR_VELOCITY;
        }
        world_playerAngle += angularVelocity * elapsedTimeS;
        int n = world_playerAngle / (2.0f*PI);
        world_playerAngle = world_playerAngle - n * (2.0f*PI);



        //逆时针为角度增大方向，所以左边界为大角度右边界为小角度。随着视线从左向右扫过，视线的夹角是逐渐减小的
        float eyeRayAngleLeftBoundary = world_playerAngle + 0.5 * configFps::WORLD_FOVX;    
        const Vector2 canvasOriginScreen
        {
            configFps::SCREEN_CANVAS_ORIGIN_POSX,
            configFps::SCREEN_CANVAS_ORIGIN_POSY 
        };
        for(int eyeRayIndex = 0; eyeRayIndex < configFps::WORLD_EYE_RAY_COUNT; ++eyeRayIndex)
        {
            float world_eyeRayAngle = 0.0f;
            float map_distanceEyeRay = 0.0f; // reset distance before calculate each eye ray
            bool isEyeRayHitWall = false;

            while(!isEyeRayHitWall && map_distanceEyeRay < configFps::WORLD_EYE_RAY_DEPTH_MAX)
            {
                // DDA, 视线射线步进 
                map_distanceEyeRay += map_eyeStep;
                // 射线中心采样
                world_eyeRayAngle = eyeRayAngleLeftBoundary 
                                    - (eyeRayIndex + 0.5) * (configFps::WORLD_FOVX / configFps::WORLD_EYE_RAY_COUNT);
                Vector2 world_eyeRayNorm{cosf(world_eyeRayAngle), sinf(world_eyeRayAngle)};

                // 到map上进行射线碰撞检测
                Vector2 map_hitPoint;
                map_hitPoint.x = (world_playerPos.x / configFps::MAP_TILESIZE + map_distanceEyeRay * world_eyeRayNorm.x); // 单位向量表示方向无量纲
                map_hitPoint.y = (world_playerPos.y / configFps::MAP_TILESIZE + map_distanceEyeRay * world_eyeRayNorm.y); 

                // 检查每一条射线的碰撞点是否在map内部
                if(map_hitPoint.x <= 0 || map_hitPoint.x >= configFps::MAP_WIDTH_BLOCK_COUNT 
                    || map_hitPoint.y <= 0 || map_hitPoint.y >= configFps::MAP_HEIGHT_BLOCK_COUNT)
                {
                    // 不在map内部，碰到了map边界
                    isEyeRayHitWall = true;
                }
                else
                {
                    // 在map内部，查询tile状态
                    int map_tileX = std::floor(map_hitPoint.x);  // 约定了map上tile坐标为左下角点坐标
                    int map_tileY = std::floor(map_hitPoint.y);
                    int map_tileIndex = map_tileX + map_tileY * configFps::MAP_WIDTH_BLOCK_COUNT;

                    auto isTileBlock = Map::GetInstance().GetTileStatus(map_tileIndex); // query the tile on map
                    if(isTileBlock.value())
                    {
                        isEyeRayHitWall = true;
                    }
                }
            }

            // 射线和墙产生碰撞表示已经进入墙体内部，需后退一个eyeStep
            map_distanceEyeRay -= map_eyeStep;


            // calculate floor and ceiling
            float world_f = (configFps::WORLD_CAMERA_WIDTH / 2) / tan(configFps::WORLD_FOVX / 2);
            float world_distanceEyeRay = configFps::MAP_TILESIZE * map_distanceEyeRay;
            float world_distanceEyeRayPrjOnPlayerDir = (world_distanceEyeRay * cos(world_eyeRayAngle - world_playerAngle));  // 消鱼眼
            float world_ceilingPrjOnCamera = world_f * (configFps::WORLD_HALFWALL / world_distanceEyeRayPrjOnPlayerDir);
            // 投影在画布上的不是天花板在画布上的坐标，而是相对于画布中心点/眼睛的偏移量
            float canvas_ceilingPosY = world_ceilingPrjOnCamera + configFps::SCREEN_CANVAS_HEIGHT / 2;
            float canvas_floorPosY = configFps::SCREEN_CANVAS_HEIGHT / 2 - world_ceilingPrjOnCamera; 

            // LOGGER_INFO<<"ceilingPrjOnScreen="<<ceilingPrjOnScreen;
            // LOGGER_INFO<< "ceilingPosY="<<ceilingPosY; 

            // render wall, floor and ceiling
            Color nearColor = {205, 100, 75, 255};  
            Color farColor  = {85, 38, 32, 255}; 
            float t = std::clamp(world_distanceEyeRay / configFps::WORLD_EYE_RAY_DEPTH_MAX, 0.0f, 1.0f);  //calculate wall color by d_ray
            unsigned char r = static_cast<unsigned char>((1 - t)*nearColor.r + t*farColor.r);
            unsigned char g = static_cast<unsigned char>((1 - t)*nearColor.g + t*farColor.g);
            unsigned char b = static_cast<unsigned char>((1 - t)*nearColor.b + t*farColor.b);
            Color colorWall{r, g, b, 255};

            
            // ceiling和floor的画布坐标到屏幕坐标
            Vector2 canvas_ceilingPos
            {
                configFps::SCREEN_CANVAS_WIDTH * (1.0f * eyeRayIndex / configFps::WORLD_EYE_RAY_COUNT), 
                canvas_ceilingPosY
            };
            Vector2 canvas_floorPos
            {
                //同一条射线（扇形面）与画布的两个交点的x坐标相同
                configFps::SCREEN_CANVAS_WIDTH * (1.0f * eyeRayIndex / configFps::WORLD_EYE_RAY_COUNT), 
                canvas_floorPosY
            };
            Vector2 screen_ceilingPos = Canvas2Screen(canvas_ceilingPos, canvasOriginScreen);
            Vector2 screen_floorPos = Canvas2Screen(canvas_floorPos, canvasOriginScreen);


            // 该射线在屏幕上投影的x坐标
            // float screenX = configFps::CANVAS_POSX + (eyeRayIndex / configFps::WORLD_EYE_RAY_COUNT) * configFps::CANVAS_WIDTH;
            for(int screenY = configFps::SCREEN_CANVAS_ORIGIN_POSY; screenY >= configFps::SCREEN_CANVAS_ORIGIN_POSY - configFps::SCREEN_CANVAS_HEIGHT; --screenY)
            {
                if(screenY < screen_ceilingPos.y)
                {
                    // ceiling
                    DrawPixel(screen_ceilingPos.x, screenY, SKYBLUE);
                }
                else if(screenY > screen_floorPos.y)
                {
                    // floor
                    DrawPixel(screen_floorPos.x, screenY, BROWN);
                }
                else 
                {
                    // wall
                    DrawPixel(screen_floorPos.x, screenY, colorWall);
                }
            }

        }


        // render map on canvas 
        RenderMapOnScreen(Vector2{configFps::CANVAS_MAP_ORIGIN_POSX, configFps::CANVAS_MAP_ORIGIN_POSY});
        // render player
        RenderPlayerOnScreen(world_playerPos, world_playerAngle, Vector2{configFps::CANVAS_MAP_ORIGIN_POSX, configFps::CANVAS_MAP_ORIGIN_POSY});

        EndDrawing();
    }




}