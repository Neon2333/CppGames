#include "Quaternion.hpp"
#include "EulerAngle.hpp"

namespace d3
{
	Quaternion_::Quaternion_() = default;
	Quaternion_::Quaternion_(float w, float x, float y, float z) :w_(w), x_(x), y_(y), z_(z) {}
	Quaternion_::Quaternion_(const d3::Quaternion_& another)noexcept :w_(another.w_), x_(another.x_), y_(another.y_), z_(another.z_) {}
	Quaternion_& Quaternion_::operator=(const d3::Quaternion_& another)noexcept
	{
		if (this != &another)
		{
			w_ = another.w_;
			x_ = another.x_;
			y_ = another.y_;
			z_ = another.z_;
		}
		return *this;
	}
	Quaternion_::~Quaternion_() = default;

	/// <summary>
	/// 绕指定轴旋转指定角度的四元数，旋转方向遵循右手系，旋转轴为正时逆时针旋转，为负时顺时针旋转
	/// </summary>
	/// <param name="axis"></param>
	/// <param name="angleRad"></param>
	void Quaternion_::SetRotateQuaternionObject2Inertial(const mathUtil::Axis axis, float angleRad)
	{
		float sinVal, cosVal;
		mathUtil::SinCos(&sinVal, &cosVal, angleRad * 0.5f);
		switch (axis)
		{
		case mathUtil::Axis::x:
			w_ = cosVal;
			x_ = sinVal;
			y_ = 0.0f;
			z_ = 0.0f;
			break;
		case mathUtil::Axis::y:
			w_ = cosVal;
			x_ = 0.0f;
			y_ = sinVal;
			z_ = 0.0f;
			break;
		case mathUtil::Axis::z:
			w_ = cosVal;
			x_ = 0.0f;
			y_ = 0.0f;
			z_ = sinVal;
			break;
		default:
			assert(false);
		}
	}
	/// <summary>
	/// 绕任意轴旋转指定角度的四元数，旋转方向遵循右手系，旋转轴为正时逆时针旋转，为负时顺时针旋转
	/// </summary>
	/// <param name="dirVec">任意轴的单位方向向量</param>
	/// <param name="angleRad"></param>
	void Quaternion_::SetRotateQuaternionObject2Inertial(const d3::Vec3& dirVecNorm, float angleRad)
	{
		assert(dirVecNorm.IsNormlized());
		float sinVal, cosVal;
		mathUtil::SinCos(&sinVal, &cosVal, angleRad * 0.5f);
		w_ = cosVal;
		x_ = sinVal * dirVecNorm.x_;
		y_ = sinVal * dirVecNorm.y_;
		z_ = sinVal * dirVecNorm.z_;
	}

