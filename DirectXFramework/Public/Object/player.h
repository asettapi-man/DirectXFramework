#pragma once

#include "../model.h"
#include "../../Public/Collider/AABB.h"
#include "../../Public/inventory.h"
#include "../Interface/interface_collide.h"
#include "../Collider/penetration_resolution.h"

struct PlayerInput
{
	float moveX;				//x方向の移動量
	float moveZ;				//z方向の移動量
	bool  isMoving;				//移動フラグ
	bool  isSprint;				//スプリントフラグ
	bool  isJump;				//ジャンプフラグ
};

class Player : public ICollide
{
private:
	/// <summary>
	/// プレイヤーの衝突方向
	/// </summary>
	enum class eDirection
	{
		NONE,
		X_RIGHT,
		X_LEFT,
		Y_TOP,
		Y_DOWN,
		Z_FRONT,
		Z_BACK,
	};

	eDirection direction;

	vnModel* model;				//プレイヤーモデル
	AABB aabbCollider;			//AABBの当たり判定
	Inventory inventory;		//インベントリ情報
	
	XMVECTOR vMove;		//移動ベクトル
	XMVECTOR velocity;	//速度ベクトル
	XMVECTOR gravity;	//重力ベクトル

	XMFLOAT3 playerPos;	//プレイヤーの座標

	float moveSpeed = 5.0f;	//移動速度
	float jumpForce = 0.3f;	//ジャンプ力
	float speedDown;		//重量による移動速度低下量

	bool isJump;			//ジャンプ可能フラグ

	//デバッグ用
	bool isGravity = true;	//重力フラグ

public:

	// == ゲッター関数 == 
	inline vnModel* GetModel() const { return model; }			//モデルの取得
	inline AABB& GetAABBCollider() { return aabbCollider; }		//AABBの当たり判定の取得
	inline Inventory& GetInventory() { return inventory; }		//インベントリ情報の取得
	inline XMVECTOR GetvMove() const { return vMove; }			//移動ベクトルの取得
	inline XMVECTOR GetVelocity() const { return velocity; }	//速度ベクトルの取得
	inline bool GetIsJump() const { return isJump; }			//ジャンプフラグの取得
	inline float GetSpeedDown() const { return speedDown; }		//移動速度低下量の取得
	inline bool GetIsGravity() const { return isGravity; }		//重力フラグの取得

	// == セッター関数 ==
	inline void SetvMove(const XMVECTOR& vector) { vMove = vector; }	//移動ベクトルの設定	
	inline void SetVelocity(const XMVECTOR& vel) { velocity = vel; }	//速度ベクトルの設定
	inline void SetIsGravity(bool flag) { isGravity = flag; }			//重力フラグの設定

	Player(const WCHAR* folder, const WCHAR* file, const XMFLOAT3& boxColliderCenter, const XMFLOAT3& boxColliderExtents);	//コンストラクタ
	~Player();																												//デストラクタ

	void Initialize();																//初期化
	void Execute(double deltaTime, float cameraYaw, const PlayerInput& input);		//継続処理
	void Render();																	//描画処理

	bool AddMaterial(Material* material);				//資材をインベントリ追加する

	bool CheckPlayerCollision(AABB& c);					//AABBコライダーの衝突判定

	// == ICollideの関数をオーバーライド ==
	
	//地面の押し戻し処理
	void OnFloorCollision(const XMVECTOR& hit) override;
};
