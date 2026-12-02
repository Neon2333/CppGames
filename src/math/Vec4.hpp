#ifndef VEC4_HPP
#define VEC4_HPP
#include <iostream>
#include <iomanip>
#include <cassert>
#include "Vec3.hpp"

namespace d3
{
	/// <summary>
	/// 4d齐次坐标（点/向量），w分量用于区分点(w=1，平移生效)与方向(w=0，平移不生效)，
	/// 并为4x4通用矩阵的仿射/投影变换提供齐次分量
	/// </summary>
	class Vec4
	{
	public:
		Vec4() = default;
		Vec4(float x, float y, float z, float w):x_(x),y_(y),z_(z),w_(w){}
		Vec4(const d3::Vec3& vec3, float w):x_(vec3.x_),y_(vec3.y_),z_(vec3.z_),w_(w){}
		~Vec4() = default;

		//由3d点构造齐次点（w=1），经4x4矩阵变换时平移分量生效
		static Vec4 FromPoint(const d3::Point3D& point)
		{
			return Vec4{ point.x_, point.y_, point.z_, 1.0f };
		}
		//由3d方向向量构造齐次方向（w=0），经4x4矩阵变换时平移分量不生效
		static Vec4 FromVector(const d3::Vec3& vec)
		{
			return Vec4{ vec.x_, vec.y_, vec.z_, 0.0f };
		}

		//取xyz分量（不做透视除法）
		d3::Vec3 ToVec3()const
		{
			return d3::Vec3{ x_, y_, z_ };
		}

		//透视除法：xyz均除以w，w置1；w为0时不做除法，直接返回
		Vec4& HomogeneousDivide()
		{
			if (!mathUtil::IsZero(w_))
			{
				float oneOverW = 1.0f / w_;
				x_ *= oneOverW;
				y_ *= oneOverW;
				z_ *= oneOverW;
				w_ = 1.0f;
			}
			return *this;
		}

		//等号
		bool operator==(const Vec4& another)const
		{
			return x_ == another.x_ && y_ == another.y_ && z_ == another.z_ && w_ == another.w_;
		}
		//取反
		Vec4 operator-()const
		{
			return Vec4{ -x_,-y_,-z_,-w_ };
		}
		//加法
		Vec4 operator+(const Vec4& another)const
		{
			return Vec4{ x_ + another.x_, y_ + another.y_, z_ + another.z_, w_ + another.w_ };
		}
		Vec4& operator+=(const Vec4& another)
		{
			x_ += another.x_;
			y_ += another.y_;
			z_ += another.z_;
			w_ += another.w_;
			return *this;
		}
		//减法
		Vec4 operator-(const Vec4& another)const
		{
			return Vec4{ x_ - another.x_, y_ - another.y_, z_ - another.z_, w_ - another.w_ };
		}
		Vec4& operator-=(const Vec4& another)
		{
			x_ -= another.x_;
			y_ -= another.y_;
			z_ -= another.z_;
			w_ -= another.w_;
			return *this;
		}
		//数乘
		Vec4 operator*(float k)const
		{
			return Vec4{ k * x_, k * y_, k * z_, k * w_ };
		}
		Vec4& operator*=(float k)
		{
			x_ *= k;
			y_ *= k;
			z_ *= k;
			w_ *= k;
			return *this;
		}
		//点积
		float DotProduct(const Vec4& another)const
		{
			return x_ * another.x_ + y_ * another.y_ + z_ * another.z_ + w_ * another.w_;
		}
		//模长
		float Magnitude()const
		{
			return sqrt(x_ * x_ + y_ * y_ + z_ * z_ + w_ * w_);
		}
		//单位化
		Vec4& Normalize()
		{
			float oneOverMag = 1.0f / Magnitude();
			x_ *= oneOverMag;
			y_ *= oneOverMag;
			z_ *= oneOverMag;
			w_ *= oneOverMag;
			return *this;
		}
		//是否是单位向量
		bool IsNormlized()const { return mathUtil::IsEqual(Magnitude(), 1.0f); }
		//打印
		void PrintVec4()const
		{
			std::cout << std::fixed << std::setprecision(3) << std::showpos;
			std::cout << "|" << x_ << "|\n|" << y_ << "|\n|" << z_ << "|\n|" << w_ << "|\n\n";
		}

	public:
		float x_ = 0.0f;
		float y_ = 0.0f;
		float z_ = 0.0f;
		float w_ = 0.0f;
	};

	//数乘
	inline Vec4 operator*(float k, const Vec4& v)
	{
		return Vec4{ k * v.x_, k * v.y_, k * v.z_, k * v.w_ };
	}
}

#endif // !VEC4_HPP