	/// <summary>
	/// 以旋转矩阵计算旋转四元数（计算从物体系到惯性系的四元数）
	/// 本引擎的矩阵是列向量约定（平移写在第 4 列 m14_/m24_/m34_，与 Matrix4x4::Object2Inertial 的 v' = M·v 一致），
	/// 故四个分支一律取列向量版的公式：绕 x 的分量由 (m32_ - m23_) 得到而非 (m23_ - m32_)。
	/// 若误用行向量版（即两式互换），解出的四元数是原旋转的共轭（=逆转），
	/// 表现为 90° 旋转变 -90°、模型整体翻转，且经 TrsPose 组回本地变换后绑定姿态不再等于单位阵。
	/// </summary>
	/// <param name="rotateMat"></param>
	void Quaternion_::SetRotateQuaternionObject2Inertial(const d3::Matrix3x4& rotateMat)
	{
		float fourWSquaredMinusOne = rotateMat.m11_ + rotateMat.m22_ + rotateMat.m33_;
		float fourXSquaredMinusOne = rotateMat.m11_ - rotateMat.m22_ - rotateMat.m33_;
		float fourYSquaredMinusOne = -rotateMat.m11_ + rotateMat.m22_ - rotateMat.m33_;
		float fourZSquaredMinusOne = -rotateMat.m11_ - rotateMat.m22_ + rotateMat.m33_;

		float fourBiggestSquaredMinusOne = fourWSquaredMinusOne;
		int biggestIndex = 0;
		if (fourXSquaredMinusOne > fourBiggestSquaredMinusOne)
		{
			fourBiggestSquaredMinusOne = fourXSquaredMinusOne;
			biggestIndex = 1;
		}
		if (fourYSquaredMinusOne > fourBiggestSquaredMinusOne)
		{
			fourBiggestSquaredMinusOne = fourYSquaredMinusOne;
			biggestIndex = 2;
		}
		if (fourZSquaredMinusOne > fourBiggestSquaredMinusOne)
		{
			fourBiggestSquaredMinusOne = fourZSquaredMinusOne;
			biggestIndex = 3;
		}

		//四个分量中「最大者」决定走哪个分支，故待开方量必须取选中的那一支（fourBiggestSquaredMinusOne），
		//恒用 fourWSquaredMinusOne 会让 x/y/z 占优的分支解出错误方向（且结果非单位四元数）
		float biggestVal = 0.5f * sqrt(fourBiggestSquaredMinusOne + 1.0f);
		float mult = 0.25f / biggestVal;
		switch (biggestIndex)
		{
		case 0:
			w_ = biggestVal;
			x_ = (rotateMat.m32_ - rotateMat.m23_) * mult;
			y_ = (rotateMat.m13_ - rotateMat.m31_) * mult;
			z_ = (rotateMat.m21_ - rotateMat.m12_) * mult;
			break;
		case 1:
			x_ = biggestVal;
			w_ = (rotateMat.m32_ - rotateMat.m23_) * mult;
			y_ = (rotateMat.m12_ + rotateMat.m21_) * mult;
			z_ = (rotateMat.m13_ + rotateMat.m31_) * mult;
			break;
		case 2:
			y_ = biggestVal;
			w_ = (rotateMat.m13_ - rotateMat.m31_) * mult;
			x_ = (rotateMat.m12_ + rotateMat.m21_) * mult;
			z_ = (rotateMat.m23_ + rotateMat.m32_) * mult;
			break;
		case 3:
			z_ = biggestVal;
			w_ = (rotateMat.m21_ - rotateMat.m12_) * mult;
			x_ = (rotateMat.m13_ + rotateMat.m31_) * mult;
			y_ = (rotateMat.m23_ + rotateMat.m32_) * mult;
			break;
		default:	assert(false);
		}
	}

