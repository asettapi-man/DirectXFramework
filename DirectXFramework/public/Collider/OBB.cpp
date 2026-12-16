//--------------------------------------------------------------//
//	"OBB.cpp"													//
//	OBBの当たり判定クラス										//
//																//
//									           最終修正日 12/16 //
//--------------------------------------------------------------//

#include "../../framework.h"
#include "../../Framework/environment.h"
#include "OBB.h"

// == 定数 ==
constexpr DWORD DEBUGLINECOLOR = 0xff00ff00;	//デバッグ用の線の色

//コンストラクタ
OBB::OBB()
{
	bob.Center = XMFLOAT3(0.0f, 0.0f, 0.0f);
	bob.Extents = XMFLOAT3(0.0f, 0.0f, 0.0f);
	bob.Orientation = XMFLOAT4(0.0f, 0.0f, 0.0f, 1.0f);
	isEnable = true;
}

/// <summary>
/// 初期化処理
/// </summary>
/// <param name="center">中心座標</param>
/// <param name="extents">当たり判定の半径</param>
/// <param name="orientation">回転</param>
void OBB::Initialize(const XMFLOAT3& center, const XMFLOAT3& extents, const XMFLOAT4 orientation)
{
	bob.Center = center;
	bob.Extents = extents;
	bob.Orientation = orientation;
}

/// <summary>
/// AABB同士の当たり判定
/// </summary>
/// <param name="other">衝突対象</param>
/// <returns>衝突していればtrueが返る</returns>
bool OBB::Intersects(const OBB& other) const
{
	//無効な場合は当たり判定を行わない
	if (!isEnable || !other.isEnable)
	{
		return false;
	}

	//当たり判定
	return bob.Intersects(other.bob);
}

/// <summary>
/// 当たり判定の線表示関数
/// </summary>
void OBB::DebugLineRenderer()
{
	XMFLOAT3 corners[BoundingOrientedBox::CORNER_COUNT];	//頂点数
	bob.GetCorners(corners);

	//前の面の辺
	vnDebugDraw::Line(corners[0].x, corners[0].y, corners[0].z, corners[1].x, corners[1].y, corners[1].z, DEBUGLINECOLOR);
	vnDebugDraw::Line(corners[1].x, corners[1].y, corners[1].z, corners[2].x, corners[2].y, corners[2].z, DEBUGLINECOLOR);
	vnDebugDraw::Line(corners[2].x, corners[2].y, corners[2].z, corners[3].x, corners[3].y, corners[3].z, DEBUGLINECOLOR);
	vnDebugDraw::Line(corners[3].x, corners[3].y, corners[3].z, corners[0].x, corners[0].y, corners[0].z, DEBUGLINECOLOR);

	//奥の面の辺
	vnDebugDraw::Line(corners[4].x, corners[4].y, corners[4].z, corners[5].x, corners[5].y, corners[5].z, DEBUGLINECOLOR);
	vnDebugDraw::Line(corners[5].x, corners[5].y, corners[5].z, corners[6].x, corners[6].y, corners[6].z, DEBUGLINECOLOR);
	vnDebugDraw::Line(corners[6].x, corners[6].y, corners[6].z, corners[7].x, corners[7].y, corners[7].z, DEBUGLINECOLOR);
	vnDebugDraw::Line(corners[7].x, corners[7].y, corners[7].z, corners[4].x, corners[4].y, corners[4].z, DEBUGLINECOLOR);

	//前と奥を繋ぐ辺
	vnDebugDraw::Line(corners[0].x, corners[0].y, corners[0].z, corners[4].x, corners[4].y, corners[4].z, DEBUGLINECOLOR);
	vnDebugDraw::Line(corners[1].x, corners[1].y, corners[1].z, corners[5].x, corners[5].y, corners[5].z, DEBUGLINECOLOR);
	vnDebugDraw::Line(corners[2].x, corners[2].y, corners[2].z, corners[6].x, corners[6].y, corners[6].z, DEBUGLINECOLOR);
	vnDebugDraw::Line(corners[3].x, corners[3].y, corners[3].z, corners[7].x, corners[7].y, corners[7].z, DEBUGLINECOLOR);
}
