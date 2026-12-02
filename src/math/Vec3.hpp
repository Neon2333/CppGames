#ifndef Vec3_HPP
#define Vec3_HPP
#include <iostream>
#include <iomanip>
#include <cassert>
#include "MathUtil.hpp"


namespace d3
{
	class Vec3;
	//点
	using Point3D = Vec3;
	//位置向量，起点均为O
	using PositionVec = Vec3;

	class Vec3
	{
	public:
		Vec3() = default;
		Vec3(float x, float y, float z):x_(x),y_(y),z_(z){}
		Vec3(const Vec3& dirVecNorm, float len)
		{
			assert(dirVecNorm.IsNormlized());
			x_ = len * dirVecNorm.x_;
			y_ = len * dirVecNorm.y_;
			z_ = len * dirVecNorm.z_;
		}
		Vec3(const Vec3& another)noexcept:x_(another.x_),y_(another.y_),z_(another.z_)
		{}
		Vec3& operator=(const Vec3& another)noexcept
		{
			if (this == &another)
				return *this;
			x_ = another.x_;
			y_ = another.y_;
			z_ = another.z_;
			return *this;
		}
		Vec3(Vec3&& another) = default;
		Vec3& operator=(Vec3&& another)noexcept
		{
			if (this != &another)
			{
				x_ = another.x_;
				y_ = another.y_;
				z_ = another.z_;
				another.x_ = 0.0f;
				another.y_ = 0.0f;
				another.z_ = 0.0f;
			}
			return *this;
		}

		bool operator==(const Vec3& another)const
		{
			return x_ == another.x_ && y_ == another.y_ && z_ == another.z_;
		}
		float Magnitude() const { return sqrt(x_ * x_ + y_ * y_ + z_ * z_); }
		//取反
		Vec3 operator-()const
		{
			return Vec3{ -x_,-y_,-z_ };
		}
		Vec3 operator+(const Vec3& another)const
		{
			return Vec3(x_ + another.x_, y_ + another.y_, z_ + another.z_);
		}
		Vec3& operator+=(const Vec3& another)
		{
			x_ += another.x_;
			y_ += another.y_;
			z_ += another.z_;
			return *this;
		}
		Vec3 operator-(const Vec3& another)const
		{
			return Vec3(x_ - another.x_, y_ - another.y_, z_ - another.z_);
		}
		Vec3& operator-=(const Vec3& another)
		{
			x_ -= another.x_;
			y_ -= another.y_;
			z_ -= another.z_;
			return *this;
		}
		Vec3 operator*(float k)const
		{
			return Vec3(k * x_, k * y_, k * z_);
		}
		Vec3& operator*=(float k)
		{
			x_ *= k;
			y_ *= k;
			z_ *= k;
			return *this;
		}
		float DotProduct(const Vec3& another)const
		{
			return x_ * another.x_ + y_ * another.y_ + z_ * another.z_;
		}
		Vec3 CrossProduct(const Vec3& another)const
		{
			return Vec3(y_ * another.z_ - z_ * another.y_,
				z_ * another.x_ - x_ * another.z_,
				x_ * another.y_ - y_ * another.x_);
		}
		void printVec3()const
		{
			std::cout << std::fixed << std::setprecision(3) << std::showpos;
			std::cout << "|" << x_ << "|\n|" << y_ << "|\n|"<< z_ << "|\n\n";
		}

		Vec3& Normalize()
		{
			float oneOverMag = 1 / Magnitude();
			x_ *= oneOverMag;
			y_ *= oneOverMag;
			z_ *= oneOverMag;
			return *this;
		}
		bool IsNormlized()const { return mathUtil::IsEqual(Magnitude(), 1.0f); }	

		/// <summary>
		/// 获取指定夹角的单位方向向量，注意：NDC坐标系和屏幕坐标系的y轴正向相反
		/// </summary>
		/// <param name="azimuthAngleRad">与x轴正向夹角</param>
		/// <param name="polarAngleRad">与z轴正向夹角</param>
		/// <returns></returns>
		static Vec3 GetDirVecNorm(float azimuthAngleRad, float polarAngleRad)
		{
			float xPrj, yPrj, zPrjCos,zPrjSin;
			mathUtil::SinCos(&zPrjSin, &zPrjCos, polarAngleRad);
			mathUtil::SinCos(&xPrj, &yPrj, azimuthAngleRad);
			return Vec3{ zPrjSin*xPrj, zPrjSin*yPrj, zPrjCos };
		}

		//计算欧式距离
		float Distance(const d3::Point3D& point)const
		{
			return std::sqrt(mathUtil::Square(x_ - point.x_) + mathUtil::Square(y_ - point.y_) + mathUtil::Square(z_ - point.z_));
		}

	public:
		float x_ = 0.0f;
		float y_ = 0.0f;
		float z_ = 0.0f;
	};