	/// <summary>
	/// 以旋转矩阵计算旋转四元数（计算从惯性系到物体系的四元数）
	/// 本函数与 SetRotateQuaternionObject2Inertial 互为转置：惯性系->物体系的旋转矩阵恰是物体系->惯性系的转置，
	/// 故这里四个分支取行向量版的公式（绕 x 的分量由 (m23_ - m32_) 得到），
	/// 与 Matrix3x4::SetRotateMatInertial2Object(Quaternion_) 互为逆运算。
	/// 两函数若取用同一套公式，则其中必有一个解出的是逆转（90° 变 -90°，模型整体翻转）。
	/// </summary>
	/// <param name="rotateMat"></param>
	void Quaternion_::SetRotateQuaternionInertial2Object(const d3::Matrix3x4& rotateMat)
	{
		float fourWSquaredMinusOne = rotateMat.m11_ + rotateMat.m22_ + rotateMat.m33_;
		float fourXSquaredMinusOne = rotateMat.m11_ - rotateMat.m22_ - rotateMat.m33_;
		float fourYSquaredMinusOne = -rotateMat.m11_ + rotateMat.m22_ - rotateMat.m33_;
		float fourZSquaredMinusOne = -rotateMat.m11_ - rotateMat.m22_ + rotateMat.m33_;

		float fourBiggestSquaredMinusOne = fourWSquaredMinusOne;
		int biggestIndex = 0;
		if (fourXSquaredMinusOne > fourBiggestSquaredMinusOne)
		{
			fourBiggestSquaredMinusOne = fourXSquaredMinusOne;
			biggestIndex = 1;
		}
		if (fourYSquaredMinusOne > fourBiggestSquaredMinusOne)
		{
			fourBiggestSquaredMinusOne = fourYSquaredMinusOne;
			biggestIndex = 2;
		}
		if (fourZSquaredMinusOne > fourBiggestSquaredMinusOne)
		{
			fourBiggestSquaredMinusOne = fourZSquaredMinusOne;
			biggestIndex = 3;
		}

		//待开方量必须取选中的那一支（fourBiggestSquaredMinusOne），恒用 fourWSquaredMinusOne 会让
		//x/y/z 占优的分支解出错误方向（且结果非单位四元数）；与 Object2Inertial 同理
		float biggestVal = 0.5f * sqrt(fourBiggestSquaredMinusOne + 1.0f);
		float mult = 0.25f / biggestVal;
		switch (biggestIndex)
		{
		case 0:
			w_ = biggestVal;
			x_ = (rotateMat.m23_ - rotateMat.m32_) * mult;
			y_ = (rotateMat.m31_ - rotateMat.m13_) * mult;
			z_ = (rotateMat.m12_ - rotateMat.m21_) * mult;
			break;
		case 1:
			x_ = biggestVal;
			w_ = (rotateMat.m23_ - rotateMat.m32_) * mult;
			y_ = (rotateMat.m12_ + rotateMat.m21_) * mult;
			z_ = (rotateMat.m31_ + rotateMat.m13_) * mult;
			break;
		case 2:
			y_ = biggestVal;
			w_ = (rotateMat.m31_ - rotateMat.m13_) * mult;
			x_ = (rotateMat.m12_ + rotateMat.m21_) * mult;
			z_ = (rotateMat.m23_ + rotateMat.m32_) * mult;
			break;
		case 3:
			z_ = biggestVal;
			w_ = (rotateMat.m12_ - rotateMat.m21_) * mult;
			x_ = (rotateMat.m31_ + rotateMat.m13_) * mult;
			y_ = (rotateMat.m23_ + rotateMat.m32_) * mult;
			break;
		default:	assert(false);
		}
	}

	/// <summary>
	///	以欧拉角计算旋转四元数（计算从物体系到惯性系的四元数） 
	/// </summary>
	/// <param name="eulerAngle"></param>
	void Quaternion_::SetRotateQuaternionObject2Inertial(const d3::EulerAngle& eulerAngle)
	{
		float cy, sy, cp, sp, cr, sr;
		mathUtil::SinCos(&sy, &cy, eulerAngle.yaw_ * 0.5f);
		mathUtil::SinCos(&sp, &cp, eulerAngle.pitch_ * 0.5f);
		mathUtil::SinCos(&sr, &cr, eulerAngle.roll_ * 0.5f);
		w_ = cy * cp * cr + sy * sp * sr;
		x_ = cy * sp * cr + sy * cp * sr;
		y_ = sy * cp * cr - cy * sp * sr;
		z_ = cy * cp * sr - sy * sp * cr;
	}

	/// <summary>
	///	以欧拉角计算旋转四元数（计算从惯性系到物体系的四元数） 
	/// </summary>
	/// <param name="eulerAngle"></param>
	void Quaternion_::SetRotateQuaternionInertial2Object(const d3::EulerAngle& eulerAngle)
	{
		float cy, sy, cp, sp, cr, sr;
		mathUtil::SinCos(&sy, &cy, eulerAngle.yaw_ * 0.5f);
		mathUtil::SinCos(&sp, &cp, eulerAngle.pitch_ * 0.5f);
		mathUtil::SinCos(&sr, &cr, eulerAngle.roll_ * 0.5f);
		w_ = cy * cp * cr + sy * sp * sr;
		x_ = -cy * sp * cr - sy * cp * sr;
		y_ = cy * sp * sr - sy * cp * cr;
		z_ = sy * sp * cr - cy * cp * sr;
	}

