#include "Matrix.hpp"
#include "EulerAngle.hpp"
#include "Quaternion.hpp"

namespace d2
{
	Matrix2x3::Matrix2x3() = default;
	Matrix2x3::Matrix2x3(float m11, float m12, float m21, float m22, float m31, float m32, float tx, float ty):
		m11_(m11), m12_(m12),
		m21_(m21), m22_(m22),
		tx_(tx), ty_(ty)
	{}

	Matrix2x3::Matrix2x3(const Matrix2x3& another)noexcept
	{
		m11_ = another.m11_; m12_ = another.m12_; 
		m21_ = another.m21_; m22_ = another.m22_; 
		tx_ = another.tx_; ty_ = another.ty_;
	}

	Matrix2x3& Matrix2x3::operator=(const Matrix2x3& another)noexcept
	{
		if (this == &another) return *this;
		m11_ = another.m11_; m12_ = another.m12_; 
		m21_ = another.m21_; m22_ = another.m22_; 
		tx_ = another.tx_; ty_ = another.ty_;
		return *this;
	}

	//零矩阵
	Matrix2x3& Matrix2x3::Matrix2x3::Zero()
	{
		m11_ = m12_ = 0.0f;
		m21_ = m22_ = 0.0f;
		tx_ = ty_ = 0.0f;
		return *this;
	}

	bool Matrix2x3::IsZero() const
	{
		return mathUtil::IsZero(m11_) &&
			mathUtil::IsZero(m12_) &&
			mathUtil::IsZero(m21_) &&
			mathUtil::IsZero(m22_);
	}

	//identity matrix
	Matrix2x3& Matrix2x3::Identity()
	{
		m11_ = m22_ = 1.0f;
		m12_ = m21_ = 0.0f;
		tx_ = ty_ = 0.0f;	//平移分量一并重置
		return *this;
	}
	bool Matrix2x3::IsIdentity() const
	{
		return mathUtil::IsEqual(m11_, 1.0f) &&
			mathUtil::IsZero(m12_) &&
			mathUtil::IsZero(m21_) &&
			mathUtil::IsEqual(m22_, 1.0f) &&
			mathUtil::IsZero(tx_) &&
			mathUtil::IsZero(ty_);
	}


	//行列式
	float Matrix2x3::Det()const
	{
		return m11_ * m22_ - m12_ * m21_;
	}
	
	//转置 
	Matrix2x3& Matrix2x3::Transpose()
	{
		float tmp;
		tmp = m12_; m12_ = m21_; m21_ = tmp;
		return *this;
	}

	//逆阵
	Matrix2x3& Matrix2x3::Inverse()
	{
		float det = Det();
		assert(!mathUtil::IsZero(det) && "det==0");//det非0
		float oneOverDet = 1.0f / det;
		float tmp;
		tmp = m11_; m11_ = m22_ * oneOverDet; m22_ = tmp * oneOverDet;
		m12_ = -m12_ * oneOverDet;
		m21_ = -m21_ * oneOverDet;
		return *this;
	}


	//打印	
	void Matrix2x3::printMatrix2x3()const
	{
		std::cout << std::fixed << std::setprecision(3) << std::showpos;
		std::cout << "|" << m11_ << " " << m12_ << " " << tx_ << "|\n"
			<< "|" << m21_ << " " << m22_ << " " << ty_ << "|\n";
	}
	
	//设置为从物体系到惯性系的旋转矩阵（从惯性系到物体系，取转置）	
	Matrix2x3& Matrix2x3::SetRotateMatObject2Inertial(float angleRad)
	{
		float sinTheta;
		float cosTheta;
		mathUtil::SinCos(&sinTheta, &cosTheta, angleRad);
		m11_ = cosTheta; m12_ = -sinTheta;
		m21_ = sinTheta; m22_ = cosTheta;
		return *this;
	}

	//以当前矩阵作为旋转矩阵，以物体坐标系下坐标求惯性系下坐标（位置向量）
	d2::Vec2 Matrix2x3::Object2Inertial(const d2::Vec2& cordinateObj) const
	{
		return (*this) * cordinateObj;
	}

	//以当前矩阵作为旋转矩阵，以惯性系下坐标求物体坐标系下坐标(位置向量)
	d2::Vec2 Matrix2x3::Inertial2Object(const d2::Vec2& cordinateIner) const
	{
		auto mat = d2::Transpose(*this);
		return mat * cordinateIner;
	}

	//获取缩放矩阵
	Matrix2x3& Matrix2x3::SetScaleMat(float kx, float ky)
	{
		m11_ = kx; m12_ = 0;
		m21_ = 0; m22_ = ky;
		return *this;
	}
	//设置为缩放矩阵
	Matrix2x3& Matrix2x3::SetScaleMat(const d2::Vec2& scaleVec)
	{
		m11_ = scaleVec.x_; m12_ = 0; 
		m21_ = 0; m22_ =scaleVec.y_; 
		return *this;
	}

	//获取水平投影矩阵
	Matrix2x3& Matrix2x3::SetProjectMat(mathUtil::Axis axis)
	{
		switch (axis)
		{
		case mathUtil::Axis::x:
			m11_ = 1; m12_ = 0; 
			m21_ = 0; m22_ = 0; 
			break;
		case mathUtil::Axis::y: 
			m11_ = 0; m12_ = 0; 
			m21_ = 0; m22_ = 1; 
			break;
		default:	assert(false);
		}
		return *this;
	}

	/// <summary>
	/// 获取2d关于坐标轴的镜像矩阵
	/// </summary>
	/// <param name="axis"></param>
	/// <returns></returns>
	Matrix2x3& Matrix2x3::SetReflectMat(mathUtil::Axis axis)
	{
		switch (axis)
		{
		case mathUtil::Axis::x:
			m11_ = 1; m12_ = 0;
			m21_ = 0; m22_ = -1;
			break;
		case mathUtil::Axis::y:
			m11_ = -1; m12_ = 0;
			m21_ = 0; m22_ = 1;
			break;
		default:	assert(false);
		}
		return *this;
	}

	/// <summary>
	/// 获取2d关于坐标轴的切边矩阵	
	/// </summary>
	/// <param name="axis"></param>
	/// <param name="s"></param>
	/// <returns></returns>
	Matrix2x3& Matrix2x3::SetSheerMat(mathUtil::Axis axis, float s)
	{
		//先置单位阵的线性部分，再按切变方向填入非对角元（约定与Matrix3x3/Matrix4x4一致）
		m11_ = 1; m12_ = 0;
		m21_ = 0; m22_ = 1;
		switch (axis)
		{
		case mathUtil::Axis::x:	//用x切变y：y'=y+s*x
			m21_ = s;
			break;
		case mathUtil::Axis::y:	//用y切变x：x'=x+s*y
			m12_ = s;
			break;
		default:	assert(false);
		}
		return *this;
	}


	/// <summary>
	/// 平移向量置0
	/// </summary>
	void Matrix2x3::SetZeroTranslation()
	{
		tx_ = ty_ = 0;
	}


	/// <summary>
	/// 设置平移向量，线性变换部分不变
	/// </summary>
	/// <param name="translationVec"></param>
	void Matrix2x3::SetTranslation(const d2::Vec2& translationVec)
	{
		tx_ = translationVec.x_;
		ty_ = translationVec.y_;
	}

	/// <summary>
	/// 设置平移向量，线性变换部分置单位阵
	/// </summary>
	/// <param name="translationVec"></param>
	void Matrix2x3::SetupTranslation(const d2::Vec2& translationVec)
	{
		m11_ = m22_ = 1;
		m12_ = m21_ = 0;
		tx_ = translationVec.x_;
		ty_ = translationVec.y_;
	}


	/// <summary>
	/// 获取平移向量
	/// </summary>
	/// <returns></returns>
	Vec2 Matrix2x3::GetTranslationVec() const
	{
		return Vec2(tx_,ty_);
	}

	//转置 
	Matrix2x3 Transpose(const Matrix2x3& mat)
	{
		Matrix2x3 matTmp;
		matTmp.m11_ = mat.m11_; matTmp.m12_ = mat.m21_; 
		matTmp.m21_ = mat.m12_; matTmp.m22_ = mat.m22_; 
		return matTmp;
	}

	//数乘
	Matrix2x3 operator*(const Matrix2x3& mat, float lambda)
	{
		Matrix2x3 matTmp;
		matTmp.m11_ = lambda * mat.m11_; matTmp.m12_ = lambda * mat.m12_; 
		matTmp.m21_ = lambda * mat.m21_; matTmp.m22_ = lambda * mat.m22_; 
		return matTmp;
	}
	Matrix2x3 operator*(const float lambda, const Matrix2x3& mat)
	{
		Matrix2x3 matTmp;
		matTmp.m11_ = lambda * mat.m11_; matTmp.m12_ = lambda * mat.m12_; 
		matTmp.m21_ = lambda * mat.m21_; matTmp.m22_ = lambda * mat.m22_; 
		return matTmp;
	}
	Matrix2x3& operator*=(Matrix2x3& mat, float lambda)
	{
		mat = mat * lambda;
		return mat;
	}


	//矩阵加法
	Matrix2x3 operator+(const Matrix2x3 mat1, const Matrix2x3& mat2)
	{
		Matrix2x3 tmp;
		tmp.m11_ = mat1.m11_ + mat2.m11_; tmp.m12_ = mat1.m12_ + mat2.m12_; 
		tmp.m21_ = mat1.m21_ + mat2.m21_; tmp.m22_ = mat1.m22_ + mat2.m22_; 
		return tmp;
	}
	Matrix2x3& operator+=(Matrix2x3& mat1, const Matrix2x3& mat2)
	{
		mat1 = mat1 + mat2;
		return mat1;
	}


	///矩阵减法
	Matrix2x3 operator-(const Matrix2x3 mat1, const Matrix2x3& mat2)
	{
		Matrix2x3 tmp;
		tmp.m11_ = mat1.m11_ - mat2.m11_; tmp.m12_ = mat1.m12_ - mat2.m12_; 
		tmp.m21_ = mat1.m21_ - mat2.m21_; tmp.m22_ = mat1.m22_ - mat2.m22_; 
		return tmp;
	}
	Matrix2x3& operator-=(Matrix2x3& mat1, const Matrix2x3& mat2)
	{
		mat1 = mat1 - mat2;
		return mat1;
	}

	//向量乘矩阵
	Vec2 operator*(const d2::Vec2 v, const Matrix2x3& mat)
	{
		Vec2 tmp;
		tmp.x_ = v.x_ * mat.m11_ + v.y_ * mat.m21_;
		tmp.y_ = v.x_ * mat.m12_ + v.y_ * mat.m22_;
		return tmp;
	}
	Vec2& operator*=(d2::Vec2& v, const Matrix2x3& mat)
	{
		v = v * mat;
		return v;
	}
	Vec2 operator*(const Matrix2x3& mat, const d2::Vec2 v) 
	{
		Vec2 tmp;
		tmp.x_ = mat.m11_ * v.x_ + mat.m12_ * v.y_;
		tmp.y_ = mat.m21_ * v.x_ + mat.m22_ * v.y_;
		return tmp;
	}


	//矩阵乘法
	Matrix2x3 operator*(const Matrix2x3& mat1, const Matrix2x3& mat2)
	{
		Matrix2x3 tmp;
		tmp.m11_ = mat1.m11_ * mat2.m11_ + mat1.m12_ * mat2.m21_;
		tmp.m12_ = mat1.m11_ * mat2.m12_ + mat1.m12_ * mat2.m22_;
		tmp.m21_ = mat1.m21_ * mat2.m11_ + mat1.m22_ * mat2.m21_;
		tmp.m22_ = mat1.m21_ * mat2.m12_ + mat1.m22_ * mat2.m22_;
		return tmp;
	}
	Matrix2x3& operator*=(Matrix2x3& mat1, const Matrix2x3& mat2)
	{
		mat1 = mat1 * mat2;
		return mat1;
	}

