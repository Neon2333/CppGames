#ifndef Vec2_HPP
#define Vec2_HPP
#include <iostream>
#include <iomanip>
#include <cassert>
#include "MathUtil.hpp"


namespace d2
{
	class Vec2;
	using Point2D = Vec2;
	//位置向量，起点均为O
	using PositionVec = Vec2;

	/// <summary>
	/// 自由向量，只有大小和方向，无位置
	/// </summary>
	class Vec2
	{
	public:			
		Vec2() = default;
		Vec2(float x, float y):x_(x),y_(y){}
		Vec2(const Vec2& another)noexcept :x_(another.x_), y_(another.y_) {}
		//通过单位方向向量、长度设定当前向量
		Vec2(const Vec2& dirVecNorm, float len)
		{
			assert(dirVecNorm.IsNormlized());
			x_ = len * dirVecNorm.x_;
			y_ = len * dirVecNorm.y_;
		}	
		Vec2& operator=(const Vec2& another)noexcept
		{
			if (this == &another)
				return *this;
			x_ = another.x_;
			y_ = another.y_;
			return *this;
		}
		Vec2(Vec2&& another) = default;
		Vec2& operator=(Vec2&& another)noexcept
		{
			if (this != &another)
			{
				x_ = another.x_;
				y_ = another.y_;
				another.x_ = 0.0f;
				another.y_ = 0.0f;
			}
			return *this;
		}

		//等号
		bool operator==(const Vec2& another)const
		{
			return x_ == another.x_ && y_ == another.y_;
		}
		//模长
		float Magnitude()const { return sqrt(x_ * x_ + y_ * y_); }
		//取反
		Vec2 operator-()const
		{
			return Vec2{ -x_,-y_ };
		}
		//加法
		Vec2 operator+(const Vec2& another)const
		{
			return Vec2(x_ + another.x_, y_ + another.y_);
		}
		Vec2& operator+=(const Vec2& another)
		{
			x_ += another.x_;
			y_ += another.y_;
			return *this;
		}
		//减法
		Vec2 operator-(const Vec2& another)const
		{
			return Vec2(x_ - another.x_, y_ - another.y_);
		}
		Vec2& operator-=(const Vec2& another)
		{
			x_ -= another.x_;
			y_ -= another.y_;
			return *this;
		}
		//数乘	
		Vec2 operator*(float k)const
		{
			return Vec2(k * x_, k * y_);
		}
		Vec2& operator*=(float k)
		{
			x_ *= k;
			y_ *= k;
			return *this;
		}
		//点乘
		float DotProduct(const Vec2& another)const
		{
			return x_ * another.x_ + y_ * another.y_;
		}
		//叉乘
		float CrossProduct(const Vec2& another)const
		{
			return x_ * another.y_ - y_ * another.x_;
		}
		//夹角
		float IncludeAngle(const Vec2& v)const
		{
			float lenMultiply = Magnitude() * v.Magnitude();
			float angleTmp =  asinf(std::fabs(CrossProduct(v)) / lenMultiply);
			if (DotProduct(v) < 0)	
				angleTmp = mathUtil::C_PI - angleTmp;
			return angleTmp;
		}
		//打印
		void PrintVec2()const
		{
			std::cout << std::fixed << std::setprecision(3) << std::showpos;
			std::cout << "|" << x_ << "|\n|" << y_ << "|\n\n";
		}
		//单位方向向量
		Vec2& Normalize()
		{ 
			float oneOverMag = 1.0f / Magnitude();
			x_ *= oneOverMag;
			y_ *= oneOverMag;
			return *this;
		}
		//是否是单位向量
		bool IsNormlized()const { return mathUtil::IsEqual(Magnitude(), 1.0f); }	


		//给定与笛卡尔x轴正向夹角获取单位方向向量
		static Vec2 GetDirVecNorm(float angleXRad)
		{
			float sinVal, cosVal;
			mathUtil::SinCos(&sinVal, &cosVal, angleXRad);
			return Vec2{ cosVal, sinVal };
		}	

		//计算欧式距离
		float Distance(const d2::Point2D& point)const
		{
			return std::sqrt(mathUtil::Square(x_ - point.x_) + mathUtil::Square(y_ - point.y_));
		}


	public:
		float x_ = 0.0f;
		float y_ = 0.0f;
	};

	inline Vec2 operator*(float k, Vec2 v)
	{
		return Vec2{ k * v.x_, k * v.y_};
	}



