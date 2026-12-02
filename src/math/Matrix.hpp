#ifndef MATRIX_HPP
#define MATRIX_HPP
#include <iostream>
#include <cassert>
#include <iomanip> //std::setprecison()
#include "MathUtil.hpp"
#include "Vec2.hpp"
#include "Vec3.hpp"
#include "Vec4.hpp"

namespace d3 { class EulerAngle; }//防止循环依赖，前置声明，include在Matrix.cpp中
namespace d3 { class Quaternion_; }

//数学库运算符设计原则：不改变原操作数，返回新操作数，除非是复合赋值运算符（+=、-=、*=等）
//非原地修改函数一律写成const函数
//数学库角度约定弧度制

namespace d2
{
	class Matrix2x3
	{
	public:
		Matrix2x3();
		Matrix2x3(float m11, float m12, float m21, float m22, float m31, float m32, float tx, float ty);
		Matrix2x3(const Matrix2x3& another)noexcept;
		Matrix2x3& operator=(const Matrix2x3& another)noexcept;
		
		//零矩阵
		Matrix2x3& Zero();
		bool IsZero()const;
		//identity matrix
		Matrix2x3& Identity();
		bool IsIdentity()const;
		//行列式
		float Det()const;
		//转置 
		Matrix2x3& Transpose();
		//逆阵
		Matrix2x3& Inverse();
		//打印	
		void printMatrix2x3()const;
				
		/******************************线性变换*****************************************/
		//设置为从物体系到惯性系的旋转矩阵	
		Matrix2x3& SetRotateMatObject2Inertial(float angleRad);
		//以当前矩阵作为旋转矩阵，以物体坐标系下坐标求惯性系下坐标（位置向量）
		d2::Vec2 Object2Inertial(const d2::Vec2& cordianteObj)const;
		//以当前矩阵作为旋转矩阵，以惯性系下坐标求物体坐标系下坐标(位置向量)
		d2::Vec2 Inertial2Object(const d2::Vec2& cordianteIner)const;
		//设置为缩放矩阵
		Matrix2x3& SetScaleMat(float kx, float ky);
		Matrix2x3& SetScaleMat(const d2::Vec2& scaleVec);
		//设置为水平投影矩阵
		Matrix2x3& SetProjectMat(mathUtil::Axis axis);
		
		// 设置为2d关于坐标轴的镜像矩阵
		Matrix2x3& SetReflectMat(mathUtil::Axis axis);
		// 设置为2d关于坐标轴的切边矩阵	
		Matrix2x3& SetSheerMat(mathUtil::Axis axis, float s);

		// 平移向量置0
		void SetZeroTranslation();

		// 设置平移向量，线性变换部分不变
		void SetTranslation(const d2::Vec2& translationVec);
		
		// 设置平移向量，线性变换部分置单位阵
		void SetupTranslation(const d2::Vec2& translationVec);
		

		// 获取平移向量
		Vec2 GetTranslationVec()const;
		/******************************************************************************/
	public:
		float m11_ = 0.0f, m12_ = 0.0f, tx_ = 0.0f;	//平移分量
		float m21_ = 0.0f, m22_ = 0.0f, ty_ = 0.0f;
		//float m31_=0.0f, m32_=0.0f, m33_=0.0f;	//缩放
	};

	//转置 
	extern Matrix2x3 Transpose(const Matrix2x3& mat);
	//数乘
	extern Matrix2x3 operator*(const Matrix2x3& mat, float lambda);
	extern Matrix2x3 operator*(const float lambda, const Matrix2x3& mat);
	extern Matrix2x3& operator*=(Matrix2x3& mat, float lambda);
	//矩阵加法
	extern Matrix2x3 operator+(const Matrix2x3 mat1, const Matrix2x3& mat2);
	extern Matrix2x3& operator+=(Matrix2x3& mat1, const Matrix2x3& mat2);
	///矩阵减法
	extern Matrix2x3 operator-(const Matrix2x3 mat1, const Matrix2x3& mat2);
	extern Matrix2x3& operator-=(Matrix2x3& mat1, const Matrix2x3& mat2);
	//向量乘矩阵
	extern Vec2 operator*(const d2::Vec2 v, const Matrix2x3& mat);
	extern Vec2& operator*=(d2::Vec2& v, const Matrix2x3& mat);
	extern Vec2 operator*(const Matrix2x3& mat, const d2::Vec2 v);
	//矩阵乘法
	extern Matrix2x3 operator*(const Matrix2x3& mat1, const Matrix2x3& mat2);
	extern Matrix2x3& operator*=(Matrix2x3& mat1, const Matrix2x3& mat2);
	//矩阵求逆
	extern Matrix2x3 Inverse(const Matrix2x3& mat);


