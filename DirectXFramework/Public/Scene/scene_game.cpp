#include "../../framework.h"
#include "../../Framework/environment.h"
#include "../../Public/time_manager.h"

// == 定数 ==
constexpr int ISLANDCOUNT = 1;	//島の生成数
constexpr int INITMATERIALCOUNT = 3;	//開始時に生成する資材数	

//初期化関数
bool SceneMainGame::initialize()
{	
	//== 生成 ==
	player = new Player(L"data/model/bear/", L"bear.vnm", XMFLOAT3(0.0f, 1.3f, 0.0f), XMFLOAT3(0.5f, 1.3f, 0.5f));
	player->Initialize();

	crosshairUI = new CrosshairUI();

	inventoryUI = new InventoryUI();
	inventoryUI->Initialize();

	anchor = new Anchor(L"data/model/", L"CheckerFlag.vnm", XMFLOAT3(0.0f, 0.0f, 0.0f), XMFLOAT3(1.0f, 3.0f, 1.0f));
	anchor->GetModel()->setPosition(0.0f, 0.0f, 30.0f);
	anchor->GetModel()->setRotationY(90.0f);
	XMFLOAT3 centerPos = XMFLOAT3(
		anchor->GetModel()->getPositionX(),
		anchor->GetModel()->getPositionY() + anchor->GetAABB().GetBoundingBox().Extents.y,
		anchor->GetModel()->getPositionZ()
	);

	anchor->GetAABB().SetBoundingBoxCenter(centerPos);

	pShadow = new vnModel(L"data/model/", L"shadow.vnm");		//影
	pShadow->setRenderEnable(false);
	pShadow->setTransparent(true);	//影の半透明を有効
	pShadow->setPositionY(0.01f);	//影の位置を少し浮かせる	Z-Fighting対策

	//DIffuse : デフォルト(1, 1, 1, 1)	※wが半透明度
	//Ambient : デフォルト(0, 0, 0, 0)
	//Specular: デフォルト(0, 0, 0, 1)	※w（強度）は0以下にしない

	pSky = new vnModel(L"data/model/", L"skydome.vnm");			//背景
	pSky->setLighting(false);		//背景のライティングを無効

	targetMat = nullptr;	//初期化時には対象の資材がないためnullとする

	for (int i = 0; i < ISLANDCOUNT; i++)
	{
		vnModel* model = new vnModel(L"data/model/", L"overpass.vnm");
		//vnModel* model = new vnModel(L"data/model/Island/ForestIsland/", L"ForestIsland.vnm");
		islands.push_back(model);
		islands[i]->setPosition(0.0f, -2.2f, 70.0f * i);
	}

	for (int i = 0; i < INITMATERIALCOUNT; i++)
	{
		Material* material = new Material(MaterialType::WOOD);
		materials.push_back(material);
		materials[i]->GetModel()->setPosition(0.0f, 10.0f, 5.0f * (i + 1) + 2.5f);

		materials[i]->Initialize();
	}

	//== 画像 ==
	/*pTitle = new vnSprite(
		(float)vnMainFrame::screenCenterX,
		(float)vnMainFrame::screenCenterY,
		vnMainFrame::screenWidth,
		vnMainFrame::screenHeight,
		L"data/image/Title.png"
	);

	pStartButton = new vnSprite(
		(float)vnMainFrame::screenCenterX,
		(float)vnMainFrame::screenCenterY + 100.0f,
		400.0f,
		100.0f,
		L"data/image/startButton.png"
	);

	pQuitButton = new vnSprite(
		(float)vnMainFrame::screenCenterX,
		(float)vnMainFrame::screenCenterY + 250.0f,
		400.0f,
		100.0f,
		L"data/image/quitButton.png"
	);

	pTitleButton = new vnSprite(
		(float)vnMainFrame::screenCenterX,
		(float)vnMainFrame::screenCenterY + 250.0f,
		400.0f,
		100.0f,
		L"data/image/titleButton.png"
	);
	pTitleButton->setRenderEnable(false);	//非表示

	pDescriptionUI = new vnSprite(
		(float)vnMainFrame::screenWidth - 90.0f,
		(float)vnMainFrame::screenHeight - 70.0f,
		180.0f,
		60.0f,
		L""
	);
	pDescriptionUI->setRenderEnable(false);	//非表示

	for (int i = 0; i < vnSprite::VertexNum; i++)
	{
		pDescriptionUI->vtx[i].r = 0.0f;
		pDescriptionUI->vtx[i].g = 0.0f;
		pDescriptionUI->vtx[i].b = 0.0f;
		pDescriptionUI->vtx[i].a = 0.5f;
	}

	pBGM = new vnSound(L"data/sound/bgm.wav");	//BGM
	pClickSE = new vnSound(L"data/sound/cursor2.wav");	//クリック時の効果音
	pClearSE = new vnSound(L"data/sound/clear.wav");	//クリア時の効果音
	pJumpSE = new vnSound(L"data/sound/jump.wav");	//ジャンプ時の効果音
	*/
	//シーンに登録
	registerObject(player->GetModel());
	registerObject(pSky);
	registerObject(anchor->GetModel());

	for (int i = 0; i < ISLANDCOUNT; i++)
	{
		registerObject(islands[i]);
	}

	for (int i = 0; i < INITMATERIALCOUNT; i++)
	{
		registerObject(materials[i]->GetModel());
	}

	//== 半透明のオブジェクトは不透明の後に描画する ==
	registerObject(pShadow);

	//== 画像 ==
	registerObject(crosshairUI->GetNormalCrosshair());
	registerObject(crosshairUI->GetActionCrosshair());

	crosshairUI->GetActionCrosshair()->setRenderEnable(false);

	/*registerObject(pTitle);
	registerObject(pStartButton);
	registerObject(pQuitButton);
	registerObject(pTitleButton);
	registerObject(pDescriptionUI);
	*/

	//== 初期化 ==
	linePos = XMVectorZero();	//Rayの位置
	lineDir = XMVectorZero();	//Rayの方向
	pickupRange = 5.0f;			//Rayの長さ

	holdRange = 4.0f;			//資材保持距離

	radius = 10.0f;	//半径
	theta = 0.0f;	//角度θ
	phi = 0.0f;		//角度φ

	reverseH = false;	//水平反転
	reverseV = false;	//垂直反転

	isControllable = true;	//操作可能フラグ
	isAddMaterial = true;	//資材追加可能フラグ

	gameState = eGameState::GAME;	//ゲームステートの初期化
	return true;
}

