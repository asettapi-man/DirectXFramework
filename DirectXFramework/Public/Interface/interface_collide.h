//--------------------------------------------------------------//
//	"interface_collide.cpp"										//
//	衝突時に衝突点を返すクラス									//
//																//
//									           最終修正日 12/16	//
//--------------------------------------------------------------//

#pragma once

class ICollide
{
public:
	virtual ~ICollide() = default;

	//地面と接触した時に実行
	virtual void OnFloorCollision(const XMVECTOR& hit) = 0;
};
