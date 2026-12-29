#ifndef MAP_HPP
#define MAP_HPP

#include <raylib.h>
#include <vector>
#include <tuple>
#include <optional>
#include "./common/utils.hpp"

class Map
{
public:
    static Map& GetInstance()
    {
        static Map ins;
        return ins;
    }

    static void InitMap(Vector2 pos, int rowCount, int colCount, float tileSize)
    {
        Assert(rowCount>0 && colCount>0 && tileSize>0, "rowCount/colCount/tileSize illegal..");

        auto& map  = GetInstance();
        if(map.GetInitDone())
            return;
        map.SetPos(pos);
        map.SetRowCount(rowCount);
        map.SetColCount(colCount);
        map.SetTileSize(tileSize);

        for(int i=0; i<rowCount; ++i)
        {
            for(int j=0; j<colCount; ++j)
            {
                map.blocks_.emplace_back(std::make_tuple(Vector2{pos.x+tileSize*j, pos.y+tileSize*i},false));
            }
        }
        map.SetInitDone(true);
    }
    static void InitMap(Vector2 pos, int mapArrRowCount, int mapArrColCount, bool* mapArr, float tileSize)
    {
        Assert(mapArrRowCount>0 && mapArrColCount>0 && mapArr, "rowCount/colCount/mapArr illegal..");

        auto& map  = GetInstance();
        if(map.GetInitDone())
            return;
        map.SetPos(pos);
        map.SetRowCount(mapArrRowCount);
        map.SetColCount(mapArrColCount);

        for(int r=0; r<mapArrRowCount; ++r)
        {
            for(int c=0; c<mapArrColCount; ++c)
            {
                map.blocks_.emplace_back(std::make_tuple(Vector2{pos.x+tileSize*c, pos.y+tileSize*r},false));
            }
        }

        // 按照相对于原点的index作为数组的index，从strMap的最后一行开始存
        for(int r = mapArrRowCount- 1; r >= 0 ; --r)
        {
            for(int c = 0; c < mapArrColCount; ++c)
            {
                int index = c + mapArrColCount* r;
                if(mapArr[index])
                {
                    Map::GetInstance().SetTileStatus(index, true);
                }
            }
        } 

        map.SetInitDone(true);
    }

    ~Map()=default;

    /// @brief 获取指定瓦片左下角点的浮点坐标
    /// @param map_tilePos map中的网格坐标(indexX和indexY)
    /// @return map中该浮点坐标隶属于的网格的左下角点的浮点坐标
    std::optional<Vector2> GetTileFloatPos(int map_tilePosX, int map_tilePosY) const
    {
        Assert(initDone_, "Tile doesn't initialize..");
        if(map_tilePosX<0 || map_tilePosY<0
            || map_tilePosX > colCount_ || map_tilePosY >= rowCount_)
            return std::nullopt;

        return Vector2{tileSize_* map_tilePosX, tileSize_* map_tilePosY};
    }

    /// @brief 通过map内的浮点坐标获取tile坐标（整数网格index）
    /// @param map_floatPos map内的浮点坐标（非整数）
    /// @return 该浮点坐标隶属于哪个网格，网格的indexX和indexY
    std::optional<std::pair<int,int>> GetTileIndexXY(const Vector2& map_floatPos) const
    {
        Assert(initDone_, "Tile doesn't initialize..");
        if(map_floatPos.x < 0.0f || map_floatPos.y < 0.0f
            || map_floatPos.x >= colCount_ || map_floatPos.y >= rowCount_) 
            return std::nullopt;
        
        int map_tileIndexX = std::floor(map_floatPos.x);  // 约定了map上tile坐标为左下角点坐标
        int map_tileIndexY = std::floor(map_floatPos.y);
        // return map_tileIndexX + map_tileIndexY * colCount_;
        return std::make_pair(map_tileIndexX, map_tileIndexY);
    }

    /// @brief 通过map内的浮点坐标获取tile在map数组中的index（整数网格index）
    /// @param map_floatPos 
    /// @return 在浮点坐标隶属于哪个网格，网格在map数组中的index
    std::optional<int> GetTileIndex(const Vector2& map_floatPos) const
    {
        Assert(initDone_, "Tile doesn't initialize..");
        if(map_floatPos.x < 0.0f || map_floatPos.y < 0.0f
            || map_floatPos.x >= colCount_ || map_floatPos.y >= rowCount_) 
            return std::nullopt;

        int map_tileIndexX = std::floor(map_floatPos.x);  
        int map_tileIndexY = std::floor(map_floatPos.y);
        return map_tileIndexX + map_tileIndexY * colCount_;
    }
    
    std::optional<bool> GetTileStatus(int tileIndex) const
    {
        if(!initDone_)
            return std::nullopt;
        Assert(tileIndex>=0 && tileIndex<rowCount_*colCount_, "tileIndex out of range..");
        auto [index,blockStatus] = blocks_.at(tileIndex);
        return blockStatus;
    }

    void SetTileStatus(int tileIndex, bool status)
    {
        Assert(tileIndex>=0 && tileIndex<rowCount_*colCount_, "tileIndex out of range..");
        std::get<1>(blocks_.at(tileIndex)) = status;
    }


            
public:
    void SetInitDone(bool isDone)   {initDone_=isDone;}
    bool GetInitDone() const    {return initDone_;}
    Vector2 GetPos() const  {return pos_;}
    int GetRowCount() const {return rowCount_;}
    int GetColCount() const {return colCount_;}
    float GetTileSize() const  {return tileSize_;}
    std::vector<std::tuple<Vector2,bool>> GetTiles() const {return blocks_;}
    float GetTileWidth() const  {return tileSize_*colCount_;}
    float GetTileHeight() const {return tileSize_*rowCount_;}

private:
    Map()=default;
    void SetPos(Vector2 pos)    {pos_ = pos;}
    void SetRowCount(int rowCount)  {rowCount_ = rowCount;}
    void SetColCount(int colCount)  {colCount_ = colCount;}
    void SetTileSize(float tileSize)  {tileSize_ = tileSize;}

private:
    bool initDone_{false};
    Vector2 pos_{0.0f, 0.0f};
    int rowCount_{-1};
    int colCount_{-1};
    float tileSize_{-1.0f};
    std::vector<std::tuple<Vector2,bool>> blocks_;  // (对应的world坐标, status)
};


#endif