	/// <summary>
	/// 3x3通用矩阵（2d）：相较于2x3特化矩阵，补齐了第3行齐次分量，可表达仿射与投影变换。
	/// 第3列(m13_/m23_)为平移分量；第3行(m31_/m32_)为投影分量；m33_为齐次项
	/// （仿射变换时m33_=1、第3行为0；投影变换时第3行非0、m33_=0）。
	/// 配合isPoint标志可区分点(平移生效)与方向(平移不生效)。
	/// </summary>
	class Matrix3x3
	{
	public:
		Matrix3x3();
		Matrix3x3(float m11, float m12, float m13,
			float m21, float m22, float m23,
			float m31, float m32, float m33);
		Matrix3x3(const Matrix3x3& another)noexcept;
		Matrix3x3& operator=(const Matrix3x3& another)noexcept;

		//零矩阵
		Matrix3x3& Zero();
		bool IsZero()const;
		//单位矩阵（线性、平移、投影分量全部重置）
		Matrix3x3& Identity();
		bool IsIdentity()const;
		//行列式
		float Det()const;
		//转置（整个3x3，含平移与投影分量）
		Matrix3x3& Transpose();
		//求逆（通用3x3）
		Matrix3x3& Inverse();
		//打印
		void printMatrix3x3()const;


		/*****************************线性变换******************************************/
		//设置为从物体系到惯性系的旋转矩阵，平移分量置0
		Matrix3x3& SetRotateMatObject2Inertial(float angleRad);
		Matrix3x3& SetRotateMatInertial2Object(float angleRad);

		//当前矩阵作为变换矩阵，物体系下坐标到惯性系下坐标（isPoint=true按点变换，平移生效；否则按方向变换，平移不生效）
		Vec2 Object2Inertial(const Vec2& cordinateObj, bool isPoint = false)const;
		//当前矩阵作为变换矩阵，惯性系下坐标到物体系下坐标（isPoint=true按点变换，平移生效；否则按方向变换，平移不生效）
		Vec2 Inertial2Object(const Vec2& cordinateIner, bool isPoint = false)const;

		//设置为缩放矩阵
		Matrix3x3& SetScaleMat(float kx, float ky);
		Matrix3x3& SetScaleMat(const d2::Vec2& scaleVec);

		//设置为水平投影矩阵（投影到某坐标轴）
		Matrix3x3& SetProjectMat(mathUtil::Axis axis);

		//设置为2d关于坐标轴的镜像矩阵
		Matrix3x3& SetReflectMat(mathUtil::Axis axis);
		//设置为2d切变矩阵（与3d Matrix4x4约定一致：用基准轴切变另一轴）
		Matrix3x3& SetSheerMat(mathUtil::Axis axis, float s);
		/*****************************************************************************/


		/*****************************平移变换******************************************/
		//平移向量置0
		void SetZeroTranslation();
		//设置平移向量，线性变换部分不变
		void SetTranslation(const d2::Vec2& translationVec);
		//设置平移向量，线性变换部分置单位阵
		void SetupTranslation(const d2::Vec2& translationVec);
		//获取平移向量
		Vec2 GetTranslationVec()const;
		/*****************************************************************************/


		/*****************************与2x3特化矩阵互转*********************************/
		//由2x3矩阵设置当前矩阵（补全为仿射矩阵：平移取自第3列，第3行置0，m33_=1）
		Matrix3x3& SetFromMatrix2x3(const Matrix2x3& mat);
		//取当前矩阵的2x3部分（丢弃第3行投影分量）
		Matrix2x3 ToMatrix2x3()const;
		/*****************************************************************************/

	public:
		float m11_ = 0.0f, m12_ = 0.0f, m13_ = 0.0f;	//m13_为x方向平移
		float m21_ = 0.0f, m22_ = 0.0f, m23_ = 0.0f;	//m23_为y方向平移
		float m31_ = 0.0f, m32_ = 0.0f, m33_ = 0.0f;	//第3行投影分量，m33_为齐次项
	};