	//矩阵求逆
	Matrix2x3 Inverse(const Matrix2x3& mat)
	{
		float det = mat.Det();
		assert(!mathUtil::IsZero(det) && "det==0");//det非0
		float oneOverDet = 1 / det;
		Matrix2x3 matTmp;
		matTmp.m11_ = mat.m11_ * oneOverDet; matTmp.m22_ = mat.m22_ * oneOverDet;
		matTmp.m12_ = -mat.m12_ * oneOverDet; matTmp.m21_ = -mat.m21_ * oneOverDet;
		return matTmp;
	}


	/********************************** Matrix3x3 **********************************/

	Matrix3x3::Matrix3x3() = default;

	Matrix3x3::Matrix3x3(float m11, float m12, float m13,
		float m21, float m22, float m23,
		float m31, float m32, float m33):
		m11_(m11), m12_(m12), m13_(m13),
		m21_(m21), m22_(m22), m23_(m23),
		m31_(m31), m32_(m32), m33_(m33)
	{}

	Matrix3x3::Matrix3x3(const Matrix3x3& another)noexcept
	{
		*this = another;
	}

	Matrix3x3& Matrix3x3::operator=(const Matrix3x3& another)noexcept
	{
		if (this == &another)
			return *this;
		m11_ = another.m11_; m12_ = another.m12_; m13_ = another.m13_;
		m21_ = another.m21_; m22_ = another.m22_; m23_ = another.m23_;
		m31_ = another.m31_; m32_ = another.m32_; m33_ = another.m33_;
		return *this;
	}

	/// <summary>
	/// 零矩阵
	/// </summary>
	Matrix3x3& Matrix3x3::Zero()
	{
		m11_ = m12_ = m13_ = 0.0f;
		m21_ = m22_ = m23_ = 0.0f;
		m31_ = m32_ = m33_ = 0.0f;
		return *this;
	}
	bool Matrix3x3::IsZero()const
	{
		return mathUtil::IsZero(m11_) && mathUtil::IsZero(m12_) && mathUtil::IsZero(m13_) &&
			mathUtil::IsZero(m21_) && mathUtil::IsZero(m22_) && mathUtil::IsZero(m23_) &&
			mathUtil::IsZero(m31_) && mathUtil::IsZero(m32_) && mathUtil::IsZero(m33_);
	}

	/// <summary>
	/// 单位矩阵（线性、平移、投影分量全部重置）
	/// </summary>
	Matrix3x3& Matrix3x3::Identity()
	{
		m11_ = m22_ = m33_ = 1.0f;
		m12_ = m13_ = m21_ = m23_ = m31_ = m32_ = 0.0f;
		return *this;
	}
	bool Matrix3x3::IsIdentity()const
	{
		return mathUtil::IsEqual(m11_, 1.0f) && mathUtil::IsZero(m12_) && mathUtil::IsZero(m13_) &&
			mathUtil::IsZero(m21_) && mathUtil::IsEqual(m22_, 1.0f) && mathUtil::IsZero(m23_) &&
			mathUtil::IsZero(m31_) && mathUtil::IsZero(m32_) && mathUtil::IsEqual(m33_, 1.0f);
	}

	/// <summary>
	/// 行列式
	/// </summary>
	float Matrix3x3::Det()const
	{
		return m11_ * (m22_ * m33_ - m23_ * m32_)
			- m12_ * (m21_ * m33_ - m23_ * m31_)
			+ m13_ * (m21_ * m32_ - m22_ * m31_);
	}

	/// <summary>
	/// 转置（整个3x3，含平移与投影分量）
	/// </summary>
	Matrix3x3& Matrix3x3::Transpose()
	{
		float tmp;
		tmp = m12_; m12_ = m21_; m21_ = tmp;
		tmp = m13_; m13_ = m31_; m31_ = tmp;
		tmp = m23_; m23_ = m32_; m32_ = tmp;
		return *this;
	}

	/// <summary>
	/// 求逆（通用3x3：伴随矩阵/行列式）
	/// </summary>
	Matrix3x3& Matrix3x3::Inverse()
	{
		float det = Det();
		assert(!mathUtil::IsZero(det) && "det==0");
		float oneOverDet = 1.0f / det;

		//代数余子式
		float c11 = m22_ * m33_ - m23_ * m32_;
		float c12 = -(m21_ * m33_ - m23_ * m31_);
		float c13 = m21_ * m32_ - m22_ * m31_;
		float c21 = -(m12_ * m33_ - m13_ * m32_);
		float c22 = m11_ * m33_ - m13_ * m31_;
		float c23 = -(m11_ * m32_ - m12_ * m31_);
		float c31 = m12_ * m23_ - m13_ * m22_;
		float c32 = -(m11_ * m23_ - m13_ * m21_);
		float c33 = m11_ * m22_ - m12_ * m21_;

		//逆矩阵 = 伴随矩阵/行列式 = 代数余子式矩阵的转置/行列式
		m11_ = c11 * oneOverDet; m12_ = c21 * oneOverDet; m13_ = c31 * oneOverDet;
		m21_ = c12 * oneOverDet; m22_ = c22 * oneOverDet; m23_ = c32 * oneOverDet;
		m31_ = c13 * oneOverDet; m32_ = c23 * oneOverDet; m33_ = c33 * oneOverDet;
		return *this;
	}

	/// <summary>
	/// 打印
	/// </summary>
	void Matrix3x3::printMatrix3x3()const
	{
		std::cout << std::fixed << std::setprecision(3) << std::showpos;
		std::cout << "|" << m11_ << " " << m12_ << " " << m13_ << "|\n"
			<< "|" << m21_ << " " << m22_ << " " << m23_ << "|\n"
			<< "|" << m31_ << " " << m32_ << " " << m33_ << "|\n\n";
	}

	/// <summary>
	/// 设置为从物体系到惯性系的旋转矩阵，平移分量置0
	/// </summary>
	Matrix3x3& Matrix3x3::SetRotateMatObject2Inertial(float angleRad)
	{
		float sinTheta;
		float cosTheta;
		mathUtil::SinCos(&sinTheta, &cosTheta, angleRad);
		Identity();
		m11_ = cosTheta; m12_ = -sinTheta;
		m21_ = sinTheta; m22_ = cosTheta;
		return *this;
	}
	/// <summary>
	/// 设置为从惯性系到物体系的旋转矩阵（取转置），平移分量置0
	/// </summary>
	Matrix3x3& Matrix3x3::SetRotateMatInertial2Object(float angleRad)
	{
		float sinTheta;
		float cosTheta;
		mathUtil::SinCos(&sinTheta, &cosTheta, angleRad);
		Identity();
		m11_ = cosTheta; m12_ = sinTheta;
		m21_ = -sinTheta; m22_ = cosTheta;
		return *this;
	}

	/// <summary>
	/// 物体系坐标 -> 惯性系坐标（isPoint=true按点变换，平移生效；否则按方向变换，平移不生效）
	/// </summary>
	Vec2 Matrix3x3::Object2Inertial(const Vec2& cordinateObj, bool isPoint)const
	{
		float w = isPoint ? 1.0f : 0.0f;
		float x = m11_ * cordinateObj.x_ + m12_ * cordinateObj.y_ + m13_ * w;
		float y = m21_ * cordinateObj.x_ + m22_ * cordinateObj.y_ + m23_ * w;
		float wOut = m31_ * cordinateObj.x_ + m32_ * cordinateObj.y_ + m33_ * w;
		Vec2 result{ x, y };
		if (isPoint && !mathUtil::IsZero(wOut))
		{
			result.x_ /= wOut;	//含投影分量时做透视除法；仿射变换时wOut=1，为恒等
			result.y_ /= wOut;
		}
		return result;
	}
	/// <summary>
	/// 惯性系坐标 -> 物体系坐标（用逆矩阵，对一般仿射矩阵亦正确）
	/// </summary>
	Vec2 Matrix3x3::Inertial2Object(const Vec2& cordinateIner, bool isPoint)const
	{
		Matrix3x3 inv = *this;
		inv.Inverse();
		return inv.Object2Inertial(cordinateIner, isPoint);
	}

	/// <summary>
	/// 缩放矩阵
	/// </summary>
	Matrix3x3& Matrix3x3::SetScaleMat(float kx, float ky)
	{
		Identity();
		m11_ = kx; m22_ = ky;
		return *this;
	}
	Matrix3x3& Matrix3x3::SetScaleMat(const d2::Vec2& scaleVec)
	{
		return SetScaleMat(scaleVec.x_, scaleVec.y_);
	}

	/// <summary>
	/// 水平投影矩阵（投影到某坐标轴：往x轴投影则清除y分量，反之亦然）
	/// </summary>
	Matrix3x3& Matrix3x3::SetProjectMat(mathUtil::Axis axis)
	{
		Identity();
		switch (axis)
		{
		case mathUtil::Axis::x:	//投影到x轴
			m22_ = 0;
			break;
		case mathUtil::Axis::y:	//投影到y轴
			m11_ = 0;
			break;
		default: assert(false);
		}
		return *this;
	}

	/// <summary>
	/// 关于某坐标轴的镜像矩阵（关于x轴镜像则y变号，反之亦然）
	/// </summary>
	Matrix3x3& Matrix3x3::SetReflectMat(mathUtil::Axis axis)
	{
		Identity();
		switch (axis)
		{
		case mathUtil::Axis::x:	//关于x轴镜像
			m22_ = -1.0f;
			break;
		case mathUtil::Axis::y:	//关于y轴镜像
			m11_ = -1.0f;
			break;
		default: assert(false);
		}
		return *this;
	}

	/// <summary>
	/// 切变矩阵（用基准轴切变另一轴：axis=x 时 y'=y+s*x；axis=y 时 x'=x+s*y）
	/// </summary>
	Matrix3x3& Matrix3x3::SetSheerMat(mathUtil::Axis axis, float s)
	{
		Identity();
		switch (axis)
		{
		case mathUtil::Axis::x:	//用x切变y：y'=y+s*x
			m21_ = s;
			break;
		case mathUtil::Axis::y:	//用y切变x：x'=x+s*y
			m12_ = s;
			break;
		default: assert(false);
		}
		return *this;
	}

	/// <summary>
	/// 平移向量置0
	/// </summary>
	void Matrix3x3::SetZeroTranslation()
	{
		m13_ = m23_ = 0.0f;
	}
	/// <summary>
	/// 设置平移向量，线性变换部分不变
	/// </summary>
	void Matrix3x3::SetTranslation(const d2::Vec2& translationVec)
	{
		m13_ = translationVec.x_;
		m23_ = translationVec.y_;
	}
	/// <summary>
	/// 设置平移向量，线性变换部分置单位阵
	/// </summary>
	void Matrix3x3::SetupTranslation(const d2::Vec2& translationVec)
	{
		Identity();
		SetTranslation(translationVec);
	}
	/// <summary>
	/// 获取平移向量
	/// </summary>
	Vec2 Matrix3x3::GetTranslationVec()const
	{
		return Vec2{ m13_, m23_ };
	}

	/// <summary>
	/// 由2x3特化矩阵设置当前矩阵（平移取自m13_/m23_，第3行置0，m33_=1）
	/// </summary>
	Matrix3x3& Matrix3x3::SetFromMatrix2x3(const Matrix2x3& mat)
	{
		m11_ = mat.m11_; m12_ = mat.m12_; m13_ = mat.tx_;
		m21_ = mat.m21_; m22_ = mat.m22_; m23_ = mat.ty_;
		m31_ = 0.0f; m32_ = 0.0f; m33_ = 1.0f;
		return *this;
	}
	/// <summary>
	/// 取当前矩阵的2x3部分（丢弃第3行投影分量）
	/// </summary>
	Matrix2x3 Matrix3x3::ToMatrix2x3()const
	{
		Matrix2x3 mat;
		mat.m11_ = m11_; mat.m12_ = m12_; mat.tx_ = m13_;
		mat.m21_ = m21_; mat.m22_ = m22_; mat.ty_ = m23_;
		return mat;
	}

