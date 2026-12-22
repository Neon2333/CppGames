#ifndef GRID_HPP
#define GRID_HPP

#include <raylib.h>
#include <vector>
#include <tuple>
#include <optional>
#include "./common/utils.hpp"

class Grid
{
public:
    static Grid& GetInstance()
    {
        static Grid ins;
        return ins;
    }

    static void InitGrid(Vector2 pos,int rowCount, int colCount, float gridSize)
    {
        Assert(rowCount>0&&colCount&&gridSize>0, "rowCount/colCount/gridSize illegal..");

        auto& grid  = GetInstance();
        if(grid.GetInitDone())
            return;
        grid.SetPos(pos);
        grid.SetRowCount(rowCount);
        grid.SetColCount(colCount);
        grid.SetGridSize(gridSize);

        for(int i=0;i<rowCount;++i)
        {
            for(int j=0;j<colCount;++j)
            {
                grid.grids_.emplace_back(std::make_tuple(Vector2{pos.x+gridSize*j,pos.y+gridSize*i},false));
            }
        }
        grid.SetInitDone(true);
    }

    ~Grid()=default;

    std::optional<Vector2> GetGridPos(int gridIndex) const
    {
        Assert(initDone_, "Grid doesn't initialize..");
        if(gridIndex<0 || gridIndex > rowCount_*colCount_)
            return std::nullopt;

        int rowC = gridIndex / colCount_;
        int colC = gridIndex % colCount_;
        return Vector2{gridSize_*colC, gridSize_*rowC};
    }

    std::optional<int> GetGridIndex(const Vector2& pos) const
    {
        Assert(initDone_, "Grid doesn't initialize..");
        if(pos.x<pos_.x||pos.y<pos_.y||pos.x>=pos_.x+gridSize_*colCount_||pos.y>=pos_.y+gridSize_*rowCount_)
            return std::nullopt;

        int rowC = (pos.y-pos_.y) / gridSize_;
        int colC = (pos.x-pos_.x) / gridSize_;
        return colCount_*rowC+colC; 
    }

    std::optional<bool> GetGridStatus(int gridIndex) const
    {
        if(!initDone_)
            return std::nullopt;
        Assert(gridIndex>=0 && gridIndex<rowCount_*colCount_, "gridIndex out of range..");
        auto [index,gridStatus] = grids_.at(gridIndex);
        return gridStatus;
    }

    void SetGridStatus(int gridIndex, bool status)
    {
        Assert(gridIndex>=0 && gridIndex<rowCount_*colCount_, "gridIndex out of range..");
        std::get<1>(grids_.at(gridIndex)) = status;
    }

    std::optional<std::vector<int>> GetFullRowIndex() const
    {
        std::vector<int> rslt;
        bool isRowFull = true;
        for(int rowIndex = 0; rowIndex < rowCount_; ++rowIndex)
        {
            isRowFull=true;
            for(int i = colCount_*rowIndex; i < colCount_*(rowIndex+1); ++i)
            {
                auto status = GetGridStatus(i);
                if(!status.has_value())
                    Assert(false, "grid not initialize..");
                if(!status.value())
                {
                    isRowFull=false;
                    break;
                }
            }
            if(isRowFull)
                rslt.push_back(rowIndex);
        }
        if(rslt.empty())
            return std::nullopt;
        return rslt;
    }

    void ClearRow(int rowIndex)
    {
        //消除指定行
        int startGridIndexInRow = colCount_*rowIndex;
        int endGridIndexInRow = colCount_*(rowIndex+1);
        for(int gridIndex=startGridIndexInRow; gridIndex< endGridIndexInRow; ++gridIndex) 
        {
            auto& [pos, status] = grids_.at(gridIndex);
            status = false;
        }

        // 之前行下落
        for(int curRowIndex = rowIndex; curRowIndex > 0; --curRowIndex) 
        {
            int preRowIndex = curRowIndex - 1;
            for(int curGridIndex = curRowIndex*colCount_,preGridIndex = preRowIndex*colCount_; 
                curGridIndex < (curRowIndex+1)*colCount_&&preGridIndex < (preRowIndex+1)*colCount_; 
                ++curGridIndex,++preGridIndex)
            {
                std::get<1>(grids_.at(curGridIndex)) = std::get<1>(grids_.at(preGridIndex));
            }
        }
    }

    bool TouchTop()
    {
        for(int gridIndex = 0; gridIndex < colCount_; ++gridIndex)
        {
            if(std::get<1>(grids_.at(gridIndex)))
            {
                return true;
            }
        }
        return false;
    }
public:
    void SetInitDone(bool isDone){initDone_=isDone;}
    bool GetInitDone() const{return initDone_;}
    Vector2 GetPos() const{return pos_;}
    int GetRowCount() const{return rowCount_;}
    int GetColCount() const{return colCount_;}
    float GetGridSize() const{return gridSize_;}
    std::vector<std::tuple<Vector2,bool>> GetGrids() const{return grids_;}
    float GetGridWidth() const {return gridSize_*colCount_;}
    float GetGridHeight() const {return gridSize_*rowCount_;}

private:
    Grid()=default;
    void SetPos(Vector2 pos) {pos_=pos;}
    void SetRowCount(int rowCount) {rowCount_=rowCount;}
    void SetColCount(int colCount) {colCount_=colCount;}
    void SetGridSize(float gridSize){gridSize_=gridSize;}

private:
    bool initDone_{false};
    Vector2 pos_{0.0f,0.0f};
    int rowCount_{-1};
    int colCount_{-1};
    float gridSize_{-1.0f};
    std::vector<std::tuple<Vector2,bool>> grids_;
};


#endif