//終了関数
void SceneMainGame::terminate()
{
	deleteObject(player->GetModel());
	deleteObject(pSky);
	deleteObject(anchor->GetModel());

	for (int i = 0; i < ISLANDCOUNT; i++)
	{
		deleteObject(islands[i]);
	}

	for (std::size_t i = 0; i < materials.size(); i++)
	{
		deleteObject(materials[i]->GetModel());
	}

	deleteObject(pShadow);

	//== 破棄 ==
	delete player;
	delete targetMat;

	//== 画像 ==
	deleteObject(crosshairUI->GetNormalCrosshair());
	deleteObject(crosshairUI->GetActionCrosshair());

	/*deleteObject(pTitle);
	deleteObject(pStartButton);
	deleteObject(pQuitButton);
	deleteObject(pTitleButton);
	deleteObject(pDescriptionUI);

	//== 効果音 ==
	delete(pClickSE);
	delete(pClearSE);
	delete(pJumpSE);
	*/
}

//処理関数
void SceneMainGame::execute()
{
	PlayerInput input = {0.0f, 0.0f, false, false};	//プレイヤー入力情報

	//スプリント入力処理
	if (vnKeyboard::on(DIK_LSHIFT))
	{
		input.isSprint = true;
	}

	//移動入力処理
	if (vnKeyboard::on(DIK_W))
	{
		input.moveZ = 1.0f;
		input.isMoving = true;	//移動中
	}
	if (vnKeyboard::on(DIK_S))
	{
		input.moveZ = -1.0f;
		input.isMoving = true;	//移動中
	}
	if (vnKeyboard::on(DIK_D))
	{
		input.moveX = 1.0f;
		input.isMoving = true;	//移動中
	}
	if (vnKeyboard::on(DIK_A))
	{
		input.moveX = -1.0f;
		input.isMoving = true;	//移動中
	}

	//ジャンプ入力処理
	if (vnKeyboard::trg(DIK_SPACE) && !player->GetIsJump())
	{
		input.isJump = true;
	}

	player->Execute(TimeManager::GetDeltaTime(), theta, input);
	inventoryUI->Execute(uiIdx);

	bool t = CheckWallCollision();

	bool e = CheckFloorCollisiion();

	bool test = player->CheckPlayerCollision(anchor->GetAABB());

	//pShadow->setPosition(player->getModel()->getPosition());	//影の座標をプレイヤーの座標に合わせる
	pShadow->setPositionY(0.01f);	//影の座標を少し浮かせる	Z-Fighting対策

	crosshairUI->UpdateCrosshairUI(false);

	//==インベントリUI処理==
	inventoryUI->SetIsVisible(vnKeyboard::on(DIK_TAB));

	//インベントリスロットを選択していれば処理
	if (inventoryUI->GetIsSelected())
	{
		player->GetInventory().DeleteMaterial(player->GetInventory().GetInventory()[uiIdx]);
		inventoryUI->DeleteInventorySlot(inventoryUI->GetInventoryUI()[uiIdx]);
		CreateMaterial();

		inventoryUI->SetIsSelected(false);
	}

	//インベントリ画面非表示中かつ資材の状態が回転状態であれば視点移動をキャンセル
	if (!inventoryUI->GetIsVisible()
		&& (targetMat == nullptr || targetMat->GetState() != MaterialState::ROTATE))
	{
		//マウスの移動量を取得
		float dx = (float)vnMouse::getDX();
		float dy = (float)vnMouse::getDY();

		const float value_r = 0.5f * 3.141592f / 180.0f;	//ラジアン角度

		//角度の更新
		if (reverseH)
		{
			dx = -dx;	//水平反転
		}
		if (reverseV)
		{
			dy = -dy;	//垂直反転
		}

		theta += dx * value_r;
		phi += dy * value_r;

		//角度の制限
		if (phi > 1.5f)
		{
			phi = 1.5f;
		}
		else if (phi < -1.5f)
		{
			phi = -1.5f;
		}

		isDebug = true;
	}
	else
	{
		isDebug = false;
	}

	//== １人称カメラ座標の計算 ==
	XMVECTOR camBias = XMVectorSet(0.0f, 2.0f, 0.0f, 0.0f);		//カメラの位置のプレイヤーに対するオフセット
	XMVECTOR camTarget;	//カメラの注視点（プレイヤーの座標 + オフセット）
	XMVECTOR camPos;	//カメラの位置

	//回転していない基準となるベクトル
	XMVECTOR eye = XMVectorSet(0.0f, 0.0f, -radius, 0.0f);//XMVectorSet(0.0f, 0.0f, -0.01f, 0.0f);

	//回転マトリクスを作成
	XMMATRIX camRotate = XMMatrixRotationRollPitchYaw(phi, theta, 0.0f);

	//基準となるベクトルを回転させる
	eye = XMVector3TransformNormal(eye, camRotate);

	//回転の中心をプレイヤーにする（プレイヤーの座標を加算する）
	eye = XMVectorAdd(eye, *player->GetModel()->getPosition());

	camPos = XMVectorAdd(eye, camBias);

	//カメラの位置を更新
	vnCamera::setPosition(&camPos);

	//カメラの注視点を更新
	camTarget = XMVectorAdd(*player->GetModel()->getPosition(), camBias);

	vnCamera::setTarget(&camTarget);

	XMVECTOR cameraForward = XMVector3Normalize(XMVectorSubtract(camTarget, camPos));	//カメラが見ている方向ベクトル

	linePos = camPos;			//始点
	lineDir = cameraForward;	//方向

	XMVECTOR holdPos = linePos + lineDir * holdRange;

	//シーン内にある資材すべて処理する
	float hitDistance = 0.0f;	//衝突点からカメラの位置までの距離を返す
	for (std::size_t i = 0; i < materials.size(); i++)
	{
		//OBBとRayの判定
		if (materials[i]->GetOBB().GetBOB().Intersects(
			linePos,
			lineDir,
			hitDistance)
			&& hitDistance <= pickupRange)
		{
			crosshairUI->UpdateCrosshairUI(true);

			targetMat = materials[i];	//衝突対象の資材

			//投擲状態であれば処理しない
			if (targetMat->GetState() != MaterialState::THROW)
			{
				if (!vnMouse::onR())
				{
					//何もしていない状態
					targetMat->SetMaterialState(MaterialState::NONE);
				}
				else if (vnMouse::onL())
				{
					//投擲力チャージ状態
					targetMat->SetMaterialState(MaterialState::CHARGE);
				}
				else if (targetMat->GetState() == MaterialState::CHARGE && vnMouse::relL())
				{
					//投擲状態
					targetMat->BeginThrow(lineDir);
				}
				else if (vnKeyboard::on(DIK_R))
				{
					//回転状態
					targetMat->SetMaterialState(MaterialState::ROTATE);
				}
				else
				{
					//右クリック押下中は保持状態
					targetMat->SetMaterialState(MaterialState::HOLD);
				}
			}

			if (vnKeyboard::trg(DIK_E))
			{
				//Eキー押下でインベントリに資材追加
				isAddMaterial = player->AddMaterial(targetMat);
				if (isAddMaterial) DeleteMaterialData(targetMat);
				if (materials.empty()) break;	//シーン上に資材が無いなら処理終了
			}
		}

		materials[i]->Execute(TimeManager::GetDeltaTime(), holdPos);
	}

	if (targetMat != nullptr && targetMat->GetState() == MaterialState::THROW)
	{
		//資材同士の衝突
		for (std::size_t i = 0; i < materials.size(); i++)
		{
			if (targetMat->GetOBB().Intersects(materials[i]->GetOBB()))
			{
				if (!materials[i]->CanConnect()) continue;
				targetMat->SetIsConnect(true);
			}
		}

		//アンカーとの当たり判定
		if (targetMat->GetOBB().GetBOB().Intersects(anchor->GetAABB().GetBoundingBox()))
		{
			targetMat->SetIsConnect(true);							//接続可能にする
		}
	}

	vnDebugDraw::Grid();
	vnDebugDraw::Axis();

	vnFont::print((float)vnMainFrame::screenWidth - 150.0f, (float)vnMainFrame::screenHeight - 100.0f, L"操作説明");
	vnFont::print((float)vnMainFrame::screenWidth - 150.0f, (float)vnMainFrame::screenHeight - 80.0f, L"移動 : W A S D");
	vnFont::print((float)vnMainFrame::screenWidth - 150.0f, (float)vnMainFrame::screenHeight - 60.0f, player->GetIsJump() ? 0x7fffb84a : 0xffffb84a, L"ジャンプ : Space");
	
	pSky->setPosition(vnCamera::getPosition());

	vnScene::execute();

	/*if (!pBGM->isPlaying())
	{
		pBGM->play();
	}*/

	switch (gameState)
	{
	case eGameState::TITLE:
	{
		break;
	}
	case eGameState::GAME:
		vnFont::setColor(0xffffb84a);

		if (isControllable)
		{

#ifdef _DEBUG
			if (vnKeyboard::on(DIK_LSHIFT))
			{
				player->GetModel()->addPositionY(1.0f);
			}
			if (vnKeyboard::on(DIK_LCONTROL))
			{
				player->GetModel()->addPositionY(-1.0f);
			}

			if (vnKeyboard::trg(DIK_G))
			{
				//重力フラグの設定変更
				player->SetIsGravity(!player->GetIsGravity());
			}

			// == パラメーター表示（デバッグ用）
			vnFont::print(10.0f, 0.0f, L"player_vMove : %.3f, %.3f, %.3f",
				XMVectorGetX(player->GetvMove()),
				XMVectorGetY(player->GetvMove()),
				XMVectorGetZ(player->GetvMove())
			);

			vnFont::print(10.0f, 20.0f, L"player_velocity : %.3f, %.3f, %.3f",
				XMVectorGetX(player->GetVelocity()),
				XMVectorGetY(player->GetVelocity()),
				XMVectorGetZ(player->GetVelocity())
			);

			vnFont::print(10.0f, 40.0f, L"player_playerPos : %.3f, %.3f, %.3f",
				player->GetModel()->getPositionX(),
				player->GetModel()->getPositionY(),
				player->GetModel()->getPositionZ()
			);

			vnFont::print(10.0f, 60.0f, L"Camera_Pos : %.3f, %.3f, %.3f",
				vnCamera::getPositionX(),
				vnCamera::getPositionY(),
				vnCamera::getPositionZ()
			);

			vnFont::print(10.0f, 90.0f, L"player_speedDown : %.3f",
				player->GetSpeedDown()
			);

			vnFont::print(10.0f, 110.0f, L"inventory_totalWeight : %.3f",
				player->GetInventory().GetTotalWeight()
			);

			vnFont::print(10.0f, 140.0f, L"isControllable : %s", isControllable ? L"true" : L"false");

			vnFont::print(10.0f, 160.0f, L"isDebug : %s", isDebug ? L"true" : L"false");

			vnFont::print(10.0f, 180.0f, L"isAddMaterial : %s", isAddMaterial ? L"true" : L"false");

			vnFont::print(10.0f, 200.0f, L"holdPos : %.3f, %.3f, %.3f",
				XMVectorGetX(holdPos),
				XMVectorGetY(holdPos),
				XMVectorGetZ(holdPos)
			);

			vnFont::print(10.0f, 220.0f, L"Inventory_materialNum : %zu",
				player->GetInventory().GetInventory().size()
			);

			vnFont::print(10.0f, 240.0f, L"InventoryUI_slotNum : %zu",
				inventoryUI->GetInventoryUI().size()
			);

			vnFont::print(10.0f, 260.0f, L"InventoryUI_isInventoryUIRender : %s", inventoryUI->GetIsVisible() ? L"true" : L"false");

			if (targetMat != nullptr)
			{
				vnFont::print(10.0f, 300.0f, L"targetMat_isHold : %s",
					targetMat->GetIsHold() ? L"true" : L"false"
				);

				vnFont::print(10.0f, 320.0f, L"targetMat_isThrow : %s",
					targetMat->GetIsThrow() ? L"true" : L"false"
				);

				vnFont::print(10.0f, 340.0f, L"targetMat_MaterialState : %d", (int)targetMat->GetState());

				vnFont::print(10.0f, 360.0f, L"targetMat_Rotate : %.3f, %.3f, %.3f",
					targetMat->GetModel()->getRotationX(),
					targetMat->GetModel()->getRotationY(),
					targetMat->GetModel()->getRotationZ()
				);

				vnFont::print(10.0f, 380.0f, L"targetMat_force : %.3f",
					targetMat->GetForce()
				);
			}

			vnFont::print(10.0f, 400.0f, L"test : %s", test ? L"true" : L"false");

			vnFont::print(10.0f, 420.0f, L"player_isGravity : %s", player->GetIsGravity() ? L"true" : L"false");

			vnFont::print(10.0f, 440.0f, L"player_isJump : %s", player->GetIsJump() ? L"true" : L"false");

			vnFont::print(10.0f, 460.0f, L"FootCollision : %s", e ? L"true" : L"false");

			vnFont::print(10.0f, 480.0f, L"WallCollision : %s", t ? L"true" : L"false");

			for (std::size_t i = 0; i < materials.size(); i++)
			{
				vnFont::print(400.0f, i * 20.0f, L"materials %d : %.3f, %.3f, %.3f",
					i,
					materials[i]->GetModel()->getPositionX(),
					materials[i]->GetModel()->getPositionY(),
					materials[i]->GetModel()->getPositionZ()
				);
			}

			vnFont::print((float)vnMainFrame::screenWidth - 150.0f, 0.0f, L"DeltaTime : %.3f", TimeManager::GetDeltaTime());
#endif

			////極座標 -> 直交座標の変換
			//float cx = radius * cosf(theta) * cosf(phi);
			//float cy = radius * sinf(phi);
			//float cz = radius * sinf(theta) * cosf(phi);

			////回転の中心をプレイヤーにする（プレイヤーの座標を加算する）
			//cx += pPlayer->getPositionX();
			//cy += pPlayer->getPositionY();
			//cz += pPlayer->getPositionZ();

			////カメラの位置を更新
			//vnCamera::setPosition(cx, cy, cz);

			//ビルボードオブジェクト
		}
		break;

	case eGameState::RESULT:
		vnFont::setColor(0xffffb84a);
		vnFont::print((float)vnMainFrame::screenWidth - 150.0f, (float)vnMainFrame::screenHeight - 100.0f, L"操作説明");
		vnFont::print((float)vnMainFrame::screenWidth - 150.0f, (float)vnMainFrame::screenHeight - 80.0f, L"移動 : W A S D");
		vnFont::print((float)vnMainFrame::screenWidth - 150.0f, (float)vnMainFrame::screenHeight - 60.0f, player->GetIsJump() ? 0x7fffb84a : 0xffffb84a, L"ジャンプ : Space");

		vnFont::setColor(0xffff0000);
		vnFont::print((float)vnMainFrame::screenCenterX, (float)vnMainFrame::screenCenterY, L"ゴール！");
		break;
	}
}

