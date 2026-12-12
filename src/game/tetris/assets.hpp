#ifndef ASSETS_HPP
#define ASSETS_HPP


#include <raylib.h>
#include "grid.hpp"
#include <unordered_map>
#include <array>
#include "./common/utils.hpp"
#include <functional>


class Grid;

class Shape
{
public:
    enum class ShapeType
    {
        L=0,
        O,
        T,
        I,
        Z
    };

    Shape()=default;

    Shape(Grid grid, Vector2 pos=Vector2{0.0f,0.0f}, ShapeType type=ShapeType::L, int rotationAngle=0):
        type_(type),
        rotationAngle_(rotationAngle%360),
        pos_(pos)
    {
        for(int i=0;i<(rotationAngle_)/90;++i)
        {
            TryRotate90(grid);
        }
        shape_ = shapes_.at(type_).at(rotationAngle_/90);
    }

    ~Shape(){}

    void Reset(Vector2 pos=Vector2{0.0f,0.0f}, ShapeType type=ShapeType::L, int rotationAngle=0)
    {
        pos_ = pos;
        std::cout<<"pos="<<pos.x<<","<<pos.y<<std::endl;
        type_ = type;
        rotationAngle_=rotationAngle;
    }

    std::optional<bool> Collided(Grid& grid)
    {
        // check horizontal collision and reach bottom
        // if(pos_.x<0 || pos_.x>grid.GetGridWidth()-4*grid.GetGridSize() || pos_.y > grid.GetGridHeight())
        //     return true;

        if(!grid.GetGridIndex(pos_).has_value())    //0网格坐标超出屏幕，和屏幕边框发生了碰撞
            return true;

        // traverse 4*4 matrix
        for(int i=0;i<4;++i)
        {
            for(int j=0;j<4;++j)
            {
                int indexInShape = i*4+j;
                if(IsBit1(GetShape(), indexInShape))
                {
                    // window border collision
                    Vector2 gridPos = {pos_.x+j*grid.GetGridSize(), pos_.y+i*grid.GetGridSize()};
                    if(gridPos.x < grid.GetPos().x || gridPos.x >= grid.GetPos().x+grid.GetGridWidth()
                    || gridPos.y >= grid.GetPos().y+grid.GetGridHeight())
                    {
                        return true;
                    }

                    // block sollision
                    auto gridIndex = grid.GetGridIndex(gridPos);
                    if(!gridIndex.has_value())
                        return std::nullopt;
                        // return true;
                    auto gridStatus = grid.GetGridStatus(gridIndex.value());
                    if(!gridStatus.has_value())
                        return std::nullopt;
                        // return true;
                    if(gridStatus.value())
                    {
                        std::cout<<"block collision..\n";
                        return true;
                    }
                }
            }
        }
        return false;
    }


    void StopOnGrid(Grid& grid)
    {
        for(int i=0;i<4;++i)
        {
            for(int j=0;j<4;++j)
            {
                int indexInShape = i*4+j;
                if(IsBit1(GetShape(), indexInShape))
                {
                    Vector2 gridPos = {pos_.x+j*grid.GetGridSize(), pos_.y+i*grid.GetGridSize()};
                    if(auto gridIndex = grid.GetGridIndex(gridPos))
                    {
                        grid.SetGridStatus(gridIndex.value(),true);
                    }
                }
            }
        }
        std::cout<<"shape stop on   ("<<pos_.x<<", "<<pos_.y<<")\n";
    }

    bool TryRotate90(Grid& grid)
    { 
        auto rotationAngleTmp = rotationAngle_;
        SetRotationAngle(rotationAngle_+90);
        shape_ = shapes_.at(type_).at((rotationAngle_)/90);
        auto shapeTmp = shape_;

        auto collided = Collided(grid);
        if(collided.has_value() && collided.value()) 
        {
            std::cout<<"TryTotate90 collsion..\n";
            //旋转后若产生碰撞则应无法旋转，回滚
            rotationAngle_=rotationAngleTmp;
            shape_=shapeTmp;    
            return false;
        }
        return true;
    }

    bool TryStep(Grid& grid, int dir)
    {
        Vector2 posTmp{pos_};
        
        switch(dir)
        {
        case 0: //left
            pos_.x-=grid.GetGridSize();
            break;
        case 1: //right
            pos_.x+=grid.GetGridSize();
            break;
        case 2: //down
            pos_.y+=grid.GetGridSize();
            break;
        default:
            Assert(false, "dir illegal");
            // ASSERT(false, "dir illegal");
        }


        auto collided = Collided(grid);
        if(collided.has_value() && collided.value()) 
        {
            std::cout<<"collision.."<<" pos_=("<<pos_.x<<","<<pos_.y<<")--->("<<posTmp.x<<","<<posTmp.y<<")\n";
            pos_=posTmp;
            if(dir==2)
            {
                StopOnGrid(grid);
                ExecuteResetCallbacks();
            }
            return false;
        }


        return true;
    }
public:
    void SetType(ShapeType type) {type_=type;}
    ShapeType GetType() const { return type_; }
    void SetPos(const Vector2& pos) {pos_=pos;}
    Vector2 GetPos() const { return pos_; }
    int GetRotateAngle() const { return rotationAngle_; }
    uint16_t GetShape() const 
    {
        return shapes_.at(type_).at(rotationAngle_/90);
    }
    void RegisterResetCallback(std::function<void()> callback)
    {
        resetCallbacks_.push_back(callback);
    }

    // std::optional<int> ToGridIndex(const int indexInShape, const Grid& grid)
    // {
    //     if(indexInShape<0 || indexInShape>15)
    //         return std::nullopt;

    //     auto leftTopIndexInGrids = grid.GetGridIndex(pos_);  
    //     if(!leftTopIndexInGrids.has_value())
    //         return std::nullopt;
    //     int rowCInShape = indexInShape / 4;
    //     int colCInShape = indexInShape % 4;
    //     std::cout<<"ToGridIndex:    "<<"posX="<<pos_.x<<", posY="<<pos_.y<<", rowCInShape="<<rowCInShape
    //     <<", colCInShape="<<colCInShape<<std::endl;
    //     return leftTopIndexInGrids.value()+rowCInShape*grid.GetColCount()+colCInShape;
    // }
    
private:
    void SetRotationAngle(int angle)
    {
        rotationAngle_=angle;
        rotationAngle_%=360;
    }
    void ExecuteResetCallbacks()
    {
        if(resetCallbacks_.empty())
            return;
        for(const auto& callback : resetCallbacks_)
        {
            callback();
        }
    }
private:
    ShapeType type_{ShapeType::L};
    Vector2 pos_{0.0f,0.0f};
    int rotationAngle_{0};
    uint16_t shape_{0xC440};

    const std::unordered_map<ShapeType,std::array<uint16_t,4>> shapes_
    {
        {ShapeType::L, {0xC440, 0xE800, 0x88C0, 0x02E0}},
        {ShapeType::O, {0xCC00, 0xCC00, 0xCC00, 0xCC00}},
        {ShapeType::T, {0x4E00, 0x4640, 0x0E40, 0x4C40}},
        {ShapeType::I, {0x8888, 0x0F00, 0x2222, 0x00F0}},
        {ShapeType::Z, {0xC600, 0x2640, 0x0C60, 0x4620}}
    };

    std::vector<std::function<void()>> resetCallbacks_;
};
#endif // ASSETS_HPP