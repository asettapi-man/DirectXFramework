//--------------------------------------------------------------//
//	"interface_collide.cpp"										//
//	衝突時に衝突点を返すクラス									//
//	ここでは共通した関数名を使用したいため、純粋仮想関数を定義	//
//									           最終修正日 12/16	//
//--------------------------------------------------------------//

#pragma once

class ICollide
{
public:
	virtual ~ICollide() = default;	//仮想デストラクタ

	//地面と接触した時に実行
	virtual void OnFloorCollision(const XMVECTOR& hit) = 0;

	//壁と接触した時に実行
	virtual void OnWallCollision(const XMVECTOR& nor, const vnCollide::stRay& ray) = 0;
};
