 #ifndef MATHUTIL_HPP
#define MATHUTIL_HPP
#include <cmath>
#include <algorithm>
#include <numeric>

namespace mathUtil
{
	//C_表示常数
	constexpr float C_Epsilon = 0.0001f; //容差
	constexpr float C_PI = 3.14159265f;	//pi
	constexpr float C_2PI = C_PI * 2.0f;//2pi
	constexpr float C_1OverPI = 1.0f / C_PI;//1/pi
	constexpr float C_PIOver2 = C_PI / 2.0f;//pi/2
	constexpr float deg2rad = C_PI / 180.0f;//角度转弧度
	constexpr float C_GOLDEN = 1.618034f;	//黄金比例
	constexpr float C_E = 2.718282f;	//自然常数

	constexpr float C_FloatMinPositive = std::numeric_limits<float>::min();	//最小正数
	constexpr float C_FloatMinNegative = std::numeric_limits<float>::lowest();	//最小负数
	constexpr float C_FloatMax = std::numeric_limits<float>::max();

	// 坐标轴
	enum class Axis{x=0,y,z};
	// 坐标平面
	enum class CoordinatePlane { xy = 0, yz, xz };

	/// <summary>
	/// 平方函数
	/// </summary>
	/// <typeparam name="T"></typeparam>
	/// <param name="x"></param>
	/// <returns></returns>
	template<typename Type>
	constexpr Type Square(const Type& x) {
    return x * x;
}
	
	/// <summary>
	/// 判等
	/// </summary>
	/// <param name="val1"></param>
	/// <param name="val2"></param>
	/// <returns></returns>
	inline bool IsEqual(float val1, float val2)
	{
		return std::fabs(val1 - val2) < C_Epsilon;
	}
	/// <summary>
	/// 明显大于
	/// </summary>
	/// <param name="val1"></param>
	/// <param name="val2"></param>
	/// <returns></returns>
	inline bool IsBigger(float val1, float val2)
	{
		return val1 > val2 + C_Epsilon;	
	}
	/// <summary>
	/// 不小于（大于等于）
	/// </summary>
	/// <param name="val1"></param>
	/// <param name="val2"></param>
	/// <returns></returns>
	inline bool IsBiggerEqual(float val1, float val2)
	{
		return val1 > val2 - C_Epsilon;
	}
	/// <summary>
	/// 明显小于
	/// </summary>
	/// <param name="val1"></param>
	/// <param name="val2"></param>
	/// <returns></returns>
	inline bool IsLesser(float val1, float val2)
	{
		return val1 < val2 - C_Epsilon;
	}
	/// <summary>
	/// 不大于（小于等于）
	/// </summary>
	/// <param name="val1"></param>
	/// <param name="val2"></param>
	/// <returns></returns>
	inline bool IsLesserEqual(float val1, float val2)
	{
		return val1 < val2 + C_Epsilon;
	}
	/// <summary>
	/// 浮点数判零
	/// </summary>
	/// <param name="val"></param>
	/// <returns></returns>
	inline bool IsZero(float val)
	{
		return std::fabs(val - 0.0f) < C_Epsilon;
	}

	/// <summary>
	/// 同时计算指定角度的正弦值和余弦值
	/// </summary>
	/// <param name="sinVal"></param>
	/// <param name="cosVal"></param>
	/// <param name="angleRad"></param>
	inline void SinCos(float* pSinVal, float* pCosVal, float angleRad)
	{
		if(pSinVal)	*pSinVal= sinf(angleRad);
		if(pCosVal)	*pCosVal= cosf(angleRad);
	}

	/// <summary>
	/// 任意角度规约到[-pi,pi]范围内
	/// </summary>
	/// <param name="angleRad"></param>
	/// <returns></returns>
	inline float WrapPi(float angleRad)
	{
		/*angleRad += C_PI;
		angleRad = floor(angleRad * C_1OverPI) * C_PI;
		angleRad -= C_PI;
		return angleRad;*/

		return std::remainder(angleRad, C_2PI);//返回范围：[-π, π] 闭区间
	}

	/// <summary>
	/// 安全反正弦函数，防止输入值超过[-1,1]
	/// </summary>
	/// <param name="sinVal"></param>
	/// <returns></returns>
	inline float SafeASin(float sinVal)
	{
		sinVal = std::clamp(sinVal, -1.0f, 1.0f);
		return asinf(sinVal);
	}

	/// <summary>
	/// 安全反余弦函数，防止输入值超过[-1,1]
	/// </summary>
	/// <param name="sinVal"></param>
	/// <returns></returns>
	inline float SafeACos(float sinVal)
	{
		sinVal = std::clamp(sinVal, -1.0f, 1.0f);
		return acosf(sinVal);
	}
}


#endif