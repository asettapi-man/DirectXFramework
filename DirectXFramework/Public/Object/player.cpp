//--------------------------------------------------------------//
//	"player.cpp"												//
//	プレイヤークラス											//
//	フィールド上の動きや操作面を担当							//
//									           最終修正日 12/16	//
//--------------------------------------------------------------//

#include "../../framework.h"
#include "../../Framework/environment.h"
#include "player.h"

// == 定数 ==
constexpr float MINMOVESPEEDRATE = 0.5f;	//移動速度の最低値
constexpr float WEIGHTSLOWRATE = 0.5f;		//重量による速度低下
constexpr float ROTATIONLERPRATE = 0.1f;	//回転補間率
constexpr int SPRINTMULTIPLIER = 2;			//スプリント時の速度倍率

/// <summary>
/// コンストラクタ
/// </summary>
/// <param name="folder">モデルがあるフォルダ名</param>
/// <param name="file">モデルのファイル名</param>
/// <param name="boxColliderCenter">モデルの当たり判定位置</param>
/// <param name="boxColliderExtents">モデルの当たり判定の大きさ</param>
Player::Player(const WCHAR* folder, const WCHAR* file, const XMFLOAT3& boxColliderCenter, const XMFLOAT3& boxColliderExtents)
{
	model = new vnModel(folder, file);
	aabbCollider.Initialize(boxColliderCenter, boxColliderExtents);	//AABBの初期化

	direction = eDirection::NONE;	//衝突方向

	//Rayの作成
	for (std::size_t i = 0; i < RAYCOUNT; i++)
	{
		//足元
		auto& foot = rays.feet[i];
		foot.line.Pos = *model->getPosition();
		foot.line.Pos = XMVectorAdd(foot.line.Pos, XMVectorSet(i * 0.4f - 0.4f, 0.3f, 0.0f, 0.0f));
		foot.line.Dir = XMVectorSet(0.0f, -1.0f, 0.0f, 0.0f);
		foot.length = 0.5f;
	}

	//胴体
	auto& body = rays.bodies[0];
	body.line.Pos = *model->getPosition();
	body.line.Pos = XMVectorAdd(body.line.Pos, XMVectorSet(0.0f, 0.6f, 0.0f, 0.0f));
	//body.line.Dir = XMVectorSet(0.0f, 0.0f, -1.0f, 0.0f);
	body.line.Dir = XMVectorZero();
	body.length = 3.0f;

	//AABBの中心座標を設定
	playerPos = XMFLOAT3(
		model->getPositionX(),
		model->getPositionY() + aabbCollider.GetBoundingBox().Extents.y,
		model->getPositionZ());	//プレイヤーの座標を取得

	velocity = XMVectorZero();	//移動量ベクトルの初期化
	gravity = XMVectorSet(0.0f, gravityY, 0.0f, 0.0f);	//重力ベクトルの初期化
	vMove = XMVectorSet(0.0f, 0.0f, 0.0f, 0.0f);

	isJump = false;		//ジャンプフラグ
	isGravity = true;	//重力フラグ

	moveSpeed = 5.0f;	//移動速度
	jumpForce = 6.0f;	//ジャンプ力
	speedDown = 1.0f;	//移動速度低下量
}

Player::~Player()
{

}

/// <summary>
/// 初期化
/// </summary>
void Player::Initialize()
{
	direction = eDirection::NONE;	//衝突方向

	isJump = false;	//ジャンプフラグ
}

