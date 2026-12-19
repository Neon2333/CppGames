#include "fps.hpp"
#include "./common/utils.hpp"
#include "./common/logger.hpp"
#include <raylib.h>
#include "map.hpp"
#include "config.hpp"
#include "render.hpp"
#include <raymath.h>

// ----------------------------------------------侧视图------------------------------------------------

//                    墙面 
                   
//                    ● 墙顶 (物理高度 h_wall)
//                   /|
//                  / |
//                 /  |
//     射线       /    |
//              /      |
//             /       |
//            ●        |
//           /|        |
//          / |Δy      |
//        / f |        |
// 眼睛 ●-----+--------+------------------ 水平中心线 (地平线 / 光轴)
//  O   |\    |        |
//      | \   |        |
//      |  \  |        |
//      |   \ |        |
//      |    \|        |
//      |     ● 屏幕下边 (半高 H/2)
//      |

// * 这里简化假设了视野上限通过屏幕上界正好到达墙顶（3点一线，实际上，和墙的交点未必在墙顶、墙面分界线）
// * f:        眼睛距离屏幕
// * delta_y:  眼睛与墙顶连线与屏幕交点到水平中心线的垂直距离
// * h_wall:   墙顶距离水平中心线高度
// * d⊥:        眼睛距离墙面的垂直距离 
// * 由两个三角形相似   ==>    delta_y/f=h_wall/d⊥

// ------------------------------------------------把左侧小三角形单独拿出来------------------------------------

//                        ● 屏幕顶部
//                       /|
//                      / |
//                     /  |
//         f (像素)   /   | H/2 (像素)
//                   /    |
//                  /  θ  |
// 眼睛 ●----------+------+  水平中心线
//                  \  θ  |
//                   \    | H/2 (像素)
//                    \   |
//                     \  |
//                      \ |
//                       ● 屏幕底部

// * θ = FOV_y / 2
// * FOV_y是视线上下可以看的范围，FOV_x是视线左右可以看的范围
// * tan_θ = tan(FOV_y/2) = (H/2) / f
// 综上可得， delta_y = (H / (2tan(FOV_y/2))) * (h_wall / d⊥)

// ---------------------------------------------俯视图------------------------------------------------

//                      ● 视线和墙面交点
//                     /|
//                    / |
//                   /  |
//                  /   |
//                 /    |
//                /     |
//               /      |
//     d_ray    /       |
//             /        |
//            /         |
//           /          |
//          /           墙面
//         /            |
//        /             |
//       /              | 
//      /      d        |
// 眼睛 ●----------------| 
//     \                |
//      \               |
//       \              |
//        \             |
// 相机光轴（player正前方）|
//          \           |
//           \          |
//            \         |
//             \        |
//              \       |
//               \      |
//                \     |
//                 \    |
//                  \   | 
//                   \  |
//                    \ |
//                     \|
//                      ● 交点


// 几何关系：
// d_⊥ = d_ray · cos α
// distancePlayerAndWall应该是d_ray，而不是直接视作d_⊥，否则会造成鱼眼畸变（越靠屏幕左右边缘，导致墙面看起来呈桶形弯曲）
// 乘以cosα是为了将射线方向的长度投影到相机光轴方向（player相机正朝向）
// * d_ray:    视线碰撞到墙体的射线的长度
// * d_⊥:     相机轴向深度（视线和墙体交点在相机正向上的投影交点与相机的距离）

// -------------------------------------------补充FOV_x----------------------------------------------------
//                     E (屏幕右边缘)
//                    /●
//                  /  |
//                /    |  W/2
//      视线    /      |
//            / θ_x    |
//           /         |
//    O ●---+----------+ C (直角)
//           光轴  f

// * tan(FOV_x/2) = (W/2) / f
// * 由先前的tan(FOV_y/2) = (H/2) / f，联立可消去f，
// * 得：tan(FOV_x / 2) / tan(FOV_y / 2) = W / H，这就是屏幕(显示区域)的宽高比

void InitFps()
{
   Map::InitMap(Vector2{configFps::GAMEAREA_POSX,configFps::GAMEAREA_POSY}, 
      configFps::GAMEAREA_HEIGHT_GRID_COUNT, configFps::GAMEAREA_WIDTH_GRID_COUNT, configFps::BLOCKSIZE);
}

void FpsMainLoop()
{
    // map
    bool strMap[configFps::MAP_WIDTH][configFps::MAP_HEIGHT]
    {
        1, 1, 1, 1, 1,
        1, 0, 0, 0, 1,
        1, 0, 0, 0, 1,
        1, 0, 1, 0, 1,
        1, 0, 0, 0, 1,

        1, 0, 0, 0, 1,
        1, 0, 0, 0, 1,
        1, 1, 0, 0, 1,
        1, 0, 0, 0, 1,
        1, 0, 0, 0, 1
   };

    for(int r = 0; r < configFps::MAP_HEIGHT; ++r)
    {
        for(int c = 0; c < configFps::MAP_WIDTH; ++c)
        {
            int index = c + configFps::MAP_WIDTH * r;
            if(strMap[index])
                Map::GetInstance().SetBlockStatus(index, true);
        }
    } 



    Vector2 playerPos{5.0f, 2.0f};
    float playerAngle;

    const float eyeStep = 0.1f;
    float distancePlayerAndWall = 0.0f;
    float eyeBoundaryAngleLeft;
    // float eyeBoundaryAngleRight;

    const float eyeRayMaxDepth = configFps::MAP_HEIGHT;
    bool eyeRayHitWall = false;

    while(!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(WHITE);

        // calculate boundary of the field of vision
        eyeBoundaryAngleLeft = playerAngle - 0.5 * configFps::fov;
        // eyeBoundaryAngleRight = playerAngle + 0.5 * configFps::fov;


        // eye ray direction, scan the field of vision, not the map
        for(int mapColIndex = 0; mapColIndex < configFps::GAMEAREA_WIDTH; ++mapColIndex) 
        {
            // DDA, eye ray step
            while(!eyeRayHitWall && distancePlayerAndWall < eyeRayMaxDepth)
            {
                distancePlayerAndWall += eyeStep;
                float eyeRayAngle = eyeBoundaryAngleLeft + configFps::fov * (mapColIndex / configFps::MAP_WIDTH);
                Vector2 eyeRay{cosf(eyeRayAngle), sinf(eyeRayAngle)};
                // Vector2 mapHitPoint = Vector2Add(playerPos, Vector2Scale(eyeRay, distancePlayerAndWall));
                Vector2 mapHitPoint;
                mapHitPoint.x = (int)(playerPos.x + distancePlayerAndWall * eyeRay.x);
                mapHitPoint.y = (int)(playerPos.y + distancePlayerAndWall * eyeRay.y);

                // check the end point of each eye ray
                if(mapHitPoint.x <= 0 || mapHitPoint.x >= configFps::MAP_WIDTH 
                    || mapHitPoint.y <= 0 || mapHitPoint.y >= configFps::MAP_HEIGHT)
                {
                    // hit map boundary
                    eyeRayHitWall = true;
                    distancePlayerAndWall = eyeRayMaxDepth;
                }
                else
                {
                    // inside the map and check block
                    if(Map::GetInstance().GetBlockStatus(mapHitPoint.x + mapHitPoint.y * configFps::MAP_WIDTH))
                    {
                        // stop current eye ray step and judge that if there is a block
                        eyeRayHitWall = true;
                    }
                }
            }

            // calculate floor and ceiling
             


        }




        // RenderWalls(Map::GetInstance(), GREEN, GRAY);

        EndDrawing();
    }
}