	//转置
	extern Matrix3x3 Transpose(const Matrix3x3& mat);
	//数乘
	extern Matrix3x3 operator*(const Matrix3x3& mat, float lambda);
	extern Matrix3x3 operator*(const float lambda, const Matrix3x3& mat);
	extern Matrix3x3& operator*=(Matrix3x3& mat, float lambda);
	//矩阵加法
	extern Matrix3x3 operator+(const Matrix3x3 mat1, const Matrix3x3& mat2);
	extern Matrix3x3& operator+=(Matrix3x3& mat1, const Matrix3x3& mat2);
	//矩阵减法
	extern Matrix3x3 operator-(const Matrix3x3 mat1, const Matrix3x3& mat2);
	extern Matrix3x3& operator-=(Matrix3x3& mat1, const Matrix3x3& mat2);
	//向量乘矩阵（视作方向，平移不生效）
	extern Vec2 operator*(const d2::Vec2 v, const Matrix3x3& mat);	//行向量左乘矩阵
	extern Vec2& operator*=(d2::Vec2& v, const Matrix3x3& mat);
	extern Vec2 operator*(const Matrix3x3& mat, const d2::Vec2 v);	//矩阵右乘列向量
	//矩阵乘法
	extern Matrix3x3 operator*(const Matrix3x3& mat1, const Matrix3x3& mat2);
	extern Matrix3x3& operator*=(Matrix3x3& mat1, const Matrix3x3& mat2);
	//矩阵求逆
	extern Matrix3x3 Inverse(const Matrix3x3& mat);
	
}


namespace d3
{
	class Matrix3x4
	{
	public:
		Matrix3x4();
		Matrix3x4(float m11, float m12, float m13,
			float m21, float m22, float m23,
			float m31, float m32, float m33, 
			float tx, float ty, float tz);
		Matrix3x4(const Matrix3x4& another)noexcept;
		Matrix3x4& operator=(const Matrix3x4& another)noexcept;

		//零矩阵
		Matrix3x4& Zero();
		bool IsZero()const;
		//identity matrix（线性变换部分）
		//单位矩阵
		Matrix3x4& Identity();
		bool IsIdentity()const;
		//行列式
		float Det()const;
		//转置 
		Matrix3x4& Transpose();
		//求逆
		Matrix3x4& Inverse();
		//打印	
		void printMatrix3x4()const;
				

		/*****************************欧拉角、四元数、旋转矩阵的互换***********************/
		//以欧拉角设置旋转矩阵，平移分量置0
		void SetRotateMatObject2Inertial(const d3::EulerAngle& eulerAngle);
		void SetRotateMatInertial2Object(const d3::EulerAngle& eulerAngle);
		//以四元数设置旋转矩阵，平移分量置0
		void SetRotateMatObject2Inertial(const d3::Quaternion_& quaternion);
		void SetRotateMatInertial2Object(const d3::Quaternion_& quaternion);
		/*****************************************************************************/


		/*****************************线性变换******************************************/
		//当前矩阵设置为旋转矩阵（绕坐标轴）
		Matrix3x4& SetRotateMatObject2Inertial(mathUtil::Axis rotateAxis, float angleRad);
		//TODO:获取旋转矩阵（绕任意直线）
		//Matrix3x4& SetRotateMatObject2Inertial(const d3::Point& pointLine, const d3::Vec3& dirVecNorm, float theta);

		//当前矩阵作为旋转矩阵，物体系下坐标到惯性系下坐标
		Vec3 Object2Inertial(const Vec3& cordinateObj)const;
		//当前矩阵作为旋转矩阵，惯性系下坐标到物体系下坐标
		Vec3 Inertial2Object(const Vec3& cordinateIner)const;

		//设置为缩放矩阵
		Matrix3x4& SetScaleMat(float kx, float ky, float kz);
		Matrix3x4& SetScaleMat(const d3::Vec3& scaleVec);

		// 设置为过O点任意平面上的水平投影矩阵
		Matrix3x4& SetProjectMat(const d3::Vec3& normVec);
		// 设置为在坐标平面上的水平投影矩阵
		Matrix3x4& SetProjectMat(mathUtil::CoordinatePlane plane);

		// 设置为3d过O点的任意平面的镜像矩阵
		Matrix3x4& SetReflectMat(const d3::Vec3& normVec);
		// 设置为关于某坐标的镜像矩阵(某个坐标变为相反数)
		Matrix3x4& SetReflectMat(const mathUtil::Axis axis, float k);
		
		// 设置为切变矩阵
		Matrix3x4& SetSheerMat(mathUtil::Axis axis, float s, float t);
		/*****************************************************************************/


		/*****************************平移变换******************************************/
		// 平移向量置0
		void SetZeroTranslation();
		// 设置平移向量，线性变换部分不变
		void SetTranslation(const d3::Vec3& translationVec);
		// 设置平移向量，线性变换部分置单位阵
		void SetupTranslation(const d3::Vec3& translationVec);
		// 获取平移向量
		Vec3 GetTranslationVec()const;
		/*****************************************************************************/
		
