#ifndef QUATERNION_HPP
#define QUATERNION_HPP
#include "MathUtil.hpp"
#include "Matrix.hpp"

namespace d3 { class EulerAngle; }	//欧拉角前置声明

namespace d3
{
	/// <summary>
	/// 四元数
	/// </summary>
	class Quaternion_
	{
	public:
		Quaternion_();
		Quaternion_(float w, float x, float y, float z);
		Quaternion_(const Quaternion_& another)noexcept;
		Quaternion_& operator=(const Quaternion_& another)noexcept;
		~Quaternion_();


		/***********************************欧拉角、四元数、旋转矩阵的互换**************************************/
		// 从旋转矩阵到旋转四元数
		void SetRotateQuaternionObject2Inertial(const d3::Matrix3x4& rotateMat);
		void SetRotateQuaternionInertial2Object(const d3::Matrix3x4& rotateMat);
		// 从欧拉角到四元数
		void SetRotateQuaternionObject2Inertial(const d3::EulerAngle& eulerAngle);
		void SetRotateQuaternionInertial2Object(const d3::EulerAngle& eulerAngle);
		/*******************************************************************************************/

		// 绕指定轴旋转指定角度的四元数，旋转方向遵循右手系，旋转轴为正时逆时针旋转，为负时顺时针旋转
		void SetRotateQuaternionObject2Inertial(const mathUtil::Axis axis, float angleRad);

		// 绕任意轴旋转指定角度的四元数，旋转方向遵循右手系，旋转轴为正时逆时针旋转，为负时顺时针旋转
		void SetRotateQuaternionObject2Inertial(const d3::Vec3& dirVecNorm, float angleRad);

		// 由当前四元数获取旋转角（弧度制）
		float GetRoatateAngleRad()const;

		// 获取旋转轴的单位方向向量
		d3::Vec3 GetRotateAxisDirVecNorm()const;

		// 设定为单位四元数
		Quaternion_& SetIndentity();

		// 获取单位四元数 
		static const Quaternion_& GetIndentity();

		// 四元数的模 
		float Magnitude()const;

		// 规范化（模长置1），旋转四元数必须是单位四元数，否则会导致旋转变形
		void Normalize();

		// 数乘
		Quaternion_ operator*(float k)const;

		// 叉乘（旋转叠加为右乘的叉乘公式），p=q_{-1}pq
		Quaternion_ operator*(const Quaternion_& quaternion)const;
		Quaternion_& operator*=(const Quaternion_& quaternion);

		// 点乘
		float DotProduct(const Quaternion_& quaternion)const;
		
		// 共轭四元数，模不变，旋转方向相反
		Quaternion_ Conjugate()const;

		// 求逆
		Quaternion_ Inverse()const;

		// 四元数的差，表示两个四元数的角度差：a/b=a^{-1}*b
		Quaternion_ operator/(const Quaternion_& another)const;

		// 四元数的幂
		Quaternion_ Pow(float component)const;

		//四元数的旋转插值
		Quaternion_ Slerp(const Quaternion_& qEng, float t)const;	//球面线性插值

	public:
		float w_=0.0f, x_=0.0f, y_=0.0f, z_=0.0f;
	};


	// 数乘
	extern Quaternion_ operator*(float k, Quaternion_ q);
}

#endif