//描画関数
void SceneMainGame::render()
{
	vnScene::render();

	player->Render();

	if (inventoryUI->GetIsVisible())
	{
		inventoryUI->Render(player->GetInventory());
	}

#ifdef _DEBUG
	anchor->Render();	//アンカーの当たり判定表示

	for (std::size_t i = 0; i < materials.size(); i++)
	{
		materials[i]->Render();	//当たり判定の枠組み表示
	}

	for (int i = 0; i < ISLANDCOUNT; i++)
	{
		vnCollide::DebugLineCollide(islands[i]);
	}
#endif
}

/// <summary>
/// シーン上に資材を生成
/// </summary>
void SceneMainGame::CreateMaterial()
{
	Material* material = new Material(MaterialType::WOOD);
	XMVECTOR holdPos = linePos + lineDir * holdRange;
	material->GetModel()->setPosition(&holdPos);

	material->Initialize();

	materials.push_back(material);

	registerObject(materials.back()->GetModel());
}

/// <summary>
/// シーンから資材削除
/// </summary>
/// <param name="material">削除対象</param>
/// <returns></returns>
bool SceneMainGame::DeleteMaterialData(Material* material)
{
	auto itr = std::find(materials.begin(), materials.end(), material);

	if (itr != materials.end())
	{
		materials.erase(itr);
		deleteObject(material->GetModel());
		return true;
	}

	return false;
}