	public:
		float m11_=0, m12_=0, m13_=0, tx_=0;	//第4列平移分量
		float m21_=0, m22_=0, m23_=0, ty_=0;
		float m31_=0, m32_=0, m33_=0, tz_=0;
		//float m41_=0, m42_=0, m43_=0, m44_=0;	//缩放
	};


	//转置 
	extern Matrix3x4 Transpose(const Matrix3x4& mat);
	//数乘
	extern Matrix3x4 operator*(const Matrix3x4& mat, float lambda);
	extern Matrix3x4 operator*(const float lambda, const Matrix3x4& mat);
	extern Matrix3x4& operator*=(Matrix3x4& mat, float lambda);
	//矩阵加法
	extern Matrix3x4 operator+(const Matrix3x4 mat1, const Matrix3x4& mat2);
	extern Matrix3x4& operator+=(Matrix3x4& mat1, const Matrix3x4& mat2);
	///矩阵减法
	extern Matrix3x4 operator-(const Matrix3x4 mat1, const Matrix3x4& mat2);
	extern Matrix3x4& operator-=(Matrix3x4& mat1, const Matrix3x4& mat2);
	//向量乘矩阵
	extern d3::Vec3 operator*(const d3::Vec3 v, const Matrix3x4& mat);//行向量左乘矩阵
	extern d3::Vec3& operator*=(d3::Vec3& v, const Matrix3x4& mat);
	extern d3::Vec3 operator*(const Matrix3x4& mat, const d3::Vec3 v);//矩阵右乘列向量
	//矩阵乘法
	extern Matrix3x4 operator*(const Matrix3x4& mat1, const Matrix3x4& mat2);
	extern Matrix3x4& operator*=(Matrix3x4& mat1, const Matrix3x4& mat2);
	//矩阵求逆
	extern Matrix3x4 Inverse(const Matrix3x4& mat);



	/// <summary>
	/// 4x4通用矩阵（3d）：相较于3x4特化矩阵，补齐了第4行齐次分量，可表达仿射与投影变换。
	/// 第4列(m14_/m24_/m34_)为平移分量；第4行(m41_/m42_/m43_)为投影分量；m44_为齐次项
	/// （仿射变换时m44_=1、第4行为0；投影变换时第4行非0、m44_=0）。
	/// 配合Vec4的w分量可区分点(w=1，平移生效)与方向(w=0，平移不生效)。
	/// </summary>
	class Matrix4x4
	{
	public:
		Matrix4x4();
		Matrix4x4(float m11, float m12, float m13, float m14,
			float m21, float m22, float m23, float m24,
			float m31, float m32, float m33, float m34,
			float m41, float m42, float m43, float m44);
		Matrix4x4(const Matrix4x4& another)noexcept;
		Matrix4x4& operator=(const Matrix4x4& another)noexcept;

		//零矩阵
		Matrix4x4& Zero();
		bool IsZero()const;
		//单位矩阵（线性、平移、投影分量全部重置）
		Matrix4x4& Identity();
		bool IsIdentity()const;
		//行列式
		float Det()const;
		//转置（整个4x4，含平移与投影分量）
		Matrix4x4& Transpose();
		//求逆（通用4x4）
		Matrix4x4& Inverse();
		//打印
		void printMatrix4x4()const;


		/*****************************欧拉角、四元数、旋转矩阵的互换***********************/
		//以欧拉角设置旋转矩阵（物体系->惯性系），平移分量置0
		void SetRotateMatObject2Inertial(const d3::EulerAngle& eulerAngle);
		void SetRotateMatInertial2Object(const d3::EulerAngle& eulerAngle);
		//以四元数设置旋转矩阵（物体系->惯性系），平移分量置0
		void SetRotateMatObject2Inertial(const d3::Quaternion_& quaternion);
		void SetRotateMatInertial2Object(const d3::Quaternion_& quaternion);
		/*****************************************************************************/


		/*****************************线性变换******************************************/
		//当前矩阵设置为绕某坐标轴的旋转矩阵，平移分量置0
		Matrix4x4& SetRotateMatObject2Inertial(mathUtil::Axis rotateAxis, float angleRad);

		//当前矩阵作为变换矩阵，物体系下齐次坐标到惯性系下坐标（w参与平移）
		Vec4 Object2Inertial(const Vec4& cordinateObj)const;
		//当前矩阵作为变换矩阵，物体系下坐标到惯性系下坐标（isPoint=true按点变换，平移生效；否则按方向变换，平移不生效）
		Vec3 Object2Inertial(const Vec3& cordinateObj, bool isPoint = false)const;
		//当前矩阵作为变换矩阵，惯性系下齐次坐标到物体系下坐标
		Vec4 Inertial2Object(const Vec4& cordinateIner)const;
		//当前矩阵作为变换矩阵，惯性系下坐标到物体系下坐标（isPoint=true按点变换，平移生效；否则按方向变换，平移不生效）
		Vec3 Inertial2Object(const Vec3& cordinateIner, bool isPoint = false)const;

