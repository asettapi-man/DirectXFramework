//--------------------------------------------------------------//
//	"anchor.cpp"												//
//	アンカークラス												//
//	接続可能ポイント											//
//									           最終修正日 12/5	//
//--------------------------------------------------------------//

#include "../framework.h"
#include "../Framework/environment.h"
#include "Anchor.h"

Anchor::Anchor(const WCHAR* folder, const WCHAR* file, const XMFLOAT3& boxColliderCenter, const XMFLOAT3& boxColliderExtents)
{
	isConnect = true;

	model = new vnModel(folder, file);

	//当たり判定の位置とサイズ設定を以下に書き込む
}