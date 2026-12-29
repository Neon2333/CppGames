#ifndef RENDER_HPP
#define RENDER_HPP

#include <raylib.h>
#include "config.hpp"
#include "map.hpp"
#include <sstream>
#include "cordinateSpaceTransform.hpp"


inline void RenderRunningInfo(float fps, const Vector2& world_playerPos, float world_playerAngle)
{
    std::stringstream oss;
    oss << "fps:" << fps << "\nPlayer=(" << world_playerPos.x << "," 
    << world_playerPos.y << "), PlayerA=" << world_playerAngle << " rad";
    DrawText(oss.str().c_str(), configFps::SCREEN_FPSPOSX, configFps::SCREEN_FPSPOSY, 10, BLACK);
}

inline void RenderMapOnScreen(const Vector2& canvas_mapOriginPos, float mapTileSize)
{
    const Vector2 canvasOriginScreen
    {
        configFps::SCREEN_CANVAS_ORIGIN_POSX,
        configFps::SCREEN_CANVAS_ORIGIN_POSY 
    };
    // 直接先map原点在屏幕上的距离，而不是在循环中计算map坐标相对于canvas坐标再转screen，可在循环最内层减少1次坐标变换
    Vector2 screen_mapOriginPos = Canvas2Screen(canvas_mapOriginPos, canvasOriginScreen);
    //以mapOrigin向上为mapRowIndex增加方向
    for(int mapRowIndex = 0; mapRowIndex < configFps::MAP_HEIGHT_BLOCK_COUNT; ++mapRowIndex)
    {
        for(int mapColIndex = 0; mapColIndex < configFps::MAP_WIDTH_BLOCK_COUNT; ++mapColIndex)
        {
            int map_tileIndex = mapColIndex + mapRowIndex * configFps::MAP_WIDTH_BLOCK_COUNT;//从map原点开始数的index
            float map_tileX = mapColIndex * mapTileSize;
            float map_tileY = mapRowIndex * mapTileSize;
            if(Map::GetInstance().GetTileStatus(map_tileIndex).value())
            {
                Vector2 screen_tilePos
                {
                    screen_mapOriginPos.x + map_tileX,
                    screen_mapOriginPos.y - map_tileY
                };

                DrawRectangleLines(
                    static_cast<int>(screen_tilePos.x),
                    static_cast<int>(screen_tilePos.y) - mapTileSize,
                    mapTileSize,
                    mapTileSize,
                    BLACK
                );
            }
        }
    }
}


void RenderPlayerOnScreen(const Vector2& world_playerPos, float world_playerAngle, Vector2 canvas_mapOriginPos, float mapTileSize)
{
    const Vector2 canvasOriginScreen
    {
        configFps::SCREEN_CANVAS_ORIGIN_POSX,
        configFps::SCREEN_CANVAS_ORIGIN_POSY 
    };
    const float w = 10.0f;
    // player在map上的坐标
    // Vector2 map_vertexCenter = World2Map(world_playerPos, configFps::MAP_TILESIZE);//若用World2Map得到的是index坐标而非浮点坐标，用于显示player位置不精确
    Vector2 map_vertexCenter
    {
        world_playerPos.x / configFps::MAP_TILESIZE,
        world_playerPos.y / configFps::MAP_TILESIZE
    };  
    // 在canvas上的坐标
    Vector2 canvas_vertexCenter
    {
        // canvas_mapOriginPos.x + configFps::BLOCKSIZE * map_vertexCenter.x,
        // canvas_mapOriginPos.y + configFps::BLOCKSIZE * map_vertexCenter.y
        canvas_mapOriginPos.x + mapTileSize * map_vertexCenter.x,
        canvas_mapOriginPos.y + mapTileSize * map_vertexCenter.y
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

#endif