	/// <summary>
	/// 由当前四元数获取旋转角（弧度制）
	/// </summary>
	/// <returns></returns>
	float Quaternion_::GetRoatateAngleRad()const
	{
		return 2.0f * mathUtil::SafeACos(w_);
	}

	/// <summary>
	/// 获取旋转轴的单位方向向量
	/// </summary>
	/// <returns></returns>
	d3::Vec3 Quaternion_::GetRotateAxisDirVecNorm()const
	{
		float sinVal = sqrt(1.0f - w_ * w_);
		if (mathUtil::IsZero(sinVal))
			return d3::Vec3{ 1.0f, 0.0f, 0.0f };
		else
		{
			float oneOverSinVal = 1.0f / sinVal;
			return d3::Vec3{ x_ * oneOverSinVal, y_ * oneOverSinVal, z_ * oneOverSinVal};
		}
	}

	/// <summary>
	/// 设定为单位四元数
	/// </summary>
	/// <returns></returns>
	Quaternion_& Quaternion_::SetIndentity()
	{
		w_ = 1.0f;
		x_ = 0.0f;
		y_ = 0.0f;
		z_ = 0.0f;
		return *this;
	}

	/// <summary>
	/// 获取单位四元数 
	/// </summary>
	/// <returns></returns>
	const Quaternion_& Quaternion_::GetIndentity()
	{
		static const Quaternion_ C_QUATERNION{ 1.0f, 0.0f, 0.0f, 0.0f };
		return C_QUATERNION;
	}

	/// <summary>
	/// 四元数的模 
	/// </summary>
	float Quaternion_::Magnitude()const
	{
		return sqrt(w_ * w_ + x_ * x_ + y_ * y_ + z_ * z_);
	}

	/// <summary>
	/// 规范化（模长置1），旋转四元数必须是单位四元数，否则会导致旋转变形
	/// </summary>
	void Quaternion_::Normalize()
	{
		float mag = Magnitude();
		if (mathUtil::IsEqual(mag, 1.0f))
			return;
		if (mag > 0.0f)
		{
			float oneOverMag = 1.0f / mag;
			w_ *= oneOverMag;
			x_ *= oneOverMag;
			y_ *= oneOverMag;
			z_ *= oneOverMag;
		}
		else
		{
			assert(false);
			SetIndentity();
		}
	}

	/// <summary>
	/// 数乘
	/// </summary>
	/// <param name="k"></param>
	/// <returns></returns>
	Quaternion_ Quaternion_::operator*(float k)const
	{
		return Quaternion_(k * w_, k * x_, k * y_, k * z_);
	}

	/// <summary>
	/// 叉乘（旋转叠加为右乘的叉乘公式），p=q_{-1}pq
	/// </summary>
	/// <param name="quaternion"></param>
	/// <returns></returns>
	Quaternion_ Quaternion_::operator*(const Quaternion_& quaternion)const
	{
		return Quaternion_
		{
			w_ * quaternion.w_ - x_ * quaternion.x_ - y_ * quaternion.y_ - z_ * quaternion.z_,
			w_ * quaternion.x_ + x_ * quaternion.w_ - y_ * quaternion.z_ + z_ * quaternion.y_,
			w_ * quaternion.y_ + y_ * quaternion.w_ - z_ * quaternion.x_ + x_ * quaternion.z_,
			w_ * quaternion.z_ + z_ * quaternion.w_ - x_ * quaternion.y_ + y_ * quaternion.x_
		};
	}
	Quaternion_& Quaternion_::operator*=(const Quaternion_& quaternion)
	{
		*this = (*this) * quaternion;
		return *this;
	}

