//--------------------------------------------------------------//
//	"vn_object.h"												//
//		オブジェクト基底クラス									//
//													2026/04/01	//
//														Ichii	//
//--------------------------------------------------------------//
#pragma once

#include "../Framework/modelData.h"

//ポリゴン頂点構造体
struct vnVertex3D
{
	float x,y,z;		//座標
	float nx,ny,nz;		//法線
	float r,g,b,a;		//カラー
	float u,v;			//UV
};

class vnObject
{
protected:
	//移動値
	XMVECTOR	Position;
	
	//回転値
	XMVECTOR	Rotation;
	
	//拡大値
	XMVECTOR	Scale;

	//変換行列
	XMMATRIX	Local;
	XMMATRIX	World;

	//親オブジェクト
	vnObject* pParent;

	//実行状態の管理
	bool executeEnable;

	//描画状態の管理
	bool renderEnable;

	////半透明の有無
	//bool transparent;

	////ライティングの有無
	//bool lighting;

	////深度書き込みの有効/無効
	//bool zwrite;

	//描画状態のビット数
	enum eRenderFlag : UINT32
	{
		Transparent = 0x00000001,	//00000001
		Lighting    = 0x00000002,	//00000010
		ZWrite      = 0x00000004,	//00000100
		MaxNum		= 0x00000008,	//00001000
	};

	UINT32 renderFlag;	//描画の合計ビット数

	//静的共通データ
	static D3D12_INPUT_ELEMENT_DESC inputElementDescs[];	//頂点要素
	static ID3D12PipelineState* pPipelineState[eRenderFlag::MaxNum];	//パイプラインステート

	//static ID3D12PipelineState		*pPipelineState;		//パイプラインステート
	//static ID3D12PipelineState		*pPipelineState_NL;		//パイプラインステート（ライティング無し）
	//static ID3D12PipelineState		*pPipelineState_T;		//パイプラインステート（半透明有り）
	//static ID3D12PipelineState      *pPipelineState_T_NL;	//パイプラインステート（半透明有り・ライティング無し）
	//static ID3D12PipelineState		*pPipelineState_ZOff;		//パーティクル用パイプラインステート
	//static ID3D12PipelineState		*pPipelineState_ZOff_NL;	//パーティクル用パイプラインステート（ライティング無し）
	//static ID3D12PipelineState		*pPipelineState_ZOff_T;		//パーティクル用パイプラインステート（半透明有り）
	//static ID3D12PipelineState		*pPipelineState_ZOff_T_NL;	//パーティクル用パイプラインステート（半透明有り・ライティング無し）
	
	//コンスタントバッファ構造体
	struct stConstantBuffer
	{
		XMFLOAT4X4	WVP;			//World*View*Proj
		XMFLOAT4X4	World;			//World
		XMFLOAT4	LightDir;		//平行光源の(逆)方向
		XMFLOAT4	LightCol;		//平行光源の色
		XMFLOAT4	LightAmb;		//環境光の色
		XMFLOAT4	CameraPos;		//カメラのワールド座標
		XMFLOAT4	Diffuse;		//拡散色
		XMFLOAT4	Ambient;		//環境色
		XMFLOAT4	Specular;		//鏡面反射色
		XMFLOAT4	TilingOffset;	//タイリングとオフセット
	};

public:
	//静的共通データ初期化
	static bool initializeCommon();

	//静的共通データ削除
	static void terminateCommon();

	//コンストラクタ
	vnObject();

	//デストラクタ
	virtual ~vnObject();
	
	//システム関数
	virtual void execute();
	virtual void render();

	//移動値の設定
	void setPosition(float x, float y, float z);
	void setPosition(const XMVECTOR *v);
	void setPositionX(float value);
	void setPositionY(float value);
	void setPositionZ(float value);
	void addPosition(float x, float y, float z);
	void addPosition(const XMVECTOR *v);
	void addPositionX(float value);
	void addPositionY(float value);
	void addPositionZ(float value);

	//移動値の取得
	XMVECTOR *getPosition();
	float getPositionX(void);
	float getPositionY(void);
	float getPositionZ(void);


	//回転値の設定
	void setRotation(float x, float y, float z);
	void setRotation(const XMVECTOR *v);
	void setRotationX(float radian);
	void setRotationY(float radian);
	void setRotationZ(float radian);
	void addRotation(float x, float y, float z);
	void addRotation(const XMVECTOR *v);
	void addRotationX(float radian);
	void addRotationY(float radian);
	void addRotationZ(float radian);

	//回転値の取得
	XMVECTOR *getRotation();
	float getRotationX(void);
	float getRotationY(void);
	float getRotationZ(void);
	
	
	//拡大値の設定
	void setScale(float x, float y, float z);
	void setScale(const XMVECTOR *v);
	void setScaleX(float value);
	void setScaleY(float value);
	void setScaleZ(float value);
	void addScale(float x, float y, float z);
	void addScale(const XMVECTOR *v);
	void addScaleX(float value);
	void addScaleY(float value);
	void addScaleZ(float value);

	//拡大値の取得
	XMVECTOR *getScale();
	float getScaleX(void);
	float getScaleY(void);
	float getScaleZ(void);


	//ワールド行列の取得
	XMMATRIX *getWorld();

	//ワールド座標の取得
	void getWorldPosition(XMVECTOR *v);
	float getWorldPositionX();
	float getWorldPositionY();
	float getWorldPositionZ();

	//ワールド行列の設定
	void setWorld(XMMATRIX *m);


	//実行状態の設定
	void setExecuteEnable(bool flag);

	//描画状態の設定
	void setRenderEnable(bool flag);

	//実行状態の取得
	bool isExecuteEnable();

	//描画状態の取得
	bool isRenderEnable();

	//ライディング設定（有効/無効）
	void setLighting(bool flag);

	//ライティング設定状態の取得
	bool getLighting();

	//半透明設定（有効/無効）
	void setTransparent(bool flag);

	//半透明設定状態の取得
	bool getTransparent();
	
	//深度書き込みの有効/無効の設定
	void setZWrite(bool flag);

	//深度書き込みの有効/無効の取得
	bool getZWrite();

	//描画ビットを設定
	void setRenderFlag(eRenderFlag flag, bool value);

	//描画ビットの取得
	bool getRenderFlag(eRenderFlag flag);

	//親オブジェクトの設定
	void setParent(vnObject* pObj);

	//親オブジェクトの取得
	vnObject* getParent();
};