	//转置
	Matrix3x3 Transpose(const Matrix3x3& mat)
	{
		Matrix3x3 matTmp = mat;
		return matTmp.Transpose();
	}

	//数乘
	Matrix3x3 operator*(const Matrix3x3& mat, float lambda)
	{
		Matrix3x3 matTmp;
		matTmp.m11_ = lambda * mat.m11_; matTmp.m12_ = lambda * mat.m12_; matTmp.m13_ = lambda * mat.m13_;
		matTmp.m21_ = lambda * mat.m21_; matTmp.m22_ = lambda * mat.m22_; matTmp.m23_ = lambda * mat.m23_;
		matTmp.m31_ = lambda * mat.m31_; matTmp.m32_ = lambda * mat.m32_; matTmp.m33_ = lambda * mat.m33_;
		return matTmp;
	}
	Matrix3x3 operator*(const float lambda, const Matrix3x3& mat)
	{
		return mat * lambda;
	}
	Matrix3x3& operator*=(Matrix3x3& mat, float lambda)
	{
		mat = mat * lambda;
		return mat;
	}

	//矩阵加法
	Matrix3x3 operator+(const Matrix3x3 mat1, const Matrix3x3& mat2)
	{
		Matrix3x3 matTmp;
		matTmp.m11_ = mat1.m11_ + mat2.m11_; matTmp.m12_ = mat1.m12_ + mat2.m12_; matTmp.m13_ = mat1.m13_ + mat2.m13_;
		matTmp.m21_ = mat1.m21_ + mat2.m21_; matTmp.m22_ = mat1.m22_ + mat2.m22_; matTmp.m23_ = mat1.m23_ + mat2.m23_;
		matTmp.m31_ = mat1.m31_ + mat2.m31_; matTmp.m32_ = mat1.m32_ + mat2.m32_; matTmp.m33_ = mat1.m33_ + mat2.m33_;
		return matTmp;
	}
	Matrix3x3& operator+=(Matrix3x3& mat1, const Matrix3x3& mat2)
	{
		mat1 = mat1 + mat2;
		return mat1;
	}

	//矩阵减法
	Matrix3x3 operator-(const Matrix3x3 mat1, const Matrix3x3& mat2)
	{
		Matrix3x3 matTmp;
		matTmp.m11_ = mat1.m11_ - mat2.m11_; matTmp.m12_ = mat1.m12_ - mat2.m12_; matTmp.m13_ = mat1.m13_ - mat2.m13_;
		matTmp.m21_ = mat1.m21_ - mat2.m21_; matTmp.m22_ = mat1.m22_ - mat2.m22_; matTmp.m23_ = mat1.m23_ - mat2.m23_;
		matTmp.m31_ = mat1.m31_ - mat2.m31_; matTmp.m32_ = mat1.m32_ - mat2.m32_; matTmp.m33_ = mat1.m33_ - mat2.m33_;
		return matTmp;
	}
	Matrix3x3& operator-=(Matrix3x3& mat1, const Matrix3x3& mat2)
	{
		mat1 = mat1 - mat2;
		return mat1;
	}

	//矩阵右乘列向量（视作方向，平移不生效）
	Vec2 operator*(const Matrix3x3& mat, const d2::Vec2 v)
	{
		Vec2 tmp;
		tmp.x_ = mat.m11_ * v.x_ + mat.m12_ * v.y_;
		tmp.y_ = mat.m21_ * v.x_ + mat.m22_ * v.y_;
		return tmp;
	}
	//行向量左乘矩阵
	Vec2 operator*(const d2::Vec2 v, const Matrix3x3& mat)
	{
		Vec2 tmp;
		tmp.x_ = v.x_ * mat.m11_ + v.y_ * mat.m21_;
		tmp.y_ = v.x_ * mat.m12_ + v.y_ * mat.m22_;
		return tmp;
	}
	Vec2& operator*=(d2::Vec2& v, const Matrix3x3& mat)
	{
		v = v * mat;
		return v;
	}

	//矩阵乘法
	Matrix3x3 operator*(const Matrix3x3& mat1, const Matrix3x3& mat2)
	{
		Matrix3x3 matTmp;
		matTmp.m11_ = mat1.m11_ * mat2.m11_ + mat1.m12_ * mat2.m21_ + mat1.m13_ * mat2.m31_;
		matTmp.m12_ = mat1.m11_ * mat2.m12_ + mat1.m12_ * mat2.m22_ + mat1.m13_ * mat2.m32_;
		matTmp.m13_ = mat1.m11_ * mat2.m13_ + mat1.m12_ * mat2.m23_ + mat1.m13_ * mat2.m33_;

		matTmp.m21_ = mat1.m21_ * mat2.m11_ + mat1.m22_ * mat2.m21_ + mat1.m23_ * mat2.m31_;
		matTmp.m22_ = mat1.m21_ * mat2.m12_ + mat1.m22_ * mat2.m22_ + mat1.m23_ * mat2.m32_;
		matTmp.m23_ = mat1.m21_ * mat2.m13_ + mat1.m22_ * mat2.m23_ + mat1.m23_ * mat2.m33_;

		matTmp.m31_ = mat1.m31_ * mat2.m11_ + mat1.m32_ * mat2.m21_ + mat1.m33_ * mat2.m31_;
		matTmp.m32_ = mat1.m31_ * mat2.m12_ + mat1.m32_ * mat2.m22_ + mat1.m33_ * mat2.m32_;
		matTmp.m33_ = mat1.m31_ * mat2.m13_ + mat1.m32_ * mat2.m23_ + mat1.m33_ * mat2.m33_;
		return matTmp;
	}
	Matrix3x3& operator*=(Matrix3x3& mat1, const Matrix3x3& mat2)
	{
		mat1 = mat1 * mat2;
		return mat1;
	}

	/// <summary>
	/// 矩阵求逆
	/// </summary>
	Matrix3x3 Inverse(const Matrix3x3& mat)
	{
		Matrix3x3 matTmp = mat;
		return matTmp.Inverse();
	}
};

	



namespace d3
{
	Matrix3x4::Matrix3x4() = default;
	Matrix3x4::Matrix3x4(float m11, float m12, float m13,
		float m21, float m22, float m23,
		float m31, float m32, float m33, float tx, float ty, float tz):
		m11_(m11), m12_(m12), m13_(m13),
		m21_(m21), m22_(m22), m23_(m23),
		m31_(m31), m32_(m32), m33_(m33),
		tx_(tx), ty_(ty), tz_(tz)
	{}

	Matrix3x4::Matrix3x4(const Matrix3x4& another)noexcept
	{
		m11_ = another.m11_; m12_ = another.m12_; m13_ = another.m13_;
		m21_ = another.m21_; m22_ = another.m22_; m23_ = another.m23_;
		m31_ = another.m31_; m32_ = another.m32_; m33_ = another.m33_;
		tx_ = another.tx_; ty_ = another.ty_; tz_ = another.tz_;
	}

	Matrix3x4& Matrix3x4::operator=(const Matrix3x4& another)noexcept
	{
		if (this == &another) return *this;
		m11_ = another.m11_; m12_ = another.m12_; m13_ = another.m13_;
		m21_ = another.m21_; m22_ = another.m22_; m23_ = another.m23_;
		m31_ = another.m31_; m32_ = another.m32_; m33_ = another.m33_;
		tx_ = another.tx_; ty_ = another.ty_; tz_ = another.tz_;
		return *this;
	}

	//零矩阵
	Matrix3x4& Matrix3x4::Zero()
	{
		m11_ = m12_ = m13_ = 0.0f;
		m21_ = m22_ = m23_ = 0.0f;
		m31_ = m32_ = m33_ = 0.0f;
		tx_ = ty_ = tz_ = 0.0f;
		return *this;
	}

	bool Matrix3x4::IsZero() const
	{
		return mathUtil::IsZero(m11_) &&
			mathUtil::IsZero(m12_) &&
			mathUtil::IsZero(m13_) &&
			mathUtil::IsZero(m21_) &&
			mathUtil::IsZero(m22_) &&
			mathUtil::IsZero(m23_) &&
			mathUtil::IsZero(m31_) &&
			mathUtil::IsZero(m32_) &&
			mathUtil::IsZero(m33_);
	}

	//identity matrix
	Matrix3x4& Matrix3x4::Identity()
	{
		m11_ = m22_ = m33_ = 1.0f;
		m12_ = m13_ = m21_ = m23_ = m31_ = m32_ = 0.0f;
		tx_ = ty_ = tz_ = 0.0f;	//平移分量一并重置
		return *this;
	}
	bool Matrix3x4::IsIdentity() const
	{
		return mathUtil::IsEqual(m11_, 1.0f) &&
			mathUtil::IsZero(m12_) &&
			mathUtil::IsZero(m13_) &&
			mathUtil::IsZero(m21_) &&
			mathUtil::IsEqual(m22_, 1.0f) &&
			mathUtil::IsZero(m23_) &&
			mathUtil::IsZero(m31_) &&
			mathUtil::IsZero(m32_) &&
			mathUtil::IsEqual(m33_, 1.0f) &&
			mathUtil::IsZero(tx_) &&
			mathUtil::IsZero(ty_) &&
			mathUtil::IsZero(tz_);

	}


	//行列式
	float Matrix3x4::Det()const
	{
		return m11_ * (m22_ * m33_ - m23_ * m32_)
			+ m12_ * (m23_ * m31_ - m21_ * m33_)
			+ m13_ * (m21_ * m32_ - m22_ * m31_);
	}
	
	//转置 
	Matrix3x4& Matrix3x4::Transpose()
	{
		float tmp;
		tmp = m12_; m12_ = m21_; m21_ = tmp;
		tmp = m13_; m13_ = m31_; m31_ = tmp;
		tmp = m23_; m23_ = m32_; m32_ = tmp;
		return *this;
	}

	//求逆
	Matrix3x4& Matrix3x4::Inverse()
	{
		float det = Det();
		assert(!mathUtil::IsZero(det) && "det==0");//det非0
		float oneoverdet = 1 / det;
		float a11 = m22_ * m33_ - m23_ * m32_;
		float a12 = m23_ * m31_ - m21_ * m33_;
		float a13 = m21_ * m32_ - m22_ * m31_;
		float a21 = m13_ * m32_ - m12_ * m33_;
		float a22 = m11_ * m33_ - m13_ * m31_;
		float a23 = m12_ * m31_ - m11_ * m32_;
		float a31 = m12_ * m23_ - m13_ * m22_;
		float a32 = m13_ * m21_ - m11_ * m23_;
		float a33 = m11_ * m22_ - m12_ * m21_;

		m11_ = a11*oneoverdet; m12_ = a21*oneoverdet; m13_ = a31*oneoverdet;
		m21_ = a12*oneoverdet; m22_ = a22*oneoverdet; m23_ = a32*oneoverdet;
		m31_ = a13*oneoverdet; m32_ = a23*oneoverdet; m33_ = a33*oneoverdet;
		return *this;
	}

	//打印	
	void Matrix3x4::printMatrix3x4()const
	{
		std::cout << std::fixed << std::setprecision(3) << std::showpos;
		std::cout << "|" << m11_ << " " << m12_ << " " << m13_ << " " << tx_ << "|\n"
			<< "|" << m21_ << " " << m22_ << " " << m23_ << " " << ty_ << "|\n"
			<< "|" << m31_ << " " << m32_ << " " << m33_ << " " << tz_ << "|\n\n";
	}

	/// <summary>
	/// 以欧拉角设定旋转矩阵（计算从物体系到惯性系的旋转矩阵）
	/// </summary>
	/// <param name="eulerAngle"></param>
	void Matrix3x4::SetRotateMatObject2Inertial(const d3::EulerAngle& eulerAngle)
	{
		float sr, cr, sp, cp, sy, cy;
		mathUtil::SinCos(&sr, &cr, eulerAngle.roll_);
		mathUtil::SinCos(&sp, &cp, eulerAngle.pitch_);
		mathUtil::SinCos(&sy, &cy, eulerAngle.yaw_);

		m11_ = cy * cr + sy * sp * sr; m12_ = -cy * sr + sy * sp * cr; m13_ = sy * cp;
		m21_ = sr * cp; m22_ = cr * cp; m23_ = -sp;
		m31_ = -sy * cr + cy * sp * sr; m32_ = sr * sy + cy * sp * cr; m33_ = cy * cp;
	}