	/// <summary>
	/// 点乘
	/// </summary>
	/// <param name="another"></param>
	/// <returns></returns>
	float Quaternion_::DotProduct(const Quaternion_& quaternion)const
	{
		return w_ * quaternion.w_ + x_ * quaternion.x_ + y_ * quaternion.y_ + z_ * quaternion.z_;
	}

	/// <summary>
	/// 共轭四元数，模不变，旋转方向相反
	/// </summary>
	/// <returns></returns>
	Quaternion_ Quaternion_::Conjugate()const
	{
		return Quaternion_{ w_, -x_, -y_, -z_ };
	}

	/// <summary>
	/// 求逆
	/// </summary>
	Quaternion_ Quaternion_::Inverse()const
	{
		float oneOverMag = 1.0f / Magnitude();
		return oneOverMag * Conjugate();
	}

	/// <summary>
	/// 四元数的差，表示两个四元数的角度差：a/b=a^{-1}*b
	/// </summary>
	/// <param name="another"></param>
	/// <returns></returns>
	Quaternion_ Quaternion_::operator/(const Quaternion_& another)const
	{
		return another.Inverse() * (*this);
	}


	/// <summary>
	/// 四元数的幂
	/// </summary>
	/// <param name="component"></param>
	/// <returns></returns>
	Quaternion_ Quaternion_::Pow(float component)const
	{
		//非单位四元数，acos报错；或角度为0，计算出的alpha会为0。直接返回自身
		if (mathUtil::IsBiggerEqual(w_, 1.0f))
		{
			return *this;
		}

		float alpha = mathUtil::SafeACos(w_);
		float tAlpha = component * alpha;
		float sinTAlphaOverSinAlpha = sinf(tAlpha) / sinf(alpha);
		Quaternion_ qPow
		{
			cosf(tAlpha),
			x_ * sinTAlphaOverSinAlpha,
			y_ * sinTAlphaOverSinAlpha,
			z_ * sinTAlphaOverSinAlpha,
		};
		return qPow;
	}

	/// <summary>
	/// 四元数的旋转插值
	/// </summary>
	/// <param name="qEnd"></param>
	/// <param name="t"></param>
	/// <returns></returns>
	Quaternion_ Quaternion_::Slerp(const Quaternion_& qEnd, float t) const
	{
		if (t <= 0.0f)
			return *this;
		else if (t >= 1.0f)
			return qEnd;

		float cosOmega = DotProduct(qEnd);
		float qEndW = qEnd.w_, qEndX = qEnd.x_, qEndY = qEnd.y_, qEndZ = qEnd.z_;
		//夹角大于180度，取反，使夹角小于180度
		if (cosOmega < 0.0f)
		{
			cosOmega = -cosOmega;
			qEndW = -qEndW;
			qEndX = -qEndX;
			qEndY = -qEndY;
			qEndZ = -qEndZ;
		}
		float k0, k1;
		if (mathUtil::IsEqual(cosOmega, 1.0f))
		{
			//夹角为0度，两个向量在一条线上，也就是线性插值
			k0 = 1.0f - t;
			k1 = t;
		}
		else
		{
			float sinOmega = sqrtf(1.0f - cosOmega * cosOmega);
			float omega = atan2f(sinOmega, cosOmega);
			float oneOverSinOmega = 1.0f / sinOmega;
			k0 = sinf((1.0f - t) * omega) * oneOverSinOmega;
			k1 = sinf(t * omega) * oneOverSinOmega;
		}

		return Quaternion_{ k0 * w_ + k1 * qEndW, k0 * x_ + k1 * qEndX, k0 * y_ + k1 * qEndY, k0 * z_ + k1 * qEndZ };
	}

	/// <summary>
	/// 数乘
	/// </summary>
	/// <param name="k"></param>
	/// <param name="q"></param>
	/// <returns></returns>
	Quaternion_ operator*(float k, Quaternion_ q)
	{
		return Quaternion_(k * q.w_, k * q.x_, k * q.y_, k * q.z_);
	}
}


