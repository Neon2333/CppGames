#ifndef EULERANGLE_HPP
#define EULERANGLE_HPP
#include "Matrix.hpp"
#include "Quaternion.hpp"

namespace d3
{
	/// <summary>
	/// 欧拉角
	/// </summary>
	class EulerAngle
	{
	public:
		EulerAngle() = default;
		EulerAngle(float yaw, float pitch, float roll) :yaw_(yaw), pitch_(pitch), roll_(roll) {}
		EulerAngle(const EulerAngle& another)noexcept
		{
			yaw_ = another.yaw_;
			pitch_ = another.pitch_;
			roll_ = another.roll_;
		}
		EulerAngle& operator=(const EulerAngle& another)noexcept
		{
			if (this != &another)
			{
				yaw_ = another.yaw_;
				pitch_ = another.pitch_;
				roll_ = another.roll_;
			}
			return *this;
		}
		~EulerAngle() = default;


		/*****************************欧拉角、四元数、旋转矩阵的互换***********************/

		/// <summary>
		/// 以旋转矩阵计算欧拉角（计算从物体系到惯性系的欧拉角）
		/// </summary>
		/// <param name="mat"></param>
		void SetEulerAngleObject2Inertial(const d3::Matrix3x4& mat)
		{
			float sp = -mat.m23_;
			//万向锁处理
			if (mathUtil::IsEqual(sp, 1.0f))
			{
				yaw_ = atan2f(-mat.m31_, mat.m11_);
				pitch_ = mathUtil::C_PI * 0.5f * sp;	//sp决定符号
				roll_ = 0;
			}
			else
			{
				yaw_ = atan2f(mat.m13_, mat.m33_);
				pitch_ = asinf(-mat.m23_);
				roll_ = atan2f(mat.m21_, mat.m22_);
			}
		}	

		/// <summary>
		/// 以旋转矩阵设定欧拉角（计算从惯性系到物体系的欧拉角）
		/// </summary>
		/// <param name="matIner2Obj"></param>
		void SetEulerAngleInertial2Object(const d3::Matrix3x4& mat)
		{
			float sp = -mat.m32_;
			//万向锁处理
			if (mathUtil::IsEqual(sp, 1.0f))
			{
				yaw_ = atan2f(-mat.m13_, mat.m11_);
				pitch_ = mathUtil::C_PI * 0.5f * sp;	//sp决定符号
				roll_ = 0;
			}
			else
			{
				yaw_ = atan2f(mat.m31_, mat.m33_);
				pitch_ = asinf(-mat.m32_);
				roll_ = atan2f(mat.m12_, mat.m22_);
			}
		}

		/// <summary>
		/// 以四元数计算欧拉角（计算从物体系到惯性系的欧拉角）
		/// </summary>
		/// <param name="quaternion"></param>
		void SetEulerAngleObject2Inertial(const d3::Quaternion_& quaternion)
		{
			float sp = -2.0f * (quaternion.y_ * quaternion.z_ - quaternion.w_ * quaternion.x_);	 //sin(pitch)
			//判断万向锁
			if (mathUtil::IsBiggerEqual(sp, 1.0f))
			{
				//万向锁
				pitch_ = mathUtil::C_PIOver2 * sp;
				yaw_ = atan2(-quaternion.x_ * quaternion.z_ + quaternion.w_ * quaternion.y_, 0.5f - quaternion.y_ * quaternion.y_ - quaternion.z_ * quaternion.z_);
				roll_ = 0.0f;
			}
			else
			{
				//普通
				pitch_ = asin(sp);
				yaw_ = atan2(quaternion.x_ * quaternion.z_ + quaternion.w_ * quaternion.y_, 0.5f - quaternion.x_ * quaternion.x_ - quaternion.y_ * quaternion.y_);
				roll_ = atan2(quaternion.x_ * quaternion.y_ + quaternion.w_ * quaternion.z_, 0.5f - quaternion.x_ * quaternion.x_ - quaternion.z_ * quaternion.z_);
			}
		}

		/// <summary>
		/// 以四元数计算欧拉角（计算从惯性系到物体系的欧拉角）
		/// </summary>
		/// <param name="quaternionIner2Obj"></param>
		void SetEulerAngleInertial2Object(const d3::Quaternion_& quaternion)
		{
			//从物体系到惯性系的欧拉角和从惯性系到物体系的欧拉角在数值上是一样的，只是旋转轴相反，所以直接调用前一个函数计算即可
			SetEulerAngleObject2Inertial(quaternion);			
		}
		/*******************************************************************************/


		/// <summary>
		/// 将欧拉角规范化到限制范围内，保持表示唯一
		/// </summary>
		void Canonize()
		{
			pitch_ = mathUtil::WrapPi(pitch_);//初步限制到[-π, π]

			//限制到[-π/2, π/2]，同时yaw和roll加180度
			if (pitch_ < -mathUtil::C_PIOver2)
			{
				pitch_ = -mathUtil::C_PI - pitch_;	
			}
			else if (pitch_ > mathUtil::C_PIOver2)
			{
				pitch_ = mathUtil::C_PI - pitch_;
			}
			yaw_ += mathUtil::C_PI;
			roll_ += mathUtil::C_PI;

			//处理pitch_=±pi/2时的万向锁问题，此时yaw和roll的旋转轴重合，无法区分是绕哪个轴旋转，所以将roll的角度算在yaw上，保持表示唯一
			if (mathUtil::IsBigger(std::fabs(pitch_), mathUtil::C_PIOver2))
			{
				yaw_ += roll_;	//roll的角度算在yaw上
				roll_ = 0;
			}
			else
			{
				roll_ = mathUtil::WrapPi(roll_);	//yaw 和 roll 最终被规约到 [-π, π]，保持表示唯一
			}

			yaw_ = mathUtil::WrapPi(yaw_);
		}
public:
		float yaw_ = 0.0f;//绕y轴旋转的角度(rad)，也叫heading
		float pitch_ = 0.0f;//绕x轴旋转的角度(rad)
		float roll_ = 0.0f;//绕z轴旋转的角度(rad)，也叫bank
	};

}
#endif // !EULERANGLE_HPP