	/// <summary>
	/// 以欧拉角设定旋转矩阵（计算从惯性系到物体系的旋转矩阵）
	/// </summary>
	/// <param name="eulerAngle"></param>
	void Matrix3x4::SetRotateMatInertial2Object(const d3::EulerAngle& eulerAngle)
	{
		float sr, cr, sp, cp, sy, cy;
		mathUtil::SinCos(&sr, &cr, eulerAngle.roll_);
		mathUtil::SinCos(&sp, &cp, eulerAngle.pitch_);
		mathUtil::SinCos(&sy, &cy, eulerAngle.yaw_);

		m11_ = cy * cr + sy * sp * sr; m12_ = sr * cp; m13_ = -sy * cr + cy * sp * sr;  
		m21_ = -cy * sr + sy * sp * cr; m22_ = cr * cp; m23_ = sr * sy + cy * sp * cr;
		m31_ = sy * cp; m32_ = -sp; m33_ = cy * cp;
	}


	/// <summary>
	/// 以四元数设定旋转矩阵（计算从物体系到惯性系的矩阵）
	/// </summary>
	/// <param name="eulerAngle"></param>
	void Matrix3x4::SetRotateMatObject2Inertial(const d3::Quaternion_& quaternion)
	{
		//对角线项的正确写法是 1-2(另两轴²之和)：写成 1-2(y²-z²) 时矩阵不再正交（绕单轴 90° 时该行整体放大，
		//实测绕 Z 轴 90° 会得到 [[2,-1,0],[1,2,0],[0,0,1]]），用它蒙皮会把模型整体拉伸塌陷
		m11_ = 1 - 2.0f * (quaternion.y_ * quaternion.y_ + quaternion.z_ * quaternion.z_);
		m12_ = 2 * (quaternion.x_ * quaternion.y_ - quaternion.w_ * quaternion.z_);
		m13_ = 2 * (quaternion.x_ * quaternion.z_ + quaternion.w_ * quaternion.y_);
		m21_ = 2 * (quaternion.x_ * quaternion.y_ + quaternion.w_ * quaternion.z_);
		m22_ = 1 - 2 * (quaternion.x_ * quaternion.x_ + quaternion.z_ * quaternion.z_);
		m23_ = 2 * (quaternion.y_ * quaternion.z_ - quaternion.w_ * quaternion.x_);
		m31_ = 2 * (quaternion.x_ * quaternion.z_ - quaternion.w_ * quaternion.y_);
		m32_ = 2 * (quaternion.y_ * quaternion.z_ + quaternion.w_ * quaternion.x_);
		m33_ = 1 - 2 * (quaternion.x_ * quaternion.x_ + quaternion.y_ * quaternion.y_);
	}

	/// <summary>
	/// 以四元数设定旋转矩阵（计算从惯性系到物体系的矩阵）
	/// </summary>
	/// <param name="quaternion"></param>
	void Matrix3x4::SetRotateMatInertial2Object(const d3::Quaternion_& quaternion)
	{
		//对角线项的正确写法是 1-2(另两轴²之和)：写成 1-2(y²-z²) 时矩阵不再正交（绕单轴 90° 时该行整体放大，
		//实测绕 Z 轴 90° 会得到 [[2,-1,0],[1,2,0],[0,0,1]]），用它蒙皮会把模型整体拉伸塌陷
		m11_ = 1 - 2.0f * (quaternion.y_ * quaternion.y_ + quaternion.z_ * quaternion.z_);
		m12_ = 2 * (quaternion.x_ * quaternion.y_ + quaternion.w_ * quaternion.z_);
		m13_ = 2 * (quaternion.x_ * quaternion.z_ - quaternion.w_ * quaternion.y_);
		m21_ = 2 * (quaternion.x_ * quaternion.y_ - quaternion.w_ * quaternion.z_);
		m22_ = 1 - 2 * (quaternion.x_ * quaternion.x_ + quaternion.z_ * quaternion.z_);
		m23_ = 2 * (quaternion.y_ * quaternion.z_ + quaternion.w_ * quaternion.x_);
		m31_ = 2 * (quaternion.x_ * quaternion.z_ + quaternion.w_ * quaternion.y_);
		m32_ = 2 * (quaternion.y_ * quaternion.z_ - quaternion.w_ * quaternion.x_);
		m33_ = 1 - 2 * (quaternion.x_ * quaternion.x_ + quaternion.y_ * quaternion.y_);
	}

	/// <summary>
	/// 获取绕某坐标轴旋转的旋转矩阵，平移分量置0
	/// </summary>
	/// <param name="rotateaxis">坐标轴</param>
	/// <param name="theta">旋转角度</param>
	/// <returns></returns>
	Matrix3x4& Matrix3x4::SetRotateMatObject2Inertial(mathUtil::Axis rotateaxis, float angleRad)
	{
		float sinAngleRad;
		float cosAngleRad;
		mathUtil::SinCos(&sinAngleRad, &cosAngleRad, angleRad);
		switch (rotateaxis)
		{
		case mathUtil::Axis::x:
			m11_ = 1;m12_ = 0;m13_ = 0;
			m21_ = 0;m22_ = cosAngleRad;m23_ = -sinAngleRad;
			m31_ = 0;m32_ = sinAngleRad;m33_ = cosAngleRad;
			break;
		case mathUtil::Axis::y:
			m11_ = cosAngleRad;m12_ = 0;m13_ = sinAngleRad;
			m21_ = 0;m22_ = 1;m23_ = 0;
			m31_ = -sinAngleRad;m32_ = 0;m33_ = cosAngleRad;
			break;
		case mathUtil::Axis::z:
			m11_ = cosAngleRad;m12_ = -sinAngleRad;m13_ = 0;
			m21_ = sinAngleRad;m22_ = cosAngleRad;m23_ = 0;
			m31_ = 0;m32_ = 0;m33_ = 1;
			break;
		default: assert(false);
		}
		tx_ = ty_ = tz_ = 0;	//旋转矩阵平移分量置0
		return *this;
	}
	//todo:获取旋转矩阵（绕任意直线）
	//Matrix3x4& Matrix3x4::GetRotateMat(const d3::Vec3& pointline, const d3::Vec3& dirvec, float theta)
	//{
	//	//四元数
	//}


	/// <summary>
	/// 当前矩阵作为旋转矩阵下，物体系下坐标到惯性系下坐标
	/// </summary>
	/// <param name="vec"></param>
	/// <returns></returns>
	Vec3 Matrix3x4::Object2Inertial(const Vec3& cordinateObj) const
	{
		return (*this) * cordinateObj;
	}

	/// <summary>
	/// 当前矩阵作为旋转矩阵下，惯性系下坐标到物体系下坐标
	/// </summary>
	/// <param name="vec"></param>
	/// <returns></returns>
	Vec3 Matrix3x4::Inertial2Object(const Vec3& cordinateIner)const
	{
		auto mat = d3::Transpose(*this);
		return (mat) * cordinateIner;
	}

	//获取缩放矩阵
	Matrix3x4& Matrix3x4::SetScaleMat(float kx, float ky, float kz)
	{
		m11_ = kx; m12_ = 0; m13_ = 0;
		m21_ = 0; m22_ = ky; m23_ = 0;
		m31_ = 0; m32_ = 0; m33_ = kz;
		tx_ = ty_ = tz_ = 0;	//无平移
		return *this;
	}
	Matrix3x4& Matrix3x4::SetScaleMat(const d3::Vec3& scalevec)
	{
		m11_ = scalevec.x_; m12_ = 0; m13_ = 0;
		m21_ = 0; m22_ = scalevec.y_; m23_ = 0;
		m31_ = 0; m32_ = 0; m33_ = scalevec.z_;
		tx_ = ty_ = tz_ = 0;	//无平移
		return *this;
	}


	/// <summary>
	/// 获取过O点任意平面上的水平投影矩阵
	/// </summary>
	/// <param name="normvec">平面单位法向量</param>
	/// <returns></returns>
	Matrix3x4& Matrix3x4::SetProjectMat(const d3::Vec3& normvec)
	{
		assert(mathUtil::IsEqual(normvec.Magnitude(), 1.0f) && "|normvec|!=1");

		m11_ = 1.0f - normvec.x_ * normvec.x_;
		m22_ = 1.0f - normvec.y_ * normvec.y_;
		m33_ = 1.0f - normvec.z_ * normvec.z_;
		m12_ = m21_ = -normvec.x_ * normvec.y_; 
		m13_ = m31_ = -normvec.x_ * normvec.z_;
		m23_ = m32_ = -normvec.y_ * normvec.z_;  
		tx_ = ty_ = tz_ = 0;	//无平移
		return *this;
	}
	/// <summary>
	/// 获取在坐标平面上的水平投影矩阵
	/// </summary>
	/// <param name="plane">坐标平面</param>
	/// <returns></returns>
	Matrix3x4& Matrix3x4::SetProjectMat(mathUtil::CoordinatePlane plane)
	{
		switch (plane)
		{
		case mathUtil::CoordinatePlane::xy:
			m11_ = 1; m12_ = 0; m13_ = 0;
			m21_ = 0; m22_ = 1; m23_ = 0;
			m31_ = 0; m32_ = 0; m33_ = 0;
			break;
		case mathUtil::CoordinatePlane::yz:
			m11_ = 0; m12_ = 0; m13_ = 0;
			m21_ = 0; m22_ = 1; m23_ = 0;
			m31_ = 0; m32_ = 0; m33_ = 1;
			break;
		case mathUtil::CoordinatePlane::xz:
			m11_ = 1; m12_ = 0; m13_ = 0;
			m21_ = 0; m22_ = 0; m23_ = 0;
			m31_ = 0; m32_ = 0; m33_ = 1;
			break;
		default:	assert(false);
		}
		tx_ = ty_ = tz_ = 0;	
		return *this;
	}


	/// <summary>
	/// 获取3d过O点的任意平面的镜像矩阵
	/// </summary>
	/// <param name="normvec"></param>
	Matrix3x4& Matrix3x4::SetReflectMat(const d3::Vec3& normvec)
	{	
		assert(mathUtil::IsEqual(normvec.Magnitude(), 1.0f)&& "|normvec|!=1");
		float ax = -2 * normvec.x_;
		float ay = -2 * normvec.y_;
		float az = -2 * normvec.z_;
		m11_ = 1.0f + ax * normvec.x_;
		m22_ = 1.0f + ay * normvec.y_;
		m33_ = 1.0f + az * normvec.z_;
		m12_ = m21_ = ax * normvec.y_;
		m13_ = m31_ = ax * normvec.z_;
		m23_ = m32_ = ay * normvec.z_;
		tx_ = ty_ = tz_ = 0;
		return *this;
	}

	/// <summary>
	/// 获取关于某坐标的镜像矩阵(某个坐标变为相反数)
	/// </summary>
	/// <param name="axis"></param>
	/// <param name="k"></param>
	/// <returns></returns>
	Matrix3x4& Matrix3x4::SetReflectMat(const mathUtil::Axis axis, float k)
	{
		switch (axis)
		{
		case mathUtil::Axis::x:	//关于x=k平面镜像
			m11_ = -1.0f; m12_ = 0; m13_ = 0;
			m21_ = 0; m22_ = 1.0f; m23_ = 0;
			m31_ = 0; m32_ = 0; m33_ = 1.0f;
			tx_ = 2.0f * k;
			ty_ = 0;
			tz_ = 0;
			break;
		case mathUtil::Axis::y: //关于y=k平面镜像
			m11_ = 1.0f; m12_ = 0; m13_ = 0;
			m21_ = 0; m22_ = -1.0f; m23_ = 0;
			m31_ = 0; m32_ = 0; m33_ = 1.0f;
			tx_ = 0;
			ty_ = 2.0f * k;
			tz_ = 0;
			break;
		case mathUtil::Axis::z: //关于z=k平面镜像
			m11_ = 1.0f; m12_ = 0; m13_ = 0;
			m21_ = 0; m22_ = 1.0f; m23_ = 0;
			m31_ = 0; m32_ = 0; m33_ = -1.0f;
			tx_ = 0;
			ty_ = 0;
			tz_ = 2.0f * k;
			break;
		default: assert(false);
		}
		return *this;
	}