/// <summary>
/// 継続処理
/// </summary>
/// <param name="deltaTime">1フレームの処理にかかった時間</param>
/// <param name="cameraYaw">カメラの横回転</param>
/// <param name="input">プレイヤーの入力情報</param>
void Player::Execute(double deltaTime, float cameraYaw, const PlayerInput& input)
{
	//移動方向を示す方向ベクトル
	vMove = XMVectorSet(0.0f, 0.0f, 0.0f, 0.0f);

	//現在の移動速度
	float currentMoveSpeed = 1.0f - (inventory.GetTotalWeight() / inventory.GetMaxWeight()) * WEIGHTSLOWRATE;
	speedDown = (std::max)(MINMOVESPEEDRATE,currentMoveSpeed);
	float movement = moveSpeed * speedDown * deltaTime;	//移動量

	//スプリント処理
	if (input.isSprint)
	{
		movement = moveSpeed * SPRINTMULTIPLIER * speedDown * deltaTime;
	}

	//移動処理
	if (input.moveZ > 0.0f || input.moveZ < 0.0f)
	{
		if (!isBodyHit)
		{
			//左右に移動
			vMove = XMVectorSetZ(vMove, movement * input.moveZ);
		}
	}
	
	if (input.moveX > 0.0f || input.moveX < 0.0f)
	{
		if (!isBodyHit)
		{
			//前後に移動
			vMove = XMVectorSetX(vMove, movement * input.moveX);
		}
	}

	//ジャンプ処理
	if (input.isJump)
	{
		//pJumpSE->play();
		velocity = XMVectorSet(0.0f, jumpForce, 0.0f, 0.0f);
		isJump = true;
	}

	//落下処理
	if (isGravity)
	{
		velocity += gravity * deltaTime;
		model->addPositionY(XMVectorGetY(velocity) * deltaTime);
	}

	if (XMVectorGetY(velocity) < 0.0f)
	{
		//落下中はジャンプ不可
		isJump = true;
	}

	//プレイヤーの移動ベクトル（vMove）をカメラの角度（cameraYaw）に応じて回転
	XMMATRIX mrotate = XMMatrixRotationY(cameraYaw);

	//移動ベクトルに回転マトリクスを適用
	vMove = XMVector3TransformNormal(vMove, mrotate);

	//プレイヤーの座標に移動ベクトルを加算して更新
	model->addPosition(&vMove);

	//プレイヤーの角度を進行方向に向ける
	if (input.isMoving)
	{
		float movePX = XMVectorGetX(vMove);	//進行方向ベクトルのX成分
		float movePZ = XMVectorGetZ(vMove);	//進行方向ベクトルのZ成分
		float rotPY = atan2f(movePX, movePZ);	//進行方向ベクトルのXとZからY軸の回転角度を計算

		//現在の角度(source) ; pPlayer->getRotation()
		//目的の角度(destination) ; rotPY
		XMMATRIX mSrc, mDst, mAns;
		XMVECTOR qSrc, qDst, qAns;

		//オイラー角からクオータニオンに変換（Y軸回転のみ）
		//qSrc = XMQuaternionRotationRollPitchYaw(0.0f, pPlayer->getPositionY(), 0.0f);
		//qDst = XMQuaternionRotationRollPitchYaw(0.0f, rotPY, 0.0f);

		//オイラー角をマトリクスに変換（Y軸回転のみ）
		mSrc = XMMatrixRotationY(model->getRotationY());
		mDst = XMMatrixRotationY(rotPY);

		//マトリクスをクオータニオンに変換
		qSrc = XMQuaternionRotationMatrix(mSrc);
		qDst = XMQuaternionRotationMatrix(mDst);

		//球面線形補間での中間の姿勢（角度）を計算
		qAns = XMQuaternionSlerp(qSrc, qDst, ROTATIONLERPRATE);	//第三引数の数値が大きいほど速く回転する

		//クオータニオンをマトリクスに変換
		mAns = XMMatrixRotationQuaternion(qAns);

		//マトリクスかオイラー角(Y軸回転値)を計算
		float ry = atan2f(-XMVectorGetZ(mAns.r[0]), XMVectorGetZ(mAns.r[2]));

		//計算された中間角度を設定
		model->setRotationY(ry);	//プレイヤーのY軸の回転角度を更新
	}

	//Ray更新
	for (std::size_t i = 0; i < RAYCOUNT; i++)
	{
		//足元
		auto& foot = rays.feet[i];
		foot.line.Pos = *model->getPosition();
		foot.line.Pos = XMVectorAdd(foot.line.Pos, XMVectorSet(i * 0.4f - 0.4f, 0.3f, 0.0f, 0.0f));

		//胴体
		//auto& body = rays.bodies[i];
		//body.line.Pos = *model->getPosition();
		//body.line.Pos = XMVectorAdd(body.line.Pos, XMVectorSet(0.0f, i * 1.0f + 0.5f, 0.0f, 0.0f));

		//デバッグ線表示
		XMVECTOR headLineEnd = foot.line.Pos + foot.line.Dir * foot.length;
		if (isFootHit)
		{
			vnDebugDraw::Line(&foot.line.Pos, &headLineEnd, 0xff0000ff);
		}
		else
		{
			vnDebugDraw::Line(&foot.line.Pos, &headLineEnd, 0xffff0000);
		}
	}

	auto& body = rays.bodies[0];
	body.line.Pos = *model->getPosition();
	body.line.Pos = XMVectorAdd(body.line.Pos, XMVectorSet(0.0f, 0.5f, 0.0f, 0.0f));
	body.line.Dir = XMVector3Normalize(vMove);
	XMVECTOR bodyLineEnd = body.line.Pos + body.line.Dir * body.length;
	if (isBodyHit)
	{
		vnDebugDraw::Line(&body.line.Pos, &bodyLineEnd, 0xff0000ff);
	}
	else
	{
		vnDebugDraw::Line(&body.line.Pos, &bodyLineEnd, 0xffff0000);
	}

	//AABBの中心座標を設定
	playerPos = XMFLOAT3(
		model->getPositionX(),
		model->getPositionY() + aabbCollider.GetBoundingBox().Extents.y,
		model->getPositionZ());	//プレイヤーの座標を取得

	aabbCollider.SetBoundingBoxCenter(playerPos);	//AABBの中心座標を設定

#ifdef _DEBUG

#endif // DEBUG

}

