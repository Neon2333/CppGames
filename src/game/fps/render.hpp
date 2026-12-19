#ifndef RENDER_HPP
#define RENDER_HPP

#include "map.hpp"
#include <raylib.h>


inline void RenderGameArea(const Map& map, Color borderColor, Color blockColor)
{
    DrawRectangleLines(map.GetPos().x, map.GetPos().y, map.GetBlockWidth(), map.GetBlockHeight(), borderColor);
    auto blocks = map.GetBlocks();
    auto rectSize = map.GetBlockSize();
    for(auto [pos, status] : blocks)
    {
        if(status)
        {
            DrawRectangle(pos.x, pos.y, rectSize, rectSize, blockColor);
        }
    }
}


// inline void RenderGameCeilingWallFloor(const Grid& map, 
//     int ceilingBoundary, Color ceilingColor, 
//     int floorBoundary, Color floorColor)
// {
//     auto blocks = map.GetBlocks();
//     auto rectSize = map.GetBlockSize();
//     for(auto [pos, status] : blocks)
//     {
//         if(status)
//         {
//             DrawRectangle(pos.x, pos.y, rectSize, rectSize, blockColor);
//         }
//     }   
// }


#endif