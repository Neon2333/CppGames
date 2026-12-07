#ifndef GRID_HPP
#define GRID_HPP

#include <raylib.h>
#include <vector>
#include <tuple>
#include <optional>
#include <assert.h>
#include <common/logger.hpp>

class Grid
{
public:
    static Grid& GetInstance()
    {
        static Grid ins;
        return ins;
    }

    static void InitGrid(int rowCount, int colCount, float gridSize)
    {
        assert(rowCount>0&&colCount&&gridSize>0);

        auto& grid  = GetInstance();
        if(grid.GetInitDone())
            return;
        grid.SetRowCount(rowCount);
        grid.SetColCount(colCount);
        grid.SetGridSize(gridSize);

        for(int i=0;i<rowCount;++i)
        {
            for(int j=0;j<colCount;++j)
            {
                grid.grids_.emplace_back(std::make_tuple(Vector2{gridSize*j,gridSize*i},false));
            }
        }
        grid.SetInitDone(true);
    }

    ~Grid()=default;

    std::optional<Vector2> GetGridPos(int gridIndex) const
    {
        if(!initDone_)
        {
            Assert(false, "Grid doesn't initialize..\n");
        }
        if(gridIndex<0 || gridIndex > rowCount_*colCount_)
            return std::nullopt;

        int rowC = gridIndex / colCount_;
        int colC = gridIndex % colCount_;
        std::cout<<"GetGridPos: "<<"rowCount= "<<rowCount_<<", rowC="<<rowC<<", colC="<<colC<<std::endl;
        return Vector2{gridSize_*colC, gridSize_*rowC};
    }

    std::optional<int> GetGridIndex(const Vector2& pos) const
    {
        if(!initDone_)
        {
            Assert(false, "Grid doesn't initialize..\n");
        }
        if(pos.x<0||pos.y<0||pos.x>=gridSize_*colCount_||pos.y>=gridSize_*rowCount_)
            return std::nullopt;

        int rowC = pos.y / gridSize_;
        int colC = pos.x / gridSize_;
        return colCount_*rowC+colC; 
    }

    std::optional<bool> GetGridStatus(int gridIndex) const
    {
        if(!initDone_)
            return std::nullopt;
        auto [index,gridStatus] = grids_.at(gridIndex);
        return gridStatus;
    }
public:
    void SetInitDone(bool isDone){initDone_=isDone;}
    bool GetInitDone() const{return initDone_;}
    int GetRowCount() const{return rowCount_;}
    int GetColCount() const{return colCount_;}
    float GetGridSize() const{return gridSize_;}
    std::vector<std::tuple<Vector2,bool>> GetGrids() const{return grids_;}
    float GetGridWidth() const {return gridSize_*colCount_;}
    float GetGridHeight() const {return gridSize_*rowCount_;}

private:
    Grid()=default;
    void SetRowCount(int rowCount) {rowCount_=rowCount;}
    void SetColCount(int colCount) {colCount_=colCount;}
    void SetGridSize(float gridSize){gridSize_=gridSize;}

private:
    bool initDone_{false};
    int rowCount_{-1};
    int colCount_{-1};
    float gridSize_{-1.0f};
    std::vector<std::tuple<Vector2,bool>> grids_;
};


#endif