	/// <summary>
	/// 切变矩阵
	/// </summary>
	/// <param name="axis"></param>
	/// <param name="s"></param>
	/// <param name="t"></param>
	/// <returns></returns>
	Matrix3x4& Matrix3x4::SetSheerMat(mathUtil::Axis axis, float s, float t)
	{
		//先置单位阵的线性部分，再按切变方向填入非对角元
		m11_ = 1; m12_ = 0; m13_ = 0;
		m21_ = 0; m22_ = 1; m23_ = 0;
		m31_ = 0; m32_ = 0; m33_ = 1;
		switch (axis)
		{
		case mathUtil::Axis::x:	//用x切变y/z：y'=y+s*x，z'=z+t*x
			m21_ = s; m31_ = t;
			break;
		case mathUtil::Axis::y:	//用y切变x/z：x'=x+s*y，z'=z+t*y
			m12_ = s; m32_ = t;
			break;
		case mathUtil::Axis::z:	//用z切变x/y：x'=x+s*z，y'=y+t*z
			m13_ = s; m23_ = t;
			break;
		default:	assert(false);
		}
		tx_ = ty_ = tz_ = 0;
		return *this;
	}

	/// <summary>
	/// 平移向量置0
	/// </summary>
	void Matrix3x4::SetZeroTranslation() { tx_ = ty_ = tz_ = 0; }

	/// <summary>
	/// 设置平移向量，线性变换部分不变
	/// </summary>
	/// <param name="translationVec"></param>
	void Matrix3x4::SetTranslation(const d3::Vec3& translationVec)
	{
		tx_ = translationVec.x_;
		ty_ = translationVec.y_;
		tz_ = translationVec.z_;
	}

	/// <summary>
	/// 设置平移向量，线性变换部分置单位阵
	/// </summary>
	/// <param name="translationVec"></param>
	void Matrix3x4::SetupTranslation(const d3::Vec3& translationVec)
	{
		Identity();
		SetTranslation(translationVec);
	}

	/// <summary>
	/// 获取平移向量
	/// </summary>
	/// <returns></returns>
	Vec3 Matrix3x4::GetTranslationVec()const { return Vec3(tx_, ty_, tz_); }

	//转置 
	Matrix3x4 Transpose(const d3::Matrix3x4& mat)
	{
		d3::Matrix3x4 mattmp;
		mattmp.m11_ = mat.m11_; mattmp.m12_ = mat.m21_; mattmp.m13_ = mat.m31_;
		mattmp.m21_ = mat.m12_; mattmp.m22_ = mat.m22_; mattmp.m23_ = mat.m32_;
		mattmp.m31_ = mat.m13_; mattmp.m32_ = mat.m23_; mattmp.m33_ = mat.m33_;
		return mattmp;
	}


	//数乘
	Matrix3x4 operator*(const d3::Matrix3x4& mat, float lambda)
	{
		d3::Matrix3x4 mattmp;
		mattmp.m11_ = lambda * mat.m11_; mattmp.m12_ = lambda * mat.m12_; mattmp.m13_ = lambda * mat.m13_;
		mattmp.m21_ = lambda * mat.m21_; mattmp.m22_ = lambda * mat.m22_; mattmp.m23_ = lambda * mat.m23_;
		mattmp.m31_ = lambda * mat.m31_; mattmp.m32_ = lambda * mat.m32_; mattmp.m33_ = lambda * mat.m33_;
		return mattmp;
	}
	Matrix3x4 operator*(const float lambda, const d3::Matrix3x4& mat)
	{
		d3::Matrix3x4 mattmp;
		mattmp.m11_ = lambda * mat.m11_; mattmp.m12_ = lambda * mat.m12_; mattmp.m13_ = lambda * mat.m13_;
		mattmp.m21_ = lambda * mat.m21_; mattmp.m22_ = lambda * mat.m22_; mattmp.m23_ = lambda * mat.m23_;
		mattmp.m31_ = lambda * mat.m31_; mattmp.m32_ = lambda * mat.m32_; mattmp.m33_ = lambda * mat.m33_;
		return mattmp;
	}
	Matrix3x4& operator*=(d3::Matrix3x4& mat, float lambda)
	{
		mat = mat * lambda;
		return mat;
	}


	//矩阵加法
	Matrix3x4 operator+(const d3::Matrix3x4 mat1, const d3::Matrix3x4& mat2)
	{
		d3::Matrix3x4 tmp;
		tmp.m11_ = mat1.m11_ + mat2.m11_; tmp.m12_ = mat1.m12_ + mat2.m12_; tmp.m13_ = mat1.m13_ + mat2.m13_;
		tmp.m21_ = mat1.m21_ + mat2.m21_; tmp.m22_ = mat1.m22_ + mat2.m22_; tmp.m23_ = mat1.m23_ + mat2.m23_;
		tmp.m31_ = mat1.m31_ + mat2.m31_; tmp.m32_ = mat1.m32_ + mat2.m32_; tmp.m33_ = mat1.m33_ + mat2.m33_;
		return tmp;
	}
	Matrix3x4& operator+=(d3::Matrix3x4& mat1, const d3::Matrix3x4& mat2)
	{
		mat1 = mat1 + mat2;
		return mat1;
	}


	///矩阵减法
	Matrix3x4 operator-(const d3::Matrix3x4 mat1, const d3::Matrix3x4& mat2)
	{
		d3::Matrix3x4 tmp;
		tmp.m11_ = mat1.m11_ - mat2.m11_; tmp.m12_ = mat1.m12_ - mat2.m12_; tmp.m13_ = mat1.m13_ - mat2.m13_;
		tmp.m21_ = mat1.m21_ - mat2.m21_; tmp.m22_ = mat1.m22_ - mat2.m22_; tmp.m23_ = mat1.m23_ - mat2.m23_;
		tmp.m31_ = mat1.m31_ - mat2.m31_; tmp.m32_ = mat1.m32_ - mat2.m32_; tmp.m33_ = mat1.m33_ - mat2.m33_;
		return tmp;
	}
	Matrix3x4& operator-=(d3::Matrix3x4& mat1, const d3::Matrix3x4& mat2)
	{
		mat1 = mat1 - mat2;
		return mat1;
	}

	//向量乘矩阵
	Vec3 operator*(const d3::Vec3 v, const d3::Matrix3x4& mat)
	{
		d3::Vec3 tmp;
		tmp.x_ = v.x_ * mat.m11_ + v.y_ * mat.m21_ + v.z_ * mat.m31_;
		tmp.y_ = v.x_ * mat.m12_ + v.y_ * mat.m22_ + v.z_ * mat.m32_;
		tmp.z_ = v.x_ * mat.m13_ + v.y_ * mat.m23_ + v.z_ * mat.m33_;
		return tmp;
	}
	Vec3& operator*=(d3::Vec3& v, const d3::Matrix3x4& mat)
	{
		v = v * mat;
		return v;
	}
	Vec3 operator*(const d3::Matrix3x4& mat, const d3::Vec3 v) 
	{
		d3::Vec3 tmp;
		tmp.x_ = mat.m11_ * v.x_ + mat.m12_ * v.y_ + mat.m13_ * v.z_;
		tmp.y_ = mat.m21_ * v.x_ + mat.m22_ * v.y_ + mat.m23_ * v.z_;
		tmp.z_ = mat.m31_ * v.x_ + mat.m32_ * v.y_ + mat.m33_ * v.z_;
		return tmp;
	}


	//矩阵乘法
	Matrix3x4 operator*(const d3::Matrix3x4& mat1, const d3::Matrix3x4& mat2)
	{
		d3::Matrix3x4 tmp;
		tmp.m11_ = mat1.m11_ * mat2.m11_ + mat1.m12_ * mat2.m21_ + mat1.m13_ * mat2.m31_;
		tmp.m12_ = mat1.m11_ * mat2.m12_ + mat1.m12_ * mat2.m22_ + mat1.m13_ * mat2.m32_;
		tmp.m13_ = mat1.m11_ * mat2.m13_ + mat1.m12_ * mat2.m23_ + mat1.m13_ * mat2.m33_;
		tmp.m21_ = mat1.m21_ * mat2.m11_ + mat1.m22_ * mat2.m21_ + mat1.m23_ * mat2.m31_;
		tmp.m22_ = mat1.m21_ * mat2.m12_ + mat1.m22_ * mat2.m22_ + mat1.m23_ * mat2.m32_;
		tmp.m23_ = mat1.m21_ * mat2.m13_ + mat1.m22_ * mat2.m23_ + mat1.m23_ * mat2.m33_;
		tmp.m31_ = mat1.m31_ * mat2.m11_ + mat1.m32_ * mat2.m21_ + mat1.m33_ * mat2.m31_;
		tmp.m32_ = mat1.m31_ * mat2.m12_ + mat1.m32_ * mat2.m22_ + mat1.m33_ * mat2.m32_;
		tmp.m33_ = mat1.m31_ * mat2.m13_ + mat1.m32_ * mat2.m23_ + mat1.m33_ * mat2.m33_;
		return tmp;
	}
	Matrix3x4& operator*=(d3::Matrix3x4& mat1, const d3::Matrix3x4& mat2)
	{
		mat1 = mat1 * mat2;
		return mat1;
	}

	Matrix3x4 Inverse(const Matrix3x4& mat)
	{
		float det = mat.Det();
		assert(!mathUtil::IsZero(det) && "det==0");
		float oneoverdet = 1 / det;
		Matrix3x4 matTmp;
		float a11 = mat.m22_ * mat.m33_ - mat.m23_ * mat.m32_;
		float a12 = mat.m23_ * mat.m31_ - mat.m21_ * mat.m33_;
		float a13 = mat.m21_ * mat.m32_ - mat.m22_ * mat.m31_;
		float a21 = mat.m13_ * mat.m32_ - mat.m12_ * mat.m33_;
		float a22 = mat.m11_ * mat.m33_ - mat.m13_ * mat.m31_;
		float a23 = mat.m12_ * mat.m31_ - mat.m11_ * mat.m32_;
		float a31 = mat.m12_ * mat.m23_ - mat.m13_ * mat.m22_;
		float a32 = mat.m13_ * mat.m21_ - mat.m11_ * mat.m23_;
		float a33 = mat.m11_ * mat.m22_ - mat.m12_ * mat.m21_;

		matTmp.m11_ = a11*oneoverdet;	matTmp.m12_ = a21*oneoverdet;	matTmp.m13_ = a31*oneoverdet;
		matTmp.m21_ = a12*oneoverdet;	matTmp.m22_ = a22*oneoverdet;	matTmp.m23_ = a32*oneoverdet;
		matTmp.m31_ = a13*oneoverdet;	matTmp.m32_ = a23*oneoverdet;	matTmp.m33_ = a33*oneoverdet;
		return matTmp;
	}