/// <summary>
/// 描画処理
/// </summary>
void Player::Render()
{
#ifdef _DEBUG
	if (aabbCollider.GetEnable())
	{
		aabbCollider.DebugLineRenderer();
	}
#endif // _DEBUG
}

/// <summary>
/// インベントリに資材追加
/// </summary>
/// <param name="material">追加する資材クラス</param>
/// <returns>追加出来たらtrueを返す</returns>
bool Player::AddMaterial(Material* material)
{
	//インベントリに資材追加可能か調べる
	if (inventory.CanAdd(material))
	{
		inventory.SetMaterial(material);
		return true;
	}
	
	return false;
}

/// <summary>
/// プレイヤーの衝突判定
/// </summary>
/// <param name="c">衝突相手</param>
/// <returns>衝突していればtrueを返す</returns>
bool Player::CheckPlayerCollision(AABB& c)
{
	//プレイヤーのAABBCollider取得
	AABB& pc = aabbCollider;

	//BoundingBoxの取得
	const BoundingBox& m1BoundingBox = pc.GetBoundingBox();
	const BoundingBox& m2BoundingBox = c.GetBoundingBox();

	if (pc.Intersects(c))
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
					//m1がm2より右にある場合
					direction = eDirection::X_RIGHT;
					if (playerMoveX < 0.0f)
					{
						model->addPositionX(-playerMoveX);
					}
					model->addPositionX(overlapX);
				}
				else
				{
					//m1がm2より左にある場合
					direction = eDirection::X_LEFT;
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
		else
		{
			if (overlapY < overlapZ)
			{
				//Y方向の衝突処理
				if (m1BoundingBox.Center.y > m2BoundingBox.Center.y)
				{
					//m1がm2より上にある場合
					direction = eDirection::Y_TOP;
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
					direction = eDirection::Y_DOWN;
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
}

void Player::OnFloorCollision(const XMVECTOR& hit)
{
	if (!PenetrationResolver::ResolveFloorCollision(model, hit, velocity, model->getPositionY()))
	{
		//衝突していないなら実行しない
		return;
	}

	isJump = false;

	//AABBの中心座標を設定
	playerPos = XMFLOAT3(
		model->getPositionX(),
		model->getPositionY() + aabbCollider.GetBoundingBox().Extents.y,
		model->getPositionZ());	//プレイヤーの座標を取得

	aabbCollider.SetBoundingBoxCenter(playerPos);	//AABBの中心座標を設定

}

void Player::OnWallCollision(const XMVECTOR& nor, const vnCollide::stRay& ray)
{
	if (!PenetrationResolver::ResolveWallCollision(model, nor, vMove))
	{
		return;
	}

	//AABBの中心座標を設定
	playerPos = XMFLOAT3(
		model->getPositionX(),
		model->getPositionY() + aabbCollider.GetBoundingBox().Extents.y,
		model->getPositionZ());	//プレイヤーの座標を取得

	aabbCollider.SetBoundingBoxCenter(playerPos);	//AABBの中心座標を設定
}