	/// <summary>
	///	固定向量，起点非原点
	/// </summary>
	class FixedVec2
	{
	public:
		FixedVec2() = default;
		FixedVec2(const Point2D& startPoint, const Vec2& freeVec)
		{
			start_ = startPoint;
			freeVec_ = freeVec;
		}
		FixedVec2(const Point2D& startPoint, const Vec2& dirVecNorm, float len)
		{
			assert(dirVecNorm.IsNormlized());
			start_ = startPoint;
			freeVec_ = len * dirVecNorm;
		}
		FixedVec2(const FixedVec2& another)noexcept
		{
			start_ = another.start_;
			freeVec_ = another.freeVec_;
		}
		FixedVec2& operator=(const FixedVec2& another)noexcept
		{
			if (this == &another) 
				return *this;
			start_ = another.start_;
			freeVec_ = another.freeVec_;
			return *this;
		}
		FixedVec2(FixedVec2&& another) = default;
		FixedVec2& operator=(FixedVec2&& another)noexcept
		{
			if (this != &another)
			{
				start_ = another.start_;
				freeVec_ = another.freeVec_;
				another.start_ = Vec2{ 0.0f, 0.0f };
			}
			return *this;
		}

		//取反
		FixedVec2 operator-()const
		{
			return FixedVec2{ start_, -freeVec_ };
		}		

		//等号
		bool operator==(const FixedVec2& another)const
		{
			return start_ == another.start_ && freeVec_ == another.freeVec_;
		}
		
		//模长
		float Magnitude()const { return freeVec_.Magnitude(); }
		//加法
		FixedVec2 operator+(const FixedVec2& another)const
		{
			assert(start_ == another.start_);
			FixedVec2 tmp;
			tmp.start_ = start_;
			tmp.freeVec_ = freeVec_ + another.freeVec_;
			return tmp;
		}
		FixedVec2& operator+=(const FixedVec2& another)
		{
			start_ = another.start_;
			freeVec_ += another.freeVec_;
			return *this;
		}
		//减法
		FixedVec2 operator-(const FixedVec2& another)const
		{
			assert(start_ == another.start_);
			FixedVec2 tmp;
			tmp.start_ = start_;
			tmp.freeVec_ = freeVec_ - another.freeVec_;
			return tmp;
		}
		FixedVec2& operator-=(const FixedVec2& another)
		{
			start_ = another.start_;
			freeVec_ -= another.freeVec_;
			return *this;
		}
		//点乘
		float operator*(const FixedVec2& another)const
		{
			return freeVec_.x_ * another.freeVec_.x_ + freeVec_.y_ * another.freeVec_.y_;
		}
		//叉乘
		float CrossProduct(const FixedVec2& another)const
		{
			return freeVec_.x_ * another.freeVec_.y_ - freeVec_.y_ * another.freeVec_.x_;
		}
		//夹角
		float IncludeAngle(const FixedVec2& v)const
		{
			float lenMultiply = Magnitude() * v.Magnitude();
			float angleTmp =  asinf(std::fabs(CrossProduct(v)) / lenMultiply);
			if ((*this)*v < 0)	
				angleTmp = mathUtil::C_PI - angleTmp;
			return angleTmp;
		}
		//打印
		void printFixedVec2()const
		{
			std::cout << std::fixed << std::setprecision(3) << std::showpos;
			std::cout << "|" << start_.x_ << " " << start_.y_ << "|\n"
				<< "|" << freeVec_.x_ << " " << freeVec_.y_ << "|\n\n";
		}

		//根据起点坐标获取终点坐标
		Point2D GetEndPoint()
		{
			return Point2D{ freeVec_.x_ + start_.x_, freeVec_.y_ + start_.y_ };
		}

		//单位方向向量（起点不变）
		FixedVec2& Normalize()
		{ 
			float oneOverMag = 1.0f / Magnitude();
			freeVec_.x_ *= oneOverMag;
			freeVec_.y_ *= oneOverMag;
			return *this;
		}
		//是否是单位向量
		bool IsNormlized()const { return mathUtil::IsEqual(Magnitude(), 1.0f); }	
				

	public:
		Point2D start_{ 0.0f,0.0f };
		Vec2 freeVec_{0.0f,0.0f};//不是向量终点，表示向量坐标
	};


	inline FixedVec2 operator*(float k, FixedVec2 fv)
	{
		return FixedVec2{ fv.start_, Vec2{k * fv.freeVec_.x_, k * fv.freeVec_.y_} };
	}
}
#endif // !Vec2_HPP