	//矩阵求逆
	Matrix3x4 inverse(const d3::Matrix3x4& mat)
	{
		float det = mat.Det();
		assert(!mathUtil::IsZero(det) && "det==0");
		float oneoverdet = 1 / det;
		float a11 = mat.m22_ * mat.m33_ - mat.m23_ * mat.m32_;
		float a12 =	mat.m23_ * mat.m31_ - mat.m21_ * mat.m33_;
		float a13 =	mat.m21_ * mat.m32_ - mat.m22_ * mat.m31_;
		float a21 =	mat.m13_ * mat.m32_ - mat.m12_ * mat.m33_;
		float a22 =	mat.m11_ * mat.m33_ - mat.m13_ * mat.m31_;
		float a23 =	mat.m12_ * mat.m31_ - mat.m11_ * mat.m32_;
		float a31 =	mat.m12_ * mat.m23_ - mat.m13_ * mat.m22_;
		float a32 =	mat.m13_ * mat.m21_ - mat.m11_ * mat.m23_;
		float a33 =	mat.m11_ * mat.m22_ - mat.m12_ * mat.m21_;

		d3::Matrix3x4 mattmp;
		mattmp.m11_ = a11*oneoverdet; mattmp.m12_ = a21*oneoverdet; mattmp.m13_ = a31*oneoverdet;
		mattmp.m21_ = a12*oneoverdet; mattmp.m22_ = a22*oneoverdet; mattmp.m23_ = a32*oneoverdet;
		mattmp.m31_ = a13*oneoverdet; mattmp.m32_ = a23*oneoverdet; mattmp.m33_ = a33*oneoverdet;
		return mattmp;
	}


	/********************************** Matrix4x4 **********************************/

	Matrix4x4::Matrix4x4() = default;

	Matrix4x4::Matrix4x4(float m11, float m12, float m13, float m14,
		float m21, float m22, float m23, float m24,
		float m31, float m32, float m33, float m34,
		float m41, float m42, float m43, float m44) :
		m11_(m11), m12_(m12), m13_(m13), m14_(m14),
		m21_(m21), m22_(m22), m23_(m23), m24_(m24),
		m31_(m31), m32_(m32), m33_(m33), m34_(m34),
		m41_(m41), m42_(m42), m43_(m43), m44_(m44)
	{}

	Matrix4x4::Matrix4x4(const Matrix4x4& another)noexcept
	{
		*this = another;
	}

	Matrix4x4& Matrix4x4::operator=(const Matrix4x4& another)noexcept
	{
		if (this == &another)
			return *this;
		m11_ = another.m11_; m12_ = another.m12_; m13_ = another.m13_; m14_ = another.m14_;
		m21_ = another.m21_; m22_ = another.m22_; m23_ = another.m23_; m24_ = another.m24_;
		m31_ = another.m31_; m32_ = another.m32_; m33_ = another.m33_; m34_ = another.m34_;
		m41_ = another.m41_; m42_ = another.m42_; m43_ = another.m43_; m44_ = another.m44_;
		return *this;
	}

	/// <summary>
	/// 零矩阵
	/// </summary>
	Matrix4x4& Matrix4x4::Zero()
	{
		m11_ = m12_ = m13_ = m14_ = 0.0f;
		m21_ = m22_ = m23_ = m24_ = 0.0f;
		m31_ = m32_ = m33_ = m34_ = 0.0f;
		m41_ = m42_ = m43_ = m44_ = 0.0f;
		return *this;
	}
	bool Matrix4x4::IsZero()const
	{
		return mathUtil::IsZero(m11_) && mathUtil::IsZero(m12_) && mathUtil::IsZero(m13_) && mathUtil::IsZero(m14_) &&
			mathUtil::IsZero(m21_) && mathUtil::IsZero(m22_) && mathUtil::IsZero(m23_) && mathUtil::IsZero(m24_) &&
			mathUtil::IsZero(m31_) && mathUtil::IsZero(m32_) && mathUtil::IsZero(m33_) && mathUtil::IsZero(m34_) &&
			mathUtil::IsZero(m41_) && mathUtil::IsZero(m42_) && mathUtil::IsZero(m43_) && mathUtil::IsZero(m44_);
	}

	/// <summary>
	/// 单位矩阵（线性、平移、投影分量全部重置）
	/// </summary>
	Matrix4x4& Matrix4x4::Identity()
	{
		m11_ = m22_ = m33_ = m44_ = 1.0f;
		m12_ = m13_ = m14_ = 0.0f;
		m21_ = m23_ = m24_ = 0.0f;
		m31_ = m32_ = m34_ = 0.0f;
		m41_ = m42_ = m43_ = 0.0f;
		return *this;
	}
	bool Matrix4x4::IsIdentity()const
	{
		return mathUtil::IsEqual(m11_, 1.0f) && mathUtil::IsZero(m12_) && mathUtil::IsZero(m13_) && mathUtil::IsZero(m14_) &&
			mathUtil::IsZero(m21_) && mathUtil::IsEqual(m22_, 1.0f) && mathUtil::IsZero(m23_) && mathUtil::IsZero(m24_) &&
			mathUtil::IsZero(m31_) && mathUtil::IsZero(m32_) && mathUtil::IsEqual(m33_, 1.0f) && mathUtil::IsZero(m34_) &&
			mathUtil::IsZero(m41_) && mathUtil::IsZero(m42_) && mathUtil::IsZero(m43_) && mathUtil::IsEqual(m44_, 1.0f);
	}

	/// <summary>
	/// 行列式（按前两行的2x2余子式展开）
	/// </summary>
	float Matrix4x4::Det()const
	{
		float a0 = m11_ * m22_ - m12_ * m21_;
		float a1 = m11_ * m23_ - m13_ * m21_;
		float a2 = m11_ * m24_ - m14_ * m21_;
		float a3 = m12_ * m23_ - m13_ * m22_;
		float a4 = m12_ * m24_ - m14_ * m22_;
		float a5 = m13_ * m24_ - m14_ * m23_;
		float b0 = m31_ * m42_ - m32_ * m41_;
		float b1 = m31_ * m43_ - m33_ * m41_;
		float b2 = m31_ * m44_ - m34_ * m41_;
		float b3 = m32_ * m43_ - m33_ * m42_;
		float b4 = m32_ * m44_ - m34_ * m42_;
		float b5 = m33_ * m44_ - m34_ * m43_;
		return a0 * b5 - a1 * b4 + a2 * b3 + a3 * b2 - a4 * b1 + a5 * b0;
	}

	/// <summary>
	/// 转置（整个4x4，含平移与投影分量）
	/// </summary>
	Matrix4x4& Matrix4x4::Transpose()
	{
		float tmp;
		tmp = m12_; m12_ = m21_; m21_ = tmp;
		tmp = m13_; m13_ = m31_; m31_ = tmp;
		tmp = m14_; m14_ = m41_; m41_ = tmp;
		tmp = m23_; m23_ = m32_; m32_ = tmp;
		tmp = m24_; m24_ = m42_; m42_ = tmp;
		tmp = m34_; m34_ = m43_; m43_ = tmp;
		return *this;
	}

	/// <summary>
	/// 求逆（通用4x4：伴随矩阵/行列式）
	/// </summary>
	Matrix4x4& Matrix4x4::Inverse()
	{
		float det = Det();
		assert(!mathUtil::IsZero(det) && "det==0");
		float oneOverDet = 1.0f / det;

		float a0 = m11_ * m22_ - m12_ * m21_;
		float a1 = m11_ * m23_ - m13_ * m21_;
		float a2 = m11_ * m24_ - m14_ * m21_;
		float a3 = m12_ * m23_ - m13_ * m22_;
		float a4 = m12_ * m24_ - m14_ * m22_;
		float a5 = m13_ * m24_ - m14_ * m23_;
		float b0 = m31_ * m42_ - m32_ * m41_;
		float b1 = m31_ * m43_ - m33_ * m41_;
		float b2 = m31_ * m44_ - m34_ * m41_;
		float b3 = m32_ * m43_ - m33_ * m42_;
		float b4 = m32_ * m44_ - m34_ * m42_;
		float b5 = m33_ * m44_ - m34_ * m43_;

		Matrix4x4 r;
		r.m11_ = (m22_ * b5 - m23_ * b4 + m24_ * b3) * oneOverDet;
		r.m12_ = (-m12_ * b5 + m13_ * b4 - m14_ * b3) * oneOverDet;
		r.m13_ = (m42_ * a5 - m43_ * a4 + m44_ * a3) * oneOverDet;
		r.m14_ = (-m32_ * a5 + m33_ * a4 - m34_ * a3) * oneOverDet;

		r.m21_ = (-m21_ * b5 + m23_ * b2 - m24_ * b1) * oneOverDet;
		r.m22_ = (m11_ * b5 - m13_ * b2 + m14_ * b1) * oneOverDet;
		r.m23_ = (-m41_ * a5 + m43_ * a2 - m44_ * a1) * oneOverDet;
		r.m24_ = (m31_ * a5 - m33_ * a2 + m34_ * a1) * oneOverDet;

		r.m31_ = (m21_ * b4 - m22_ * b2 + m24_ * b0) * oneOverDet;
		r.m32_ = (-m11_ * b4 + m12_ * b2 - m14_ * b0) * oneOverDet;
		r.m33_ = (m41_ * a4 - m42_ * a2 + m44_ * a0) * oneOverDet;
		r.m34_ = (-m31_ * a4 + m32_ * a2 - m34_ * a0) * oneOverDet;

		r.m41_ = (-m21_ * b3 + m22_ * b1 - m23_ * b0) * oneOverDet;
		r.m42_ = (m11_ * b3 - m12_ * b1 + m13_ * b0) * oneOverDet;
		r.m43_ = (-m41_ * a3 + m42_ * a1 - m43_ * a0) * oneOverDet;
		r.m44_ = (m31_ * a3 - m32_ * a1 + m33_ * a0) * oneOverDet;

		*this = r;
		return *this;
	}

	/// <summary>
	/// 打印
	/// </summary>
	void Matrix4x4::printMatrix4x4()const
	{
		std::cout << std::fixed << std::setprecision(3) << std::showpos;
		std::cout << "|" << m11_ << " " << m12_ << " " << m13_ << " " << m14_ << "|\n"
			<< "|" << m21_ << " " << m22_ << " " << m23_ << " " << m24_ << "|\n"
			<< "|" << m31_ << " " << m32_ << " " << m33_ << " " << m34_ << "|\n"
			<< "|" << m41_ << " " << m42_ << " " << m43_ << " " << m44_ << "|\n\n";
	}

	/// <summary>
	/// 以欧拉角设定旋转矩阵（物体系->惯性系），平移分量置0
	/// </summary>
	void Matrix4x4::SetRotateMatObject2Inertial(const d3::EulerAngle& eulerAngle)
	{
		float sr, cr, sp, cp, sy, cy;
		mathUtil::SinCos(&sr, &cr, eulerAngle.roll_);
		mathUtil::SinCos(&sp, &cp, eulerAngle.pitch_);
		mathUtil::SinCos(&sy, &cy, eulerAngle.yaw_);

		m11_ = cy * cr + sy * sp * sr; m12_ = -cy * sr + sy * sp * cr; m13_ = sy * cp; m14_ = 0.0f;
		m21_ = sr * cp; m22_ = cr * cp; m23_ = -sp; m24_ = 0.0f;
		m31_ = -sy * cr + cy * sp * sr; m32_ = sr * sy + cy * sp * cr; m33_ = cy * cp; m34_ = 0.0f;
		m41_ = 0.0f; m42_ = 0.0f; m43_ = 0.0f; m44_ = 1.0f;
	}

	/// <summary>
	/// 以欧拉角设定旋转矩阵（惯性系->物体系），平移分量置0
	/// </summary>
	void Matrix4x4::SetRotateMatInertial2Object(const d3::EulerAngle& eulerAngle)
	{
		float sr, cr, sp, cp, sy, cy;
		mathUtil::SinCos(&sr, &cr, eulerAngle.roll_);
		mathUtil::SinCos(&sp, &cp, eulerAngle.pitch_);
		mathUtil::SinCos(&sy, &cy, eulerAngle.yaw_);

		m11_ = cy * cr + sy * sp * sr; m12_ = sr * cp; m13_ = -sy * cr + cy * sp * sr; m14_ = 0.0f;
		m21_ = -cy * sr + sy * sp * cr; m22_ = cr * cp; m23_ = sr * sy + cy * sp * cr; m24_ = 0.0f;
		m31_ = sy * cp; m32_ = -sp; m33_ = cy * cp; m34_ = 0.0f;
		m41_ = 0.0f; m42_ = 0.0f; m43_ = 0.0f; m44_ = 1.0f;
	}

