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

    static void InitMap(Vector2 pos,int rowCount, int colCount, float blockSize)
    {
        Assert(rowCount>0 && colCount>0 && blockSize>0, "rowCount/colCount/blockSize illegal..");

        auto& map  = GetInstance();
        if(map.GetInitDone())
            return;
        map.SetPos(pos);
        map.SetRowCount(rowCount);
        map.SetColCount(colCount);
        map.SetBlockSize(blockSize);

        for(int i=0; i<rowCount; ++i)
        {
            for(int j=0; j<colCount; ++j)
            {
                map.blocks_.emplace_back(std::make_tuple(Vector2{pos.x+blockSize*j, pos.y+blockSize*i},false));
            }
        }
        map.SetInitDone(true);
    }

    ~Map()=default;

    std::optional<Vector2> GetBlockPos(int blockIndex) const
    {
        Assert(initDone_, "Block doesn't initialize..");
        if(blockIndex<0 || blockIndex > rowCount_*colCount_)
            return std::nullopt;

        int rowC = blockIndex / colCount_;
        int colC = blockIndex % colCount_;
        return Vector2{blockSize_*colC, blockSize_*rowC};
    }

    std::optional<int> GetBlockIndex(const Vector2& pos) const
    {
        Assert(initDone_, "Block doesn't initialize..");
        if(pos.x<pos_.x || pos.y<pos_.y 
            || pos.x >= pos_.x+blockSize_*colCount_ || pos.y >= pos_.y+blockSize_*rowCount_)
            return std::nullopt;

        int rowC = (pos.y-pos_.y) / blockSize_;
        int colC = (pos.x-pos_.x) / blockSize_;
        return colCount_*rowC+colC; 
    }

    std::optional<bool> GetBlockStatus(int blockIndex) const
    {
        if(!initDone_)
            return std::nullopt;
        Assert(blockIndex>=0 && blockIndex<rowCount_*colCount_, "blockIndex out of range..");
        auto [index,blockStatus] = blocks_.at(blockIndex);
        return blockStatus;
    }

    void SetBlockStatus(int blockIndex, bool status)
    {
        Assert(blockIndex>=0 && blockIndex<rowCount_*colCount_, "blockIndex out of range..");
        std::get<1>(blocks_.at(blockIndex)) = status;
    }


            
public:
    void SetInitDone(bool isDone)   {initDone_=isDone;}
    bool GetInitDone() const    {return initDone_;}
    Vector2 GetPos() const  {return pos_;}
    int GetRowCount() const {return rowCount_;}
    int GetColCount() const {return colCount_;}
    float GetBlockSize() const  {return blockSize_;}
    std::vector<std::tuple<Vector2,bool>> GetBlocks() const {return blocks_;}
    float GetBlockWidth() const  {return blockSize_*colCount_;}
    float GetBlockHeight() const {return blockSize_*rowCount_;}

private:
    Map()=default;
    void SetPos(Vector2 pos)    {pos_ = pos;}
    void SetRowCount(int rowCount)  {rowCount_ = rowCount;}
    void SetColCount(int colCount)  {colCount_ = colCount;}
    void SetBlockSize(float blockSize)  {blockSize_ = blockSize;}

private:
    bool initDone_{false};
    Vector2 pos_{0.0f, 0.0f};
    int rowCount_{-1};
    int colCount_{-1};
    float blockSize_{-1.0f};
    std::vector<std::tuple<Vector2,bool>> blocks_;
};


#endif