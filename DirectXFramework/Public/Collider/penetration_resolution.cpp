//--------------------------------------------------------------//
//	"penetration_resolution.cpp"								//
//	衝突時の押し戻しを担当するクラス							//
//																//
//									           最終修正日 12/16	//
//--------------------------------------------------------------//

#include "../../framework.h"
#include "../../Framework/environment.h"
#include "penetration_resolution.h"

/*void PenetrationResolver::ResolveAABBPenetration(AABB* a1, AABB* a2)
{
	//BoundingBoxの取得
	const BoundingBox& m1BoundingBox = a1->GetBoundingBox();
	const BoundingBox& m2BoundingBox = a2->GetBoundingBox();

	if (a1->Intersects(*a2))
	{
		//x, y, zの重なりの大きさを計算
		float overlapX = m1BoundingBox.Extents.x + m2BoundingBox.Extents.x - abs(m1BoundingBox.Center.x - m2BoundingBox.Center.x);
		float overlapY = m1BoundingBox.Extents.y + m2BoundingBox.Extents.y - abs(m1BoundingBox.Center.y - m2BoundingBox.Center.y);
		float overlapZ = m1BoundingBox.Extents.z + m2BoundingBox.Extents.z - abs(m1BoundingBox.Center.z - m2BoundingBox.Center.z);

		//プレイヤーのx, z軸への移動成分
		float playerMoveX = 0.0f;// XMVectorGetX(vMove);
		float playerMoveZ = 0.0f;// XMVectorGetZ(vMove);
		if (overlapX < overlapY)
		{
			if (overlapX < overlapZ)
			{
				//X方向の衝突処理
				if (m1BoundingBox.Center.x > m2BoundingBox.Center.x)
				{
					if (playerMoveX < 0.0f)
					{
						model->addPositionX(-playerMoveX);
					}
					model->addPositionX(overlapX);
				}
				else
				{
					//m1がm2より左にある場合
					if (playerMoveX > 0.0f)
					{
						model->addPositionX(-playerMoveX);
					}
					model->addPositionX(-overlapX);
				}
			}
			else
			{
				//Z方向の衝突処理
				if (m1BoundingBox.Center.z > m2BoundingBox.Center.z)
				{
					//m1がm2より手前にある場合
					if (playerMoveZ < 0.0f)
					{
						model->addPositionZ(-playerMoveZ);
					}
					model->addPositionZ(overlapZ);
				}
				else
				{
					//m1がm2より後ろにある場合
					if (playerMoveZ > 0.0f)
					{
						model->addPositionZ(-playerMoveZ);
					}
					model->addPositionZ(-overlapZ);
				}
			}
		}
		else
		{
			if (overlapY < overlapZ)
			{
				//Y方向の衝突処理
				if (m1BoundingBox.Center.y > m2BoundingBox.Center.y)
				{
					//m1がm2より上にある場合
					model->addPositionY(overlapY);
					if (XMVectorGetY(velocity) < 0.0f)
					{
						velocity = XMVectorZero();	//速度ベクトルをリセット
					}
					isJump = true;	//ジャンプ可能フラグを有効にする
				}
				else
				{
					//m1がm2より下にある場合
					model->addPositionY(-overlapY);
					velocity = XMVectorZero();	//速度ベクトルをリセット
				}
			}
			else
			{
				//Z方向の衝突処理
				if (m1BoundingBox.Center.z > m2BoundingBox.Center.z)
				{
					//m1がm2より手前にある場合
					direction = eDirection::Z_FRONT;
					if (playerMoveZ < 0.0f)
					{
						model->addPositionZ(-playerMoveZ);
					}
					model->addPositionZ(overlapZ);
				}
				else
				{
					//m1がm2より後ろにある場合
					direction = eDirection::Z_BACK;
					if (playerMoveZ > 0.0f)
					{
						model->addPositionZ(-playerMoveZ);
					}
					model->addPositionZ(-overlapZ);
				}
			}
		}
		return true;
	}
	else
	{
		direction = eDirection::NONE;
		return false;
	}
}*/


void PenetrationResolver::ResolveOBBPenetration()
{

}

/// <summary>
/// 下面の押し戻し
/// </summary>
/// <param name="model">[in]モデルデータ</param>
/// <param name="hit">[in]衝突点</param>
/// <param name="velocity">[in]速度ベクトル</param>
/// <param name="bottomY">[in]押し戻すオブジェクトのy座標</param>
/// <returns></returns>
bool PenetrationResolver::ResolveFloorCollision(vnModel* model, const XMVECTOR& hit, XMVECTOR& velocity, float bottomY)
{
	//上昇中は実行しない
	if (XMVectorGetY(velocity) > 0.0f) return false;

	float penetration = XMVectorGetY(hit) - bottomY;

	//接触していないなら実行しない
	//if (penetration < 0.0f) return false;

	//押し戻す
	model->addPositionY(penetration);

	velocity = XMVectorZero();

	return true;
}

bool PenetrationResolver::ResolveWallCollision(const XMVECTOR& nor, XMVECTOR& vMove, float centerY)
{
	float penetration = XMVectorGetY(nor) - centerY;

	vMove = vMove - XMVector3Dot(vMove, nor) * nor;

	return true;
}
