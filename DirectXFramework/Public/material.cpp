//--------------------------------------------------------------//
//	"material.cpp"												//
//	資材クラス													//
//  フィールド上での挙動やアイテムの情報を担当					//
//									           最終修正日 12/16	//
//--------------------------------------------------------------//

#include "../framework.h"
#include "../Framework/environment.h"
#include "material.h"

// == 定数 ==
constexpr int MINDROPCOUNT = 2;													//最小ドロップ数
constexpr int MAXDROPCOUNT = 4;													//最大ドロップ数
constexpr float MINWEIGHT = 5.0f;												//最小重量
constexpr float MAXWEIGHT = 10.0f;												//最大重量
constexpr XMFLOAT3 MATERIALCOLLIDEREXTENTS = XMFLOAT3(1.25f, 0.15f, 1.25f);		//OBBの半径
constexpr float GROUNDY = -2.0f;												//落下位置

/// <summary>
/// コンストラクタ
/// </summary>
/// <param name="type">資材の種類</param>
Material::Material(MaterialType type)
{
	//初期化
	state = MaterialState::NONE;

	CreateModel(type);	//資材モデル生成
	itemData = CreateItemData(type);	//採取時にランダムな資材を生成

	obb.SetOBBExtents(MATERIALCOLLIDEREXTENTS);

	isConnect = false;	//接続可能フラグ
}

/// <summary>
/// デストラクタ
/// </summary>
Material::~Material()
{
	
}

/// <summary>
/// 初期化
/// </summary>
void Material::Initialize()
{
	state = MaterialState::NONE;

	velocity = XMVectorZero();	//移動量ベクトルの初期化
	gravity = XMVectorSet(0.0f, gravityY, 0.0f, 0.0f);	//重力ベクトルの初期化

	phi = 0.0f;
	theta = 0.0f;

	elapsed = 0.0f;
	force = 0.0f;

	isHold = false;	
	isThrow = false;
}

/// <summary>
/// 継続処理
/// </summary>
/// <param name="deltaTime">1フレームの処理にかかった時間</param>
/// <param name="holdPos">保持位置</param>
void Material::Execute(double deltaTime, const XMVECTOR holdPos)
{
	if (isConnect == true) return;

	XMFLOAT3 materialPos;

	switch (state)
	{
	case MaterialState::NONE:	//無し
		//初期化
		force = 0.0f;
		break;

	case MaterialState::HOLD:	//保持状態
		break;

	case MaterialState::ROTATE:	//回転状態
		RotateMaterial(deltaTime);
		break;

	case MaterialState::CHARGE:	//溜め状態
		ThrowCharge(deltaTime);
		break;

	case MaterialState::THROW:	//投擲状態
		ThrowMaterial(deltaTime);
		break;
	}

	//通常状態と投擲状態のみ落下処理を行う
	if (state == MaterialState::NONE
		|| state == MaterialState::THROW)
	{
		//落下処理
		velocity += gravity * deltaTime;
		model->addPositionY(XMVectorGetY(velocity) * deltaTime);
	}
	else
	{
		model->setPosition(&holdPos);
	}

	//地面判定
	if (model->getPositionY() < GROUNDY)
	{
		model->setPositionY(GROUNDY);
		velocity = XMVectorZero();
		state = MaterialState::NONE;
	}

	materialPos = XMFLOAT3(
		model->getPositionX(),
		model->getPositionY(),
		model->getPositionZ()
	);

	obb.SetOBBCenter(materialPos);
}

/// <summary>
/// 描画処理
/// </summary>
void Material::Render()
{
#ifdef _DEBUG
	obb.DebugLineRenderer();	//コライダーの枠組み表示
#endif
}

/// <summary>
/// 資材の重量取得
/// </summary>
/// <returns>決められたランダムな値を返す</returns>
float Material::GetRandomWeight()
{
	std::random_device rd;
	std::mt19937 mt(rd());
	std::uniform_real_distribution<float> dist(MINWEIGHT, MAXWEIGHT);
	float weight = dist(mt);

	return weight;
}

/// <summary>
/// モデル作成
/// </summary>
void Material::CreateModel(MaterialType type)
{
	switch (type)
	{
	case MaterialType::WOOD:	//木材
		model = new vnModel(L"data/model/Wood/WoodenSlab/", L"WoodenSlab.vnm");	//木材モデル
		break;

	case MaterialType::METAL:	//金属
		model = new vnModel(L"data/model/", L"crown.vnm");	//金属モデル
		break;

	default:	//該当なし
		break;
	}

	//AABBコライダーの設定
	XMFLOAT3 materialPos = XMFLOAT3(
		model->getPositionX(),
		model->getPositionY(),
		model->getPositionZ()
	);

	//collider.SetBoundingBoxCenter(materialPos);
	//collider.SetBoundingBoxExtents(colliderExtents);
}

/// <summary>
/// 資材情報の作成
/// </summary>
/// <param name="type">資材の種類</param>
/// <returns>資材情報を返す</returns>
ItemData Material::CreateItemData(MaterialType type)
{
	float weight = GetRandomWeight();

	itemData = {type , weight };

	return itemData;
}

/// <summary>
/// 回転処理
/// </summary>
/// <param name="deltaTime">1フレームの処理にかかった時間</param>
void Material::RotateMaterial(double deltaTime)
{
	//マウスのx, yの移動量
	float mx = (float)vnMouse::getDX();
	float my = (float)vnMouse::getDY();

	theta = mx * deltaTime;
	phi   = my * deltaTime;

	model->addRotationX(phi);
	model->addRotationY(theta);

	//回転マトリクス
	XMMATRIX rotateMat = XMMatrixRotationRollPitchYaw(model->getRotationX(), model->getRotationY(), 0.0f);

	//回転マトリクスをクォータニオンに変換
	XMVECTOR quaternion = XMQuaternionRotationMatrix(rotateMat);

	//OBBの回転情報に反映
	obb.SetOBBOrientation(quaternion);
}

/// <summary>
/// 投擲前の溜め処理
/// </summary>
/// <param name="deltaTime">1フレームの処理にかかった時間</param>
void Material::ThrowCharge(double deltaTime)
{
	elapsed += deltaTime;	//経過時間
	force += elapsed;		//投擲力を計算
}

void Material::BeginThrow(const XMVECTOR& dir)
{
	velocity = dir * force;
	state = MaterialState::THROW;
}

/// <summary>
/// 投擲処理
/// </summary>
/// <param name="deltaTime">1フレームの処理にかかった時間</param>
void Material::ThrowMaterial(double deltaTime)
{
	XMVECTOR addForce = velocity * deltaTime;
	model->addPosition(&addForce);
}