	/// <summary>
	/// 以四元数设定旋转矩阵（物体系->惯性系），平移分量置0
	/// </summary>
	void Matrix4x4::SetRotateMatObject2Inertial(const d3::Quaternion_& quaternion)
	{
		//对角线项的正确写法是 1-2(另两轴²之和)：写成 1-2(y²-z²) 时矩阵不再正交（绕单轴 90° 时该行整体放大，
		//实测绕 Z 轴 90° 会得到 [[2,-1,0],[1,2,0],[0,0,1]]），用它蒙皮会把模型整体拉伸塌陷
		m11_ = 1 - 2.0f * (quaternion.y_ * quaternion.y_ + quaternion.z_ * quaternion.z_);
		m12_ = 2 * (quaternion.x_ * quaternion.y_ - quaternion.w_ * quaternion.z_);
		m13_ = 2 * (quaternion.x_ * quaternion.z_ + quaternion.w_ * quaternion.y_);
		m21_ = 2 * (quaternion.x_ * quaternion.y_ + quaternion.w_ * quaternion.z_);
		m22_ = 1 - 2 * (quaternion.x_ * quaternion.x_ + quaternion.z_ * quaternion.z_);
		m23_ = 2 * (quaternion.y_ * quaternion.z_ - quaternion.w_ * quaternion.x_);
		m31_ = 2 * (quaternion.x_ * quaternion.z_ - quaternion.w_ * quaternion.y_);
		m32_ = 2 * (quaternion.y_ * quaternion.z_ + quaternion.w_ * quaternion.x_);
		m33_ = 1 - 2 * (quaternion.x_ * quaternion.x_ + quaternion.y_ * quaternion.y_);
		m14_ = m24_ = m34_ = 0.0f;
		m41_ = m42_ = m43_ = 0.0f;
		m44_ = 1.0f;
	}

	/// <summary>
	/// 以四元数设定旋转矩阵（惯性系->物体系），平移分量置0
	/// </summary>
	void Matrix4x4::SetRotateMatInertial2Object(const d3::Quaternion_& quaternion)
	{
		//对角线项的正确写法是 1-2(另两轴²之和)：写成 1-2(y²-z²) 时矩阵不再正交（绕单轴 90° 时该行整体放大，
		//实测绕 Z 轴 90° 会得到 [[2,-1,0],[1,2,0],[0,0,1]]），用它蒙皮会把模型整体拉伸塌陷
		m11_ = 1 - 2.0f * (quaternion.y_ * quaternion.y_ + quaternion.z_ * quaternion.z_);
		m12_ = 2 * (quaternion.x_ * quaternion.y_ + quaternion.w_ * quaternion.z_);
		m13_ = 2 * (quaternion.x_ * quaternion.z_ - quaternion.w_ * quaternion.y_);
		m21_ = 2 * (quaternion.x_ * quaternion.y_ - quaternion.w_ * quaternion.z_);
		m22_ = 1 - 2 * (quaternion.x_ * quaternion.x_ + quaternion.z_ * quaternion.z_);
		m23_ = 2 * (quaternion.y_ * quaternion.z_ + quaternion.w_ * quaternion.x_);
		m31_ = 2 * (quaternion.x_ * quaternion.z_ + quaternion.w_ * quaternion.y_);
		m32_ = 2 * (quaternion.y_ * quaternion.z_ - quaternion.w_ * quaternion.x_);
		m33_ = 1 - 2 * (quaternion.x_ * quaternion.x_ + quaternion.y_ * quaternion.y_);
		m14_ = m24_ = m34_ = 0.0f;
		m41_ = m42_ = m43_ = 0.0f;
		m44_ = 1.0f;
	}

	/// <summary>
	/// 绕某坐标轴的旋转矩阵，平移分量置0
	/// </summary>
	Matrix4x4& Matrix4x4::SetRotateMatObject2Inertial(mathUtil::Axis rotateAxis, float angleRad)
	{
		float sinAngleRad;
		float cosAngleRad;
		mathUtil::SinCos(&sinAngleRad, &cosAngleRad, angleRad);
		Identity();
		switch (rotateAxis)
		{
		case mathUtil::Axis::x:
			m22_ = cosAngleRad; m23_ = -sinAngleRad;
			m32_ = sinAngleRad; m33_ = cosAngleRad;
			break;
		case mathUtil::Axis::y:
			m11_ = cosAngleRad; m13_ = sinAngleRad;
			m31_ = -sinAngleRad; m33_ = cosAngleRad;
			break;
		case mathUtil::Axis::z:
			m11_ = cosAngleRad; m12_ = -sinAngleRad;
			m21_ = sinAngleRad; m22_ = cosAngleRad;
			break;
		default: assert(false);
		}
		return *this;
	}

	/// <summary>
	/// 物体系齐次坐标 -> 惯性系齐次坐标（w参与平移）
	/// </summary>
	Vec4 Matrix4x4::Object2Inertial(const Vec4& cordinateObj)const
	{
		return (*this) * cordinateObj;
	}
	/// <summary>
	/// 物体系坐标 -> 惯性系坐标（isPoint=true按点变换，w=1平移生效；否则按方向变换，w=0平移不生效）
	/// </summary>
	Vec3 Matrix4x4::Object2Inertial(const Vec3& cordinateObj, bool isPoint)const
	{
		Vec4 result = (*this) * Vec4{ cordinateObj.x_, cordinateObj.y_, cordinateObj.z_, isPoint ? 1.0f : 0.0f };
		if (isPoint)
			result.HomogeneousDivide();	//含投影分量时做透视除法；仿射变换时为恒等
		return result.ToVec3();
	}
	/// <summary>
	/// 惯性系齐次坐标 -> 物体系齐次坐标（用逆矩阵，对一般仿射矩阵亦正确）
	/// </summary>
	Vec4 Matrix4x4::Inertial2Object(const Vec4& cordinateIner)const
	{
		return d3::Inverse(*this) * cordinateIner;
	}
	/// <summary>
	/// 惯性系坐标 -> 物体系坐标（isPoint=true按点变换，w=1平移生效；否则按方向变换，w=0平移不生效）
	/// </summary>
	Vec3 Matrix4x4::Inertial2Object(const Vec3& cordinateIner, bool isPoint)const
	{
		Vec4 result = d3::Inverse(*this) * Vec4{ cordinateIner.x_, cordinateIner.y_, cordinateIner.z_, isPoint ? 1.0f : 0.0f };
		if (isPoint)
			result.HomogeneousDivide();
		return result.ToVec3();
	}

	/// <summary>
	/// 缩放矩阵
	/// </summary>
	Matrix4x4& Matrix4x4::SetScaleMat(float kx, float ky, float kz)
	{
		Identity();
		m11_ = kx; m22_ = ky; m33_ = kz;
		return *this;
	}
	Matrix4x4& Matrix4x4::SetScaleMat(const d3::Vec3& scaleVec)
	{
		return SetScaleMat(scaleVec.x_, scaleVec.y_, scaleVec.z_);
	}

	/// <summary>
	/// 过O点任意平面上的水平投影矩阵（R=I-nn^T，n为单位法向量）
	/// </summary>
	Matrix4x4& Matrix4x4::SetProjectMat(const d3::Vec3& normVec)
	{
		assert(mathUtil::IsEqual(normVec.Magnitude(), 1.0f) && "|normVec|!=1");
		Identity();
		m11_ = 1.0f - normVec.x_ * normVec.x_;
		m22_ = 1.0f - normVec.y_ * normVec.y_;
		m33_ = 1.0f - normVec.z_ * normVec.z_;
		m12_ = m21_ = -normVec.x_ * normVec.y_;
		m13_ = m31_ = -normVec.x_ * normVec.z_;
		m23_ = m32_ = -normVec.y_ * normVec.z_;
		return *this;
	}
	/// <summary>
	/// 坐标平面上的水平投影矩阵
	/// </summary>
	Matrix4x4& Matrix4x4::SetProjectMat(mathUtil::CoordinatePlane plane)
	{
		Identity();
		switch (plane)
		{
		case mathUtil::CoordinatePlane::xy:
			m33_ = 0;	//投影到z=0平面
			break;
		case mathUtil::CoordinatePlane::yz:
			m11_ = 0;	//投影到x=0平面
			break;
		case mathUtil::CoordinatePlane::xz:
			m22_ = 0;	//投影到y=0平面
			break;
		default: assert(false);
		}
		return *this;
	}

	/// <summary>
	/// 过O点任意平面的镜像矩阵（R=I-2nn^T，n为单位法向量）
	/// </summary>
	Matrix4x4& Matrix4x4::SetReflectMat(const d3::Vec3& normVec)
	{
		assert(mathUtil::IsEqual(normVec.Magnitude(), 1.0f) && "|normVec|!=1");
		float ax = -2.0f * normVec.x_;
		float ay = -2.0f * normVec.y_;
		float az = -2.0f * normVec.z_;
		Identity();
		m11_ = 1.0f + ax * normVec.x_;
		m22_ = 1.0f + ay * normVec.y_;
		m33_ = 1.0f + az * normVec.z_;
		m12_ = m21_ = ax * normVec.y_;
		m13_ = m31_ = ax * normVec.z_;
		m23_ = m32_ = ay * normVec.z_;
		return *this;
	}
	/// <summary>
	/// 关于某坐标平面的镜像矩阵（该坐标变为相反数，并带2k平移）
	/// </summary>
	Matrix4x4& Matrix4x4::SetReflectMat(const mathUtil::Axis axis, float k)
	{
		Identity();
		switch (axis)
		{
		case mathUtil::Axis::x:	//关于x=k平面镜像
			m11_ = -1.0f;
			m14_ = 2.0f * k;
			break;
		case mathUtil::Axis::y:	//关于y=k平面镜像
			m22_ = -1.0f;
			m24_ = 2.0f * k;
			break;
		case mathUtil::Axis::z:	//关于z=k平面镜像
			m33_ = -1.0f;
			m34_ = 2.0f * k;
			break;
		default: assert(false);
		}
		return *this;
	}

	/// <summary>
	/// 切变矩阵：以axis为基准轴，用该轴切变另两个轴（y'=y+s*x、z'=z+t*x 等）
	/// </summary>
	Matrix4x4& Matrix4x4::SetSheerMat(mathUtil::Axis axis, float s, float t)
	{
		Identity();
		switch (axis)
		{
		case mathUtil::Axis::x:	//用x切变y/z：y'=y+s*x，z'=z+t*x
			m21_ = s; m31_ = t;
			break;
		case mathUtil::Axis::y:	//用y切变x/z：x'=x+s*y，z'=z+t*y
			m12_ = s; m32_ = t;
			break;
		case mathUtil::Axis::z:	//用z切变x/y：x'=x+s*z，y'=y+t*z
			m13_ = s; m23_ = t;
			break;
		default: assert(false);
		}
		return *this;
	}

	/// <summary>
	/// 平移向量置0
	/// </summary>
	void Matrix4x4::SetZeroTranslation()
	{
		m14_ = m24_ = m34_ = 0.0f;
	}
	/// <summary>
	/// 设置平移向量，线性变换部分不变
	/// </summary>
	void Matrix4x4::SetTranslation(const d3::Vec3& translationVec)
	{
		m14_ = translationVec.x_;
		m24_ = translationVec.y_;
		m34_ = translationVec.z_;
	}
	/// <summary>
	/// 设置平移向量，线性变换部分置单位阵
	/// </summary>
	void Matrix4x4::SetupTranslation(const d3::Vec3& translationVec)
	{
		Identity();
		SetTranslation(translationVec);
	}
	/// <summary>
	/// 获取平移向量
	/// </summary>
	Vec3 Matrix4x4::GetTranslationVec()const
	{
		return Vec3{ m14_, m24_, m34_ };
	}

