#pragma once

#include "../Object/player.h"
#include "../material.h"
#include "../UI/crosshair_ui.h"
#include "../UI/inventory_ui.h"
#include "../anchor.h"

class SceneMainGame : public vnScene
{
private:
	enum class eGameState
	{
		TITLE,
		GAME,
		RESULT
	};

	static constexpr int ISLANDCOUNT = 0;	//島の生成数
	static constexpr int INITMATERIALCOUNT = 2;	//開始時に生成する資材数	

	eGameState gameState;	//ゲームステート

	Player* player;				//プレイヤー
	CrosshairUI* crosshairUI;	//クロスヘア
	InventoryUI* inventoryUI;	//インベントリUI
	Anchor* anchor;				//アンカー

	vnModel* pShadow;			//影オブジェクト
	vnModel* pGround;			//地面オブジェクト
	vnModel* pSky;				//背景

	Material* targetMat;			//操作対象の資材オブジェクト

	std::vector<vnModel*> islands;		//島オブジェクト
	std::vector<Material*> materials;	//資材オブジェクト

	/*//== 画像 ==
	vnSprite* pTitle;	//タイトル画面
	vnSprite* pStartButton;	//スタートボタン
	vnSprite* pQuitButton;	//終了ボタン
	vnSprite* pTitleButton;	//タイトルへ戻るボタン
	vnSprite* pDescriptionUI;	//説明UI背景
	*/

	int uiIdx;			//インベントリUIの要素番号

	//Rayの情報（カメラ）
	XMVECTOR linePos;	//直線上の一点
	XMVECTOR lineDir;	//直線の方向ベクトル
	float pickupRange;	//Rayの距離

	float holdRange;	//資材保持距離

	//極座標の情報
	float radius;	//半径
	float theta;	//角度θ(平面角,経度)
	float phi;		//角度φ(仰角,緯度)

	bool reverseH;	//水平反転
	bool reverseV;	//垂直反転

	bool isControllable;		//操作可能フラグ
	bool isAddMaterial;			//資材追加フラグ
	bool isDebug = false;		//デバッグ用（確認フラグ）

	/*vnSound* pBGM;	//BGM

	vnSound* pClickSE;	//クリック時の効果音
	vnSound* pClearSE;	//クリア時の効果音
	vnSound* pJumpSE;	//ジャンプ時の効果音
	*/
public:
	
	bool initialize();
	void terminate();
	
	void execute();
	void render();

	void CreateMaterial();							//シーン上に資材を生成
	bool DeleteMaterialData(Material* material);	//シーンから資材削除

	void TitleSetup();	//タイトルの初期設定
};