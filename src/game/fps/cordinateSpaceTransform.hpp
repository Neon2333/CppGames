#ifndef CORDINATE_SPACE_TRANSFORM_HPP
#define CORDINATE_SPACE_TRANSFORM_HPP

#include "map.hpp"
#include <raylib.h>


/*
* 世界 <---> 相机 <---> 画布（取景框/像平面） <---> 屏幕
* 模型空间 ---> 世界空间 ---> 相机空间 ---> 裁剪空间 ---> 屏幕空间
*/


/// @brief 网格映射，世界坐标转地图坐标（约定：地图原点为左下角，地图坐标轴正向同世界坐标轴，地图网格坐标以格子左下角点为准）
/// @param vecWorld 
/// @param tileSize 
/// @return 
inline Vector2 World2Map(const Vector2& vecWorld, float tileSize)
{
    return Vector2{std::floor(vecWorld.x / tileSize), std::floor(vecWorld.y / tileSize)};
}

/// @brief 地图坐标转世界坐标
/// @param vecMap 
/// @param tileSize 
/// @return 
inline Vector2 Map2World(const Vector2& vecMap, float tileSize)
{
    return Vector2{vecMap.x * tileSize, vecMap.y * tileSize};
}

/// @brief 相机变换，世界坐标转相机空间坐标（平移），相机空间原点（眼睛）：cameraOriginWorld，单位：世界单位。世界坐标系：x、y水平，z向上。相机坐标系：x-right，y-up，z-forward。
/// @param vecWorld 
/// @param cameraOriginWorld 相机参考点在世界中的坐标（相机空间原点）
/// @param camAngle 相机朝向（光轴）和世界x正向夹角
/// @return 
inline Vector3 World2Camera(const Vector3& vecWorld, const Vector3& cameraOriginWorld, float camAngle)
{
    float dx = vecWorld.x - cameraOriginWorld.x;
    float dy = vecWorld.y - cameraOriginWorld.y;
    float dz = vecWorld.z - cameraOriginWorld.z;

    float c = cosf(camAngle);
    float s = sinf(camAngle);

    float cz = dx * c + dy * s; // 相机朝向，光轴方向向量forward=(c,s)上的投影得到深度cz
    float cx = dx * s - dy * c; // 在⊥光轴方向向量right=(s,-c)上的投影得到横向的偏移cx
    float cy = dz; // 世界中某点相对于相机眼高的垂直高度差up

    return Vector3{cx, cy, cz};
}

/// @brief 相机坐标转世界坐标(平移)
/// @param vecCamera  
/// @param cameraOriginWorld 
/// @param camAngle
/// @return 
inline Vector3 Camera2World(const Vector3& vecCamera, const Vector3& cameraOriginWorld, float camAngle)
{
    float c = cosf(camAngle);
    float s = sinf(camAngle);

    float dx = vecCamera.x * s + vecCamera.z * c;
    float dy = -vecCamera.x * c + vecCamera.z * s;
    float dz = vecCamera.y;

    return Vector3
    {
        dx + cameraOriginWorld.x,
        dy + cameraOriginWorld.y,
        dz + cameraOriginWorld.z
    };
}

/// @brief 投影变换+视口缩放，相机坐标转画布坐标（平移、缩放、透视投影）,画布原点：左下角，单位：像素，y向上同相机
/// @param vecCamera 相机空间坐标
/// @param cameraOriginCanvas 相机参考点在画布上的位置
/// @param f 焦距（像素）：相机参考点/眼睛到取景框的世界距离，(canvasWidth/2) / tan(FOV_x/2)
/// @param zoom 1世界单位=zoom个像素
/// @return 
inline std::optional<Vector2> Camera2Canvas(const Vector3& vecCamera, const Vector2& cameraOriginCanvas, float f, float zoom)
{
    float cx = vecCamera.x; // right
    float cy = vecCamera.y; // up
    float cz = vecCamera.z; // forward

    // 相机背后无法透视投影，调用方应做裁剪
    if (cz <= 0.0f)
    {
        return std::nullopt;
    }

    float canvasX = cameraOriginCanvas.x + zoom * f * (cx / cz);
    float canvasY = cameraOriginCanvas.y + zoom * f * (cy / cz); 
    return Vector2{canvasX, canvasY};
}


