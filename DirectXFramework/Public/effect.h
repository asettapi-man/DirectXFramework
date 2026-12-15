//--------------------------------------------------------------//
//	"vn_effect.h"												//
//		エフェクト(パーティクル)クラス							//
//													2026/12/01	//
//														Ichii	//
//--------------------------------------------------------------//
#pragma once

//パーティクル
class vnParticle
{
public:
	XMVECTOR Pos;			//位置		
	XMVECTOR Vel;			//速度
	XMVECTOR Col;			//色
	float    Size;			//サイズ
	float	 Life;			//寿命
	float    LifeMax;		//寿命の初期値
};

//エミッター
class vnEmitter : public vnObject
{
public:
	struct stDesc
	{
		WCHAR texture_file[128];	//ファイル名

		float Emission;				//放出数（個/秒）

		float LifeMin;				//寿命の最小値
		float LifeMax;				//寿命の最大値

		bool enableColorOverLifetime;
		bool enableAlphaOverLifetime;
		bool enableSizeOverLifetime;

		XMVECTOR ColorMin;			//色の最小値
		XMVECTOR ColorMax;			//色の最大値
		float SizeMin;				//サイズの最小値
		float SizeMax;				//サイズの最大値
	};

private:
	vnParticle* pParticle;	//パーティクル配列

	stDesc desc;

	bool emit;	//パーティクル放出フラグ

	//頂点データ
	vnVertex3D* vtx;

	//インデックスデータ
	WORD* idx;

	//描画されるインデックス数
	int IndexNum;

	//頂点バッファ
	ID3D12Resource* vertBuff;
	D3D12_VERTEX_BUFFER_VIEW vertexBufferView;

	//インデックスバッファ
	ID3D12Resource* pIndexBuffer;
	D3D12_INDEX_BUFFER_VIEW indexBufferView;

	//テクスチャ
	ID3D12Resource* texbuff;
	//定数バッファ
	ID3D12Resource* constBuff;
	ID3D12DescriptorHeap* basicDescHeap;
	stConstantBuffer* pConstBuffer;

	//マテリアル関連
	XMVECTOR	Diffuse;		//拡散色
	XMVECTOR	Ambient;		//環境色
	XMVECTOR	Specular;		//鏡面反射色
	XMVECTOR    TillingOffset;	//タイリングとオフセット

	//頂点データへの各種情報の設定
	virtual void setVertexPosition();

public:
	vnEmitter(stDesc* desc);
	virtual ~vnEmitter();

	virtual void execute();

	virtual void render();

	void setEmit(bool flag);

	bool getEmit();
};