	/// <summary>
	/// 由3x4特化矩阵设置当前矩阵（平移取自m14_/m24_/m34_，第4行置0，m44_=1）
	/// </summary>
	Matrix4x4& Matrix4x4::SetFromMatrix3x4(const Matrix3x4& mat)
	{
		m11_ = mat.m11_; m12_ = mat.m12_; m13_ = mat.m13_; m14_ = mat.tx_;
		m21_ = mat.m21_; m22_ = mat.m22_; m23_ = mat.m23_; m24_ = mat.ty_;
		m31_ = mat.m31_; m32_ = mat.m32_; m33_ = mat.m33_; m34_ = mat.tz_;
		m41_ = 0.0f; m42_ = 0.0f; m43_ = 0.0f; m44_ = 1.0f;
		return *this;
	}
	/// <summary>
	/// 取当前矩阵的3x4部分（丢弃第4行投影分量）
	/// </summary>
	Matrix3x4 Matrix4x4::ToMatrix3x4()const
	{
		Matrix3x4 mat;
		mat.m11_ = m11_; mat.m12_ = m12_; mat.m13_ = m13_; mat.tx_ = m14_;
		mat.m21_ = m21_; mat.m22_ = m22_; mat.m23_ = m23_; mat.ty_ = m24_;
		mat.m31_ = m31_; mat.m32_ = m32_; mat.m33_ = m33_; mat.tz_ = m34_;
		return mat;
	}

	/// <summary>
	/// 转置
	/// </summary>
	Matrix4x4 Transpose(const Matrix4x4& mat)
	{
		Matrix4x4 tmp = mat;
		return tmp.Transpose();
	}

	//数乘
	Matrix4x4 operator*(const Matrix4x4& mat, float lambda)
	{
		Matrix4x4 tmp;
		tmp.m11_ = mat.m11_ * lambda; tmp.m12_ = mat.m12_ * lambda; tmp.m13_ = mat.m13_ * lambda; tmp.m14_ = mat.m14_ * lambda;
		tmp.m21_ = mat.m21_ * lambda; tmp.m22_ = mat.m22_ * lambda; tmp.m23_ = mat.m23_ * lambda; tmp.m24_ = mat.m24_ * lambda;
		tmp.m31_ = mat.m31_ * lambda; tmp.m32_ = mat.m32_ * lambda; tmp.m33_ = mat.m33_ * lambda; tmp.m34_ = mat.m34_ * lambda;
		tmp.m41_ = mat.m41_ * lambda; tmp.m42_ = mat.m42_ * lambda; tmp.m43_ = mat.m43_ * lambda; tmp.m44_ = mat.m44_ * lambda;
		return tmp;
	}
	Matrix4x4 operator*(const float lambda, const Matrix4x4& mat)
	{
		return mat * lambda;
	}
	Matrix4x4& operator*=(Matrix4x4& mat, float lambda)
	{
		mat = mat * lambda;
		return mat;
	}

	//矩阵加法
	Matrix4x4 operator+(const Matrix4x4 mat1, const Matrix4x4& mat2)
	{
		Matrix4x4 tmp;
		tmp.m11_ = mat1.m11_ + mat2.m11_; tmp.m12_ = mat1.m12_ + mat2.m12_; tmp.m13_ = mat1.m13_ + mat2.m13_; tmp.m14_ = mat1.m14_ + mat2.m14_;
		tmp.m21_ = mat1.m21_ + mat2.m21_; tmp.m22_ = mat1.m22_ + mat2.m22_; tmp.m23_ = mat1.m23_ + mat2.m23_; tmp.m24_ = mat1.m24_ + mat2.m24_;
		tmp.m31_ = mat1.m31_ + mat2.m31_; tmp.m32_ = mat1.m32_ + mat2.m32_; tmp.m33_ = mat1.m33_ + mat2.m33_; tmp.m34_ = mat1.m34_ + mat2.m34_;
		tmp.m41_ = mat1.m41_ + mat2.m41_; tmp.m42_ = mat1.m42_ + mat2.m42_; tmp.m43_ = mat1.m43_ + mat2.m43_; tmp.m44_ = mat1.m44_ + mat2.m44_;
		return tmp;
	}
	Matrix4x4& operator+=(Matrix4x4& mat1, const Matrix4x4& mat2)
	{
		mat1 = mat1 + mat2;
		return mat1;
	}

	//矩阵减法
	Matrix4x4 operator-(const Matrix4x4 mat1, const Matrix4x4& mat2)
	{
		Matrix4x4 tmp;
		tmp.m11_ = mat1.m11_ - mat2.m11_; tmp.m12_ = mat1.m12_ - mat2.m12_; tmp.m13_ = mat1.m13_ - mat2.m13_; tmp.m14_ = mat1.m14_ - mat2.m14_;
		tmp.m21_ = mat1.m21_ - mat2.m21_; tmp.m22_ = mat1.m22_ - mat2.m22_; tmp.m23_ = mat1.m23_ - mat2.m23_; tmp.m24_ = mat1.m24_ - mat2.m24_;
		tmp.m31_ = mat1.m31_ - mat2.m31_; tmp.m32_ = mat1.m32_ - mat2.m32_; tmp.m33_ = mat1.m33_ - mat2.m33_; tmp.m34_ = mat1.m34_ - mat2.m34_;
		tmp.m41_ = mat1.m41_ - mat2.m41_; tmp.m42_ = mat1.m42_ - mat2.m42_; tmp.m43_ = mat1.m43_ - mat2.m43_; tmp.m44_ = mat1.m44_ - mat2.m44_;
		return tmp;
	}
	Matrix4x4& operator-=(Matrix4x4& mat1, const Matrix4x4& mat2)
	{
		mat1 = mat1 - mat2;
		return mat1;
	}

	//矩阵右乘列向量（w参与平移：w=1为点，w=0为方向）
	Vec4 operator*(const Matrix4x4& mat, const Vec4 v)
	{
		return Vec4{
			mat.m11_ * v.x_ + mat.m12_ * v.y_ + mat.m13_ * v.z_ + mat.m14_ * v.w_,
			mat.m21_ * v.x_ + mat.m22_ * v.y_ + mat.m23_ * v.z_ + mat.m24_ * v.w_,
			mat.m31_ * v.x_ + mat.m32_ * v.y_ + mat.m33_ * v.z_ + mat.m34_ * v.w_,
			mat.m41_ * v.x_ + mat.m42_ * v.y_ + mat.m43_ * v.z_ + mat.m44_ * v.w_
		};
	}
	//行向量左乘矩阵
	Vec4 operator*(const Vec4 v, const Matrix4x4& mat)
	{
		return Vec4{
			v.x_ * mat.m11_ + v.y_ * mat.m21_ + v.z_ * mat.m31_ + v.w_ * mat.m41_,
			v.x_ * mat.m12_ + v.y_ * mat.m22_ + v.z_ * mat.m32_ + v.w_ * mat.m42_,
			v.x_ * mat.m13_ + v.y_ * mat.m23_ + v.z_ * mat.m33_ + v.w_ * mat.m43_,
			v.x_ * mat.m14_ + v.y_ * mat.m24_ + v.z_ * mat.m34_ + v.w_ * mat.m44_
		};
	}
	Vec4& operator*=(Vec4& v, const Matrix4x4& mat)
	{
		v = v * mat;
		return v;
	}

	//矩阵右乘3d列向量（视作方向，w=0，平移不生效，与Matrix3x4行为一致）
	Vec3 operator*(const Matrix4x4& mat, const Vec3 v)
	{
		return Vec3{
			mat.m11_ * v.x_ + mat.m12_ * v.y_ + mat.m13_ * v.z_,
			mat.m21_ * v.x_ + mat.m22_ * v.y_ + mat.m23_ * v.z_,
			mat.m31_ * v.x_ + mat.m32_ * v.y_ + mat.m33_ * v.z_
		};
	}
	//3d行向量左乘矩阵（视作方向，w=0）
	Vec3 operator*(const Vec3 v, const Matrix4x4& mat)
	{
		return Vec3{
			v.x_ * mat.m11_ + v.y_ * mat.m21_ + v.z_ * mat.m31_,
			v.x_ * mat.m12_ + v.y_ * mat.m22_ + v.z_ * mat.m32_,
			v.x_ * mat.m13_ + v.y_ * mat.m23_ + v.z_ * mat.m33_
		};
	}

	//矩阵乘法
	Matrix4x4 operator*(const Matrix4x4& mat1, const Matrix4x4& mat2)
	{
		Matrix4x4 tmp;
		tmp.m11_ = mat1.m11_ * mat2.m11_ + mat1.m12_ * mat2.m21_ + mat1.m13_ * mat2.m31_ + mat1.m14_ * mat2.m41_;
		tmp.m12_ = mat1.m11_ * mat2.m12_ + mat1.m12_ * mat2.m22_ + mat1.m13_ * mat2.m32_ + mat1.m14_ * mat2.m42_;
		tmp.m13_ = mat1.m11_ * mat2.m13_ + mat1.m12_ * mat2.m23_ + mat1.m13_ * mat2.m33_ + mat1.m14_ * mat2.m43_;
		tmp.m14_ = mat1.m11_ * mat2.m14_ + mat1.m12_ * mat2.m24_ + mat1.m13_ * mat2.m34_ + mat1.m14_ * mat2.m44_;

		tmp.m21_ = mat1.m21_ * mat2.m11_ + mat1.m22_ * mat2.m21_ + mat1.m23_ * mat2.m31_ + mat1.m24_ * mat2.m41_;
		tmp.m22_ = mat1.m21_ * mat2.m12_ + mat1.m22_ * mat2.m22_ + mat1.m23_ * mat2.m32_ + mat1.m24_ * mat2.m42_;
		tmp.m23_ = mat1.m21_ * mat2.m13_ + mat1.m22_ * mat2.m23_ + mat1.m23_ * mat2.m33_ + mat1.m24_ * mat2.m43_;
		tmp.m24_ = mat1.m21_ * mat2.m14_ + mat1.m22_ * mat2.m24_ + mat1.m23_ * mat2.m34_ + mat1.m24_ * mat2.m44_;

		tmp.m31_ = mat1.m31_ * mat2.m11_ + mat1.m32_ * mat2.m21_ + mat1.m33_ * mat2.m31_ + mat1.m34_ * mat2.m41_;
		tmp.m32_ = mat1.m31_ * mat2.m12_ + mat1.m32_ * mat2.m22_ + mat1.m33_ * mat2.m32_ + mat1.m34_ * mat2.m42_;
		tmp.m33_ = mat1.m31_ * mat2.m13_ + mat1.m32_ * mat2.m23_ + mat1.m33_ * mat2.m33_ + mat1.m34_ * mat2.m43_;
		tmp.m34_ = mat1.m31_ * mat2.m14_ + mat1.m32_ * mat2.m24_ + mat1.m33_ * mat2.m34_ + mat1.m34_ * mat2.m44_;

		tmp.m41_ = mat1.m41_ * mat2.m11_ + mat1.m42_ * mat2.m21_ + mat1.m43_ * mat2.m31_ + mat1.m44_ * mat2.m41_;
		tmp.m42_ = mat1.m41_ * mat2.m12_ + mat1.m42_ * mat2.m22_ + mat1.m43_ * mat2.m32_ + mat1.m44_ * mat2.m42_;
		tmp.m43_ = mat1.m41_ * mat2.m13_ + mat1.m42_ * mat2.m23_ + mat1.m43_ * mat2.m33_ + mat1.m44_ * mat2.m43_;
		tmp.m44_ = mat1.m41_ * mat2.m14_ + mat1.m42_ * mat2.m24_ + mat1.m43_ * mat2.m34_ + mat1.m44_ * mat2.m44_;
		return tmp;
	}
	Matrix4x4& operator*=(Matrix4x4& mat1, const Matrix4x4& mat2)
	{
		mat1 = mat1 * mat2;
		return mat1;
	}

	/// <summary>
	/// 矩阵求逆
	/// </summary>
	Matrix4x4 Inverse(const Matrix4x4& mat)
	{
		Matrix4x4 tmp = mat;
		return tmp.Inverse();
	}
};