/// <summary>
/// タイトルの初期設定
/// </summary>
void SceneMainGame::TitleSetup()
{
	//プレイヤーの初期化
	//player->getModel()->setPosition(0.0f, 0.0f, 0.0f);	//位置
	//player->getModel()->setRotationY(0.0f);	//Y軸回転

	isControllable = true;
}

//島とプレイヤーの衝突判定（胴体）
bool SceneMainGame::CheckWallCollision()
{
	std::array<vnCollide::stRay, RAYCOUNT> bodies = player->GetBodiesRay();
	XMVECTOR hit, nor;	//出力用
	vnCollide::stRay hitRay;
	bool ret = false;

	//for (int i = 0; i < ISLANDCOUNT; i++)
	//{
	//	for (std::size_t j = 0; j < RAYCOUNT; j++)
	//	{

	//	}
	//}

	ret = vnCollide::isCollideModel(&hit, &nor, islands[0], &bodies[0].line, bodies[0].length);

	player->SetIsBodyHit(ret);

	if (!ret) return false;

	//プレイヤーを押し戻す
	player->OnWallCollision(nor, hitRay);
	return true;
}

//島とプレイヤーの衝突判定（足元）
bool SceneMainGame::CheckFloorCollisiion()
{
	std::array<vnCollide::stRay, RAYCOUNT> feet = player->GetFeetRay();

	XMVECTOR hit, nor;	//出力用
	bool ret = false;
	//for (int i = 0; i < ISLANDCOUNT; i++)
	//{

	//}
	for (std::size_t j = 0; j < RAYCOUNT; j++)
	{
		ret = vnCollide::isCollideModel(&hit, &nor, islands[0], &feet[j].line, feet[j].length);
		if (ret) break;
	}

	player->SetIsFootHit(ret);

	if (!ret) return false;

	//プレイヤーを押し戻す
	player->OnFloorCollision(hit);
	return true;
}