		//设置为缩放矩阵
		Matrix4x4& SetScaleMat(float kx, float ky, float kz);
		Matrix4x4& SetScaleMat(const d3::Vec3& scaleVec);

		//设置为过O点任意平面上的水平投影矩阵
		Matrix4x4& SetProjectMat(const d3::Vec3& normVec);
		//设置为在坐标平面上的水平投影矩阵
		Matrix4x4& SetProjectMat(mathUtil::CoordinatePlane plane);

		//设置为3d过O点的任意平面的镜像矩阵
		Matrix4x4& SetReflectMat(const d3::Vec3& normVec);
		//设置为关于某坐标的镜像矩阵(某个坐标变为相反数)
		Matrix4x4& SetReflectMat(const mathUtil::Axis axis, float k);

		//设置为切变矩阵
		Matrix4x4& SetSheerMat(mathUtil::Axis axis, float s, float t);
		/*****************************************************************************/


		/*****************************平移变换******************************************/
		//平移向量置0
		void SetZeroTranslation();
		//设置平移向量，线性变换部分不变
		void SetTranslation(const d3::Vec3& translationVec);
		//设置平移向量，线性变换部分置单位阵
		void SetupTranslation(const d3::Vec3& translationVec);
		//获取平移向量
		Vec3 GetTranslationVec()const;
		/*****************************************************************************/


		/*****************************与3x4特化矩阵互转*********************************/
		//由3x4矩阵设置当前矩阵（补全为仿射矩阵：平移取自第4列，第4行置0，m44_=1）
		Matrix4x4& SetFromMatrix3x4(const Matrix3x4& mat);
		//取当前矩阵的3x4部分（丢弃第4行投影分量）
		Matrix3x4 ToMatrix3x4()const;
		/*****************************************************************************/

	public:
		float m11_ = 0.0f, m12_ = 0.0f, m13_ = 0.0f, m14_ = 0.0f;	//m14_为x方向平移
		float m21_ = 0.0f, m22_ = 0.0f, m23_ = 0.0f, m24_ = 0.0f;	//m24_为y方向平移
		float m31_ = 0.0f, m32_ = 0.0f, m33_ = 0.0f, m34_ = 0.0f;	//m34_为z方向平移
		float m41_ = 0.0f, m42_ = 0.0f, m43_ = 0.0f, m44_ = 0.0f;	//第4行投影分量，m44_为齐次项
	};


	//转置
	extern Matrix4x4 Transpose(const Matrix4x4& mat);
	//数乘
	extern Matrix4x4 operator*(const Matrix4x4& mat, float lambda);
	extern Matrix4x4 operator*(const float lambda, const Matrix4x4& mat);
	extern Matrix4x4& operator*=(Matrix4x4& mat, float lambda);
	//矩阵加法
	extern Matrix4x4 operator+(const Matrix4x4 mat1, const Matrix4x4& mat2);
	extern Matrix4x4& operator+=(Matrix4x4& mat1, const Matrix4x4& mat2);
	//矩阵减法
	extern Matrix4x4 operator-(const Matrix4x4 mat1, const Matrix4x4& mat2);
	extern Matrix4x4& operator-=(Matrix4x4& mat1, const Matrix4x4& mat2);
	//齐次向量乘矩阵（w参与平移）
	extern Vec4 operator*(const Vec4 v, const Matrix4x4& mat);	//行向量左乘矩阵
	extern Vec4& operator*=(Vec4& v, const Matrix4x4& mat);
	extern Vec4 operator*(const Matrix4x4& mat, const Vec4 v);	//矩阵右乘列向量
	//3d向量乘矩阵（视作方向，w=0，平移不生效，与Matrix3x4行为一致）
	extern Vec3 operator*(const Vec3 v, const Matrix4x4& mat);
	extern Vec3 operator*(const Matrix4x4& mat, const Vec3 v);
	//矩阵乘法
	extern Matrix4x4 operator*(const Matrix4x4& mat1, const Matrix4x4& mat2);
	extern Matrix4x4& operator*=(Matrix4x4& mat1, const Matrix4x4& mat2);
	//矩阵求逆
	extern Matrix4x4 Inverse(const Matrix4x4& mat);
}


#endif
