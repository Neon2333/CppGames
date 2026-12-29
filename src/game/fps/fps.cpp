#include "fps.hpp"
#include "utils.hpp"
#include "logger.hpp"
#include <raylib.h>
#include "map.hpp"
#include "config.hpp"
#include <raymath.h>
#include <chrono>
#include <algorithm>
#include "cordinateSpaceTransform.hpp"
#include "render.hpp"
#include <execution>

namespace
{
    Vector2 world_playerPos
    {
        configFps::MAP_PLAYERPOSX_INIT * configFps::MAP_TILESIZE, 
        configFps::MAP_PLAYERPOSY_INIT * configFps::MAP_TILESIZE, 
    };
    float world_playerAngle = configFps::WORLD_PLAYER_ANGLE_INIT;  // 摄像机取景框法向量（光轴方向）
}

void InitFps()
{
    // init map
    bool strMap[configFps::MAP_WIDTH_BLOCK_COUNT * configFps::MAP_HEIGHT_BLOCK_COUNT]
    {
        // 1, 1, 1, 1, 1,
        // 1, 0, 0, 0, 1,
        // 1, 0, 0, 1, 1,
        // 1, 0, 1, 0, 1,
        // 1, 0, 0, 0, 1,

        // 1, 0, 0, 0, 1,
        // 1, 0, 0, 0, 1,
        // 1, 1, 0, 0, 1,
        // 1, 0, 0, 0, 1,
        // 1, 1, 1, 1, 1
        1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
        1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
        1,1,1,1,1,1,1,1,1,1,1,1,1,0,1,
        1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
        1,0,1,1,1,1,1,1,1,1,1,1,1,1,1,
        1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
        1,1,1,1,1,1,1,1,1,1,1,1,1,0,1,
        1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
        1,0,1,1,1,1,1,1,1,1,1,1,1,1,1,
        1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
        1,1,1,1,1,1,1,1,1,1,1,1,1,0,1,
        1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
        1,0,1,1,1,1,1,1,1,1,1,1,1,1,1,
        1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
        1,1,1,1,1,1,1,1,1,1,1,1,1,1,1
    };

    Map::InitMap(Vector2{-1.0f, -1.0f}, // pos不用
        configFps::MAP_HEIGHT_BLOCK_COUNT, configFps::MAP_WIDTH_BLOCK_COUNT, strMap, configFps::MAP_TILESIZE);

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

    
    const float map_eyeStep = 0.1f;  // 1次步进0.1格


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
        RenderRunningInfo(FPS, world_playerPos, world_playerAngle);


        /**
         * moving control
         */
        // 每帧移动量=速度*一帧时间
        float elapsedTimeS = elapsedTimeMS.count() / 1000.0f;
        Vector2 world_playerMoveTmp{0.0f,0.0f};

        if(IsKeyDown(KEY_W))    //前进
        {
            world_playerMoveTmp = 
            {
                configFps::WORLD_PLAYER_VELOCITY * cos(world_playerAngle) * elapsedTimeS,
                configFps::WORLD_PLAYER_VELOCITY * sin(world_playerAngle) * elapsedTimeS
            };
        }
        if(IsKeyDown(KEY_S))    //后退
        {
            world_playerMoveTmp = 
            {
                -configFps::WORLD_PLAYER_VELOCITY * cos(world_playerAngle) * elapsedTimeS,
                -configFps::WORLD_PLAYER_VELOCITY * sin(world_playerAngle) * elapsedTimeS
            };
        }
        // Vector2 map_playerPos = World2Map(Vector2Add(world_playerPos, world_playerMoveTmp), configFps::MAP_TILESIZE);
        // int map_tileIndex = map_playerPos.x + map_playerPos.y * configFps::MAP_WIDTH_BLOCK_COUNT;
        int map_tileIndex = Map::GetInstance().GetTileIndex(
            World2Map(Vector2Add(world_playerPos, world_playerMoveTmp), configFps::MAP_TILESIZE)).value();
        auto status = Map::GetInstance().GetTileStatus(map_tileIndex);
        if(!status.has_value())
            break;
        if(!status.value())
        {
            world_playerPos = Vector2Add(world_playerPos, world_playerMoveTmp);
        }

        float angularVelocity = 0.0f;
        if(IsKeyDown(KEY_A))    // 逆时针转
        {
            angularVelocity = configFps::WORLD_PLAYER_ANGULAR_VELOCITY; 
        }
        if(IsKeyDown(KEY_D))    //顺时针转 
        {
            angularVelocity = -configFps::WORLD_PLAYER_ANGULAR_VELOCITY; 
        }
        world_playerAngle += angularVelocity * elapsedTimeS;
        int n = world_playerAngle / (2.0f*PI); // 限制在[-pi,pi]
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
            bool isEyeRayHitWallDividingLine = false;   // 射线是否射中墙壁方块分隔线

            while(!isEyeRayHitWall && map_distanceEyeRay < configFps::WORLD_EYE_RAY_DEPTH_MAX)
            {
                // DDA, 视线射线步进 
                map_distanceEyeRay += map_eyeStep;
                // 射线中心采样
                world_eyeRayAngle = eyeRayAngleLeftBoundary 
                                    - (eyeRayIndex + 0.5) * (configFps::WORLD_FOVX / configFps::WORLD_EYE_RAY_COUNT);
                Vector2 world_eyeRayNorm{cosf(world_eyeRayAngle), sinf(world_eyeRayAngle)};

                // 到map上进行射线碰撞检测
                // map_hitPoint.x = (world_playerPos.x / configFps::MAP_TILESIZE + map_distanceEyeRay * world_eyeRayNorm.x); // 单位向量表示方向无量纲
                // map_hitPoint.y = (world_playerPos.y / configFps::MAP_TILESIZE + map_distanceEyeRay * world_eyeRayNorm.y); 
                Vector2 map_hitPoint = Vector2Add(
                    World2Map(world_playerPos, configFps::MAP_TILESIZE),
                    Vector2Scale(world_eyeRayNorm, map_distanceEyeRay));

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
                    // int map_tileX = std::floor(map_hitPoint.x);  // 约定了map上tile坐标为左下角点坐标
                    // int map_tileY = std::floor(map_hitPoint.y);
                    // int map_tileIndex = map_tileX + map_tileY * configFps::MAP_WIDTH_BLOCK_COUNT;
                    int map_tileIndex = Map::GetInstance().GetTileIndex(map_hitPoint).value();
                    auto isTileBlock = Map::GetInstance().GetTileStatus(map_tileIndex);
                    if(isTileBlock.value())
                    {
                        // 碰撞到map内某个墙壁
                        isEyeRayHitWall = true;
                        // 判断该射线是否正中墙壁分隔线
                        std::vector<std::pair<float,float>> world_tileVertexPlayerVec;    
                        world_tileVertexPlayerVec.reserve(4);
                        auto tileXY = Map::GetInstance().GetTileIndexXY(map_hitPoint).value();
                        for(int map_vertexX = tileXY.first; map_vertexX <= tileXY.first + 1; ++map_vertexX)
                        {
                            for(int map_vertexY = tileXY.second; map_vertexY <= tileXY.second + 1; ++map_vertexY)
                            {
                                Vector2 world_tileVertex{map_vertexX * configFps::MAP_TILESIZE, map_vertexY * configFps::MAP_TILESIZE};
                                Vector2 world_vertexPlayerVec = Vector2Subtract(world_tileVertex, world_playerPos);
                                float world_distanceTileVertexPlayer = Vector2Length(world_vertexPlayerVec);
                                float world_tileVertexPlayerEyeRayAngle = Vector2DotProduct(Vector2Normalize(world_vertexPlayerVec),world_eyeRayNorm);
                                world_tileVertexPlayerVec.push_back({world_distanceTileVertexPlayer, world_tileVertexPlayerEyeRayAngle});
                            }
                        }
                        std::sort(std::execution::par, world_tileVertexPlayerVec.begin(), world_tileVertexPlayerVec.end(), [](std::pair<float,float> val1, std::pair<float,float> val2){
                            return val1.first < val2.first;
                        });
                        // tile上距离player最近的两个点
                        if(1.0f - world_tileVertexPlayerVec.at(0).second < configFps::WALL_DIVIDING_LINE_ANGLE_THRESHOLD)
                            isEyeRayHitWallDividingLine = true;
                        if(1.0f - world_tileVertexPlayerVec.at(1).second < configFps::WALL_DIVIDING_LINE_ANGLE_THRESHOLD)
                            isEyeRayHitWallDividingLine = true;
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


            // render wall, floor and ceiling
            Color nearColor = {205, 100, 75, 255};  
            Color farColor  = {85, 38, 32, 255}; 
            float t = std::clamp(world_distanceEyeRay / configFps::WORLD_EYE_RAY_DEPTH_MAX, 0.0f, 1.0f);  //calculate wall color by d_ray
            unsigned char r = static_cast<unsigned char>((1 - t)*nearColor.r + t*farColor.r);
            unsigned char g = static_cast<unsigned char>((1 - t)*nearColor.g + t*farColor.g);
            unsigned char b = static_cast<unsigned char>((1 - t)*nearColor.b + t*farColor.b);
            Color colorWall{r, g, b, 255};

            
            // ceiling和floor顶端在画布上的投影点坐标，转屏幕坐标
            // Vector2 canvas_ceilingRayPosCenter   // canvasRayLeft  < canvasRayCenter < canvasRayRight
            // {
            //     // 射线宽度 eyeRayWidth = SCREEN_CANVAS_WIDTH / WORLD_EYE_RAY_COUNT
            //     configFps::SCREEN_CANVAS_WIDTH * ((static_cast<float>(eyeRayIndex) + 0.5f) / configFps::WORLD_EYE_RAY_COUNT), 
            //     canvas_ceilingPosY
            // };
            Vector2 canvas_ceilingRayPosLeft
            {
                configFps::SCREEN_CANVAS_WIDTH * (static_cast<float>(eyeRayIndex) / configFps::WORLD_EYE_RAY_COUNT), 
                canvas_ceilingPosY
            };
            Vector2 canvas_ceilingRayPosRight
            {
                configFps::SCREEN_CANVAS_WIDTH * (static_cast<float>(eyeRayIndex + 1) / configFps::WORLD_EYE_RAY_COUNT), 
                canvas_ceilingPosY
            };
            Vector2 screen_ceilingRayLeft = Canvas2Screen(canvas_ceilingRayPosLeft, canvasOriginScreen);
            Vector2 screen_ceilingRayRight = Canvas2Screen(canvas_ceilingRayPosRight, canvasOriginScreen);

            Vector2 canvas_floorRayPosLeft
            {
                configFps::SCREEN_CANVAS_WIDTH * (static_cast<float>(eyeRayIndex) / configFps::WORLD_EYE_RAY_COUNT), 
                canvas_floorPosY
            };
            Vector2 canvas_floorRayPosRight
            {
                configFps::SCREEN_CANVAS_WIDTH * (static_cast<float>(eyeRayIndex + 1) / configFps::WORLD_EYE_RAY_COUNT), 
                canvas_floorPosY
            };
            Vector2 screen_floorRayLeft = Canvas2Screen(canvas_floorRayPosLeft, canvasOriginScreen);
            Vector2 screen_floorRayRight = Canvas2Screen(canvas_floorRayPosRight, canvasOriginScreen);


            // 该射线在屏幕上投影的x坐标
            for(int screenY = configFps::SCREEN_CANVAS_ORIGIN_POSY; screenY >= configFps::SCREEN_CANVAS_ORIGIN_POSY - configFps::SCREEN_CANVAS_HEIGHT; --screenY)
            {
                if(screenY < screen_ceilingRayLeft.y)
                {
                    // ceiling
                    // DrawPixel(screen_ceilingRayLeft.x, screenY, SKYBLUE);
                    DrawLine(screen_ceilingRayLeft.x, screenY, screen_ceilingRayRight.x, screenY, SKYBLUE);
                }
                else if(screenY > screen_floorRayLeft.y)
                {
                    // floor
                    // DrawPixel(screen_floorRayLeft.x, screenY, BROWN);
                    DrawLine(screen_floorRayLeft.x, screenY, screen_floorRayRight.x, screenY, BROWN);
                }
                else 
                {
                    // wall
                    // DrawPixel(screen_ceilingRayLeft.x, screenY, colorWall);
                    if(isEyeRayHitWallDividingLine)
                        DrawLine(screen_floorRayLeft.x, screenY, screen_floorRayRight.x, screenY, BLACK);//墙壁方块分隔线
                    else
                        DrawLine(screen_ceilingRayLeft.x, screenY, screen_floorRayRight.x, screenY, colorWall);
                }
            }

        }


        // render map on canvas 
        RenderMapOnScreen(
                        Vector2{configFps::CANVAS_MAP_ORIGIN_POSX, configFps::CANVAS_MAP_ORIGIN_POSY}, 
                        configFps::BLOCKSIZE*0.5f);
        // render player
        RenderPlayerOnScreen(world_playerPos, world_playerAngle, 
                            Vector2{configFps::CANVAS_MAP_ORIGIN_POSX, configFps::CANVAS_MAP_ORIGIN_POSY},
                            configFps::BLOCKSIZE*0.5f);

        EndDrawing();
    }




}