/// @brief 视口映射，画布坐标转相机坐标
/// @param vecCanvas 相机空间坐标
/// @param cameraOriginCanvas 相机参考点在画布上的位置
/// @param f 焦距（像素），(canvasWidth/2) / tan(FOV_x/2)
/// @param zoom 1世界单位=zoom个像素
/// @param cz 画布上该点在相机空间的深度
/// @return 
inline Vector3 Canvas2Camera(const Vector2& vecCanvas, const Vector2& cameraOriginCanvas, float f, float zoom, float cz)
{
    float cx = (vecCanvas.x - cameraOriginCanvas.x) * cz / (zoom * f);
    float cy = (vecCanvas.y - cameraOriginCanvas.y) * cz / (zoom * f);
    return Vector3{cx, cy, cz};
}


/// @brief 画布坐标转屏幕坐标（平移、y翻转），画布原点：画布左下角，屏幕原点：屏幕左上角，单位：像素，y向下和画布相反
/// @param vecCanvas 
/// @param canvasOriginScreen 画布原点（左下角）在屏幕上的位置
/// @param isYReverse 
/// @return 
inline Vector2 Canvas2Screen(const Vector2& vecCanvas, const Vector2& canvasOriginScreen, bool isYReverse=true)
{
    return Vector2
    {
        canvasOriginScreen.x + vecCanvas.x,
        canvasOriginScreen.y + (isYReverse ? -vecCanvas.y : vecCanvas.y)
    };
}


/// @brief 屏幕坐标转画布坐标
/// @param vecScreen 
/// @param canvasOriginScreen 
/// @param canvasHeight 
/// @param isYReverse 
/// @return 
inline Vector2 Screen2Canvas(const Vector2& vecScreen, const Vector2& canvasOriginScreen, bool isYReverse=true)
{
    float localX = vecScreen.x - canvasOriginScreen.x;
    float localY = vecScreen.y - canvasOriginScreen.y;
    return Vector2
    {
        localX,
        isYReverse ? -localY : localX
    };
}


// /// @brief 世界坐标转画布坐标
// /// @param vecWorld 世界坐标
// /// @param cameraOriginWorld 相机在世界中的坐标
// /// @param cameraCanvas 相机参考点在画布上的坐标
// /// @param zoom 1世界单位对应到Canvas上画成多少个像素，比例
// /// @param isYReverse 如果世界坐标的y轴向上，屏幕的y轴向下，需要翻转
// /// @return 
// inline Vector2 World2Canvas(const Vector2& vecWorld, const Vector2& cameraOriginWorld, const Vector2& cameraCanvas, float zoom, bool isYReverse) 
// {
//     float screenX = (vecWorld.x - cameraOriginWorld.x) * zoom + cameraCanvas.x;
//     int reverse = 1;
//     if(isYReverse)
//         reverse = -1;
//     float screenY = reverse * (vecWorld.y - cameraOriginWorld.y) * zoom + cameraCanvas.y;
//     return Vector2{screenX, screenY};
// }


// /// @brief 画布坐标转世界坐标
// /// @param vecScreen 
// /// @param cameraOriginWorld 
// /// @param cameraCanvas
// /// @param zoom 
// /// @param isYReverse 
// /// @return 
// inline Vector2 Canvas2World(const Vector2& vecScreen, const Vector2& cameraOriginWorld, const Vector2& cameraCanvas, float zoom, bool isYReverse)
// {
//     float worldX = (vecScreen.x - cameraCanvas.x) / zoom + cameraOriginWorld.x;
//     int reverse = 1;
//     if(isYReverse)
//         reverse = -1;
//     float worldY = cameraOriginWorld.y + reverse * (vecScreen.y - cameraCanvas.y) / zoom;
//     return Vector2{worldX, worldY};
// }


#endif