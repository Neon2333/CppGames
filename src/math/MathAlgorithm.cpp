#include "MathAlgorithm.hpp"


namespace d2 
{
	/// <summary>
	/// 将点绕着点O旋转指定角度（NDC坐标系）
	/// </summary>
	/// <param name="point">待旋转点坐标</param>
	/// <param name="angle">旋转角度(角度制)</param>
	/// <returns>原地修改</returns>
	//d2::Vec2& RotatePositionVec(d2::Vec2& positionVec, float angle)
	d2::PositionVec& RotatePosVec(d2::PositionVec& posVec, float angleRad)
	{
		posVec = d2::Matrix2x3().SetRotateMatObject2Inertial(angleRad).Object2Inertial(posVec);	//在旋转矩阵的基础上将向量从物体系变换到惯性系
		return posVec;
	}

	/// <summary>
	/// 将固定向量绕其起点旋转指定角度（NDC坐标系）
	/// </summary>
	/// <param name="fixedVec">固定向量：起点固定</param>
	/// <param name="angleRad">旋转角度</param>
	/// <returns>原地修改</returns>
	d2::FixedVec2& RotateFixedVector(d2::FixedVec2 fixedVec, float angleRad)
	{
		fixedVec.freeVec_ = RotatePosVec(fixedVec.freeVec_, angleRad);
		return fixedVec;
	}

};

namespace d3
{
	/// <summary>
	/// 将点绕着某坐标轴旋转指定角度（NDC坐标系）
	/// </summary>
	/// <param name="axis"></param>
	/// <param name="point"></param>
	/// <param name="angleRad"></param>
	/// <returns>原地修改</returns>
	d3::PositionVec& RotatePosVec(d3::PositionVec& posVec, mathUtil::Axis axis, float angleRad)
	{
		posVec	= d3::Matrix3x4().SetRotateMatObject2Inertial(axis, angleRad).Object2Inertial(posVec);
		return posVec;
	}

	/// <summary>
	/// 将固定向量绕过其起点的直线旋转指定角度（NDC坐标系） 
	/// </summary>
	/// <param name="pointLine"></param>
	/// <param name="dirVec">方向向量</param>
	/// <param name="angle"></param>
	/// <param name="point"></param>
	/// <returns>原地修改</returns>
	/*d3::Vec3 RotateFixedVec(d3::FixedVec3& fixedVec, const Vec3& dirVecNorm, float angleRad)
	{
	}*/

	/// <summary>
	/// 将固定向量绕着平行于某坐标轴的直线(由起点决定)旋转指定角度（NDC坐标系）
	/// </summary>
	/// <param name="fixedVec"></param>
	/// <param name="axis">坐标轴</param>
	/// <param name="angleRad"></param>
	/// <returns>原地修改</returns>
	d3::FixedVec3& RotateFixedVec(d3::FixedVec3& fixedVec, mathUtil::Axis axis, float angleRad)
	{
		//d3::Vec3 fixedVecTmp;
		//switch (axis)
		//{
		//case mathUtil::Axis::x:
		//	fixedVecTmp = d3::Vec3(fixedVec.freeVec_.x_, fixedVec.freeVec_.y_ - fixedVec.start_.y_, fixedVec.freeVec_.z_ - fixedVec.start_.z_);
		//	break;
		//case mathUtil::Axis::y:
		//	//fixedVecTmp = d3::Vec3(fixedVec.x - startPoint.x, fixedVec.y, fixedVec.z - startPoint.z);
		//	fixedVecTmp = d3::Vec3(fixedVec.freeVec_.x_ - fixedVec.start_.x_, fixedVec.freeVec_.y_, fixedVec.freeVec_.z_ - fixedVec.start_.z_);
		//	break;
		//case mathUtil::Axis::z:
		//	fixedVecTmp = d3::Vec3(fixedVec.freeVec_.x_ - fixedVec.start_.x_, fixedVec.freeVec_.y_ - fixedVec.start_.y_, fixedVec.freeVec_.z_);
		//	break;
		//default:	assert(false);
		//}
		//fixedVecTmp = d3::Matrix3x4().SetRotateMatObject2Inertial(axis, angleRad).Object2Inertial(fixedVecTmp);
		//switch(axis)
		//{
		//case mathUtil::Axis::x:
		//	fixedVec = d3::Vec3(fixedVecTmp.x, fixedVecTmp.y + startPoint.y, fixedVecTmp.z + startPoint.z);
		//	break;	
		//case mathUtil::Axis::y:
		//	fixedVec = d3::Vec3(fixedVecTmp.x + startPoint.x, fixedVecTmp.y, fixedVecTmp.z + startPoint.z);
		//	break;
		//case mathUtil::Axis::z:
		//	fixedVec = d3::Vec3(fixedVecTmp.x + startPoint.x, fixedVecTmp.y + startPoint.y, fixedVecTmp.z);
		//	break;
		//default:	assert(false);
		//}
		RotatePosVec(fixedVec.freeVec_, axis, angleRad);
		return fixedVec;
	}
	
}