	inline Vec3 operator*(float k, const Vec3& v)
	{
		return Vec3{ k * v.x_, k * v.y_, k * v.z_ };
	}




	/// <summary>
	///	固定向量，坐标即freeVec_的坐标
	/// </summary>
	class FixedVec3
	{
	public:
		FixedVec3() = default;
		FixedVec3(const Point3D& startPoint, const Vec3& freeVec)
		{
			start_ = startPoint;
			freeVec_ = freeVec;
		}
		FixedVec3(const Point3D& startPoint, const Vec3& dirVecNorm, float len)
		{
			start_ = startPoint;
			freeVec_ = len * dirVecNorm;
		}
		FixedVec3(const FixedVec3& another)noexcept
		{
			start_ = another.start_;
			freeVec_ = another.freeVec_;
		}
		FixedVec3& operator=(const FixedVec3& another)noexcept
		{
			if (this == &another)
				return *this;
			start_ = another.start_;
			freeVec_ = another.freeVec_;
			return *this;
		}
		FixedVec3(FixedVec3&& another) = default;
		FixedVec3& operator=(FixedVec3&& another)noexcept
		{
			if (this != &another)
			{
				start_ = another.start_;
				freeVec_ = another.freeVec_;
				another.start_ = Vec3{ 0.0f, 0.0f, 0.0f };
			}
			return *this;
		}

		//取反
		FixedVec3 operator-()const
		{
			return FixedVec3{ start_, -freeVec_ };
		}		

		//相等
		bool operator==(const FixedVec3& another)const
		{
			return start_ == another.start_ && freeVec_ == another.freeVec_;
		}

		//模长
		float Magnitude()const { return freeVec_.Magnitude(); }
		//加法
		FixedVec3 operator+(const FixedVec3& another)const
		{
			assert(start_ == another.start_);
			FixedVec3 tmp;
			tmp.start_ = start_;
			tmp.freeVec_ = freeVec_ + another.freeVec_;
			return tmp;
		}
		FixedVec3& operator+=(const FixedVec3& another)
		{
			start_ = another.start_;
			freeVec_ += another.freeVec_;
			return *this;
		}
		//减法
		FixedVec3 operator-(const FixedVec3& another)const
		{
			assert(start_ == another.start_);
			FixedVec3 tmp;
			tmp.start_ = start_;
			tmp.freeVec_ = freeVec_ - another.freeVec_;
			return tmp;
		}
		FixedVec3& operator-=(const FixedVec3& another)
		{
			start_ = another.start_;
			freeVec_ -= another.freeVec_;
			return *this;
		}
		//点积
		float operator*(const FixedVec3& another)const
		{
			return freeVec_.x_ * another.freeVec_.x_ + freeVec_.y_ * another.freeVec_.y_ + freeVec_.z_ * another.freeVec_.z_;
		}
		//叉积
		Vec3 CrossProduct(const FixedVec3& another)const
		{
			return freeVec_.CrossProduct(another.freeVec_);
		}
		//夹角
		float IncludeAngle(const FixedVec3& v)const
		{
			float lenMultiply = Magnitude() * v.Magnitude();
			float angleTmp =  asinf(sqrt(CrossProduct(v).DotProduct(CrossProduct(v))) / lenMultiply);
			if ((*this)*v < 0)
				angleTmp = mathUtil::C_PI - angleTmp;
			return angleTmp;
		}
		//打印
		void printFixedVec3()const
		{
			std::cout << std::fixed << std::setprecision(3) << std::showpos;
			std::cout << "|" << start_.x_ << " " << start_.y_ << " " << start_.z_ << "|\n"
				<< "|" << freeVec_.x_ << " " << freeVec_.y_ << " " << freeVec_.z_ << "|\n\n";
		}

		//根据向量和起点获取终点（终点坐标-起点坐标，就把向量移动到起点为O）
		Point3D GetEndPoint()
		{
			return Point3D{ freeVec_.x_ + start_.x_, freeVec_.y_ + start_.y_, freeVec_.z_ + start_.z_ };
		}

		//单位化向量（起点不变）
		FixedVec3 Normalize()
		{
			float oneOverMag = 1.0f / Magnitude();
			freeVec_.x_ *= oneOverMag;
			freeVec_.x_ *= oneOverMag;
			freeVec_.x_ *= oneOverMag;
			return *this;
		}
		//是否是单位向量
		bool IsNormlized()const { return mathUtil::IsEqual(Magnitude(), 1.0f); }

	public:
		Point3D start_{ 0.0f,0.0f,0.0f };
		Vec3 freeVec_{0.0f,0.0f,0.0f};//不是向量终点，表示向量坐标
	};


	inline FixedVec3 operator*(float k, FixedVec3 fv)
	{
		return FixedVec3{ fv.start_, Vec3{k * fv.freeVec_.x_, k * fv.freeVec_.y_, k * fv.freeVec_.z_} };
	}

}

#endif

