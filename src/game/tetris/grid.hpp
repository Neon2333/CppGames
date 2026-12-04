#ifndef GRID_HPP
#define GRID_HPP

#include <raylib.h>
#include <vector>
#include <tuple>

class Grid
{
public:
    static Grid& GetInstance()
    {
        static Grid ins;
        return ins;
    }
    static void InitGrid(int windowWidth, int windowHeight, float gridSize)
    {
        auto& grid  = GetInstance();
        grid.SetRowCount(windowHeight/gridSize);
        grid.SetColCount(windowWidth/gridSize);

        for(int i=0;i<grid.GetColCount();++i)
        {
            for(int j=0;j<grid.GetRowCount();++j)
            {
                grid.grids_.emplace_back(std::make_tuple(Vector2{(float)(i*gridSize), (float)(j*gridSize)},false));
            }
        }
    }
    ~Grid()=default;

    std::vector<std::tuple<Vector2,bool>> GetGrids() const{return grids_;}
    float GetGridSize() const{return gridSize_;}
    int GetRowCount() const{return rowCount_;}
    int GetColCount() const{return colCount_;}

private:
    Grid()=default;
    int SetRowCount(int rowCount) const{return rowCount_;}
    int SetColCount(int colCount) const{return colCount_;}

private:
    int rowCount_;
    int colCount_;
    std::vector<std::tuple<Vector2,bool>> grids_;
    float gridSize_;
    
};


#endif