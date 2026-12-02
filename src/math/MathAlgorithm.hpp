#ifndef ALGORITHM_HPP
#define ALGORITHM_HPP
#include "MathUtil.hpp"
#include "Vec2.hpp"
#include "Vec3.hpp"
#include "Matrix.hpp"

namespace d2 
{
	// 将点绕着点O旋转指定角度（NDC坐标系）
	extern d2::PositionVec& RotatePosVec(d2::PositionVec& posVec, float angleRad);

	// 将固定向量绕其起点旋转指定角度（NDC坐标系）
	extern d2::FixedVec2& RotateFixedVector(d2::FixedVec2 fixedVec, float angleRad);
};

namespace d3
{
	// 将点绕着某坐标轴旋转指定角度（NDC坐标系）
	extern d3::PositionVec& RotatePosVec(d3::PositionVec& posVec, mathUtil::Axis axis, float angleRad);

	// 将固定向量绕过其起点的直线旋转指定角度（NDC坐标系） 
	//extern d3::Vec3 RotateFixedVec(d3::FixedVec3& fixedVec, const Vec3& dirVecNorm, float angleRad);

	// 将固定向量绕着平行于某坐标轴的直线(由起点决定)旋转指定角度（NDC坐标系）
	extern d3::FixedVec3& RotateFixedVec(d3::FixedVec3& fixedVec, mathUtil::Axis axis, float angleRad);
	
}

#endif // !ALGORIGHTM_HPP
