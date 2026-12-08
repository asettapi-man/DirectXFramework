//--------------------------------------------------------------//
//	"anchor.cpp"												//
//	アンカークラス												//
//	接続可能ポイント											//
//									           最終修正日 12/8	//
//--------------------------------------------------------------//

#include "../framework.h"
#include "../Framework/environment.h"
#include "Anchor.h"


Anchor::Anchor(const WCHAR* folder, const WCHAR* file, const XMFLOAT3& center, const XMFLOAT3& extents)
{
	isConnect = true;

	model = new vnModel(folder, file);

	//当たり判定の位置とサイズ設定を以下に書き込む
	aabb.SetBoundingBoxCenter(center);
	aabb.SetBoundingBoxExtents(extents);
}

/// <summary>
/// デストラクタ
/// </summary>
Anchor::~Anchor()
{
	delete model;
}

void Anchor::Render()
{
	aabb.DebugLineRenderer();
}
