#include "../../framework.h"
#include "../../Framework/environment.h"

//初期化関数
bool SceneGroundTest::initialize()
{	
	//== 生成 ==
	pPlayer = new vnModel(L"data/model/bear/", L"bear.vnm");		//プレイヤー
	pPlayer->setPosition(0.0f, 0.0f, 0.0f);

	WCHAR bg_folder[64], bg_file[64];

	int bg_pattern = 1;
	switch (bg_pattern)
	{
	case 0:
		wsprintf(bg_folder, L"data/model/");
		wsprintf(bg_file, L"noised_ground.vnm");
		break;
	case 1:
		wsprintf(bg_folder, L"data/model/");
		wsprintf(bg_file, L"overpass.vnm");
		break;
	case 2:
		wsprintf(bg_folder, L"data/model/");
		wsprintf(bg_file, L"overpass_000.vnm");
		break;
	case 3:
		wsprintf(bg_folder, L"data/model/");
		wsprintf(bg_file, L"colored_ground.vnm");
		break;
	}

	pGround = new vnModel(bg_folder, bg_file);	//地面

	//シーンに登録
	registerObject(pPlayer);
	registerObject(pGround);

	//== 初期化 ==
	radius = 10.0f;	//半径
	theta = 0.0f;	//角度θ
	phi = 0.0f;		//角度φ

	reverseH = false;	//水平反転
	reverseV = false;	//垂直反転

	velocity = XMVectorSet(0.0f, 0.0f, 0.0f, 0.0f);
	gravity = XMVectorSet(0.0f, -0.01f, 0.0f, 0.0f);

	jumpForce = 0.3f;
	playerGroundID = -1;

	debugLineColor = 0xff00ffff;

	return true;
}

//終了関数
void SceneGroundTest::terminate()
{
	//== 破棄 ==
	deleteObject(pPlayer);
	deleteObject(pGround);
}

//処理関数
void SceneGroundTest::execute()
{
#ifdef _DEBUG
#endif

	//移動方向を示す方向ベクトル
	XMVECTOR vMove = XMVectorSet(0.0f, 0.0f, 0.0f, 0.0f);
	bool isMoving = false;	//プレイヤーの移動フラグ
	float speed = 0.1f;

	if (playerGroundID == 1) speed *= 2.0f;

	if (vnKeyboard::on(DIK_W))
	{
		//pPlayer->addPositionZ(0.05f);
		vMove = XMVectorSetZ(vMove, speed);
		isMoving = true;	//移動中
	}
	if (vnKeyboard::on(DIK_S))
	{
		//pPlayer->addPositionZ(-0.05f);
		vMove = XMVectorSetZ(vMove, -speed);
		isMoving = true;	//移動中
	}
	if (vnKeyboard::on(DIK_D))
	{
		//pPlayer->addPositionX(0.05f);
		vMove = XMVectorSetX(vMove, speed);
		isMoving = true;	//移動中
	}
	if (vnKeyboard::on(DIK_A))
	{
		//pPlayer->addPositionX(-0.05f);
		vMove = XMVectorSetX(vMove, -speed);
		isMoving = true;	//移動中
	}
	if (vnKeyboard::on(DIK_DOWNARROW))
	{
		vMove = XMVectorSetY(vMove, -speed);
		isMoving = true;
	}
	if (vnKeyboard::on(DIK_UPARROW))
	{
		vMove = XMVectorSetY(vMove, speed);
		isMoving = true;
	}

	//プレイヤーの移動ベクトル（vMove）をカメラの角度（theta）に応じて回転
	XMMATRIX mrotate = XMMatrixRotationY(theta);

	//移動ベクトルに回転マトリクスを適用
	vMove = XMVector3TransformNormal(vMove, mrotate);

	{
		//進行方向の地形を調べて進めるか判断
		vnCollide::stLine line;
		line.Pos = *pPlayer->getPosition();
		line.Pos = XMVectorAdd(line.Pos, XMVectorSet(0.0f, 2.0f, 0.0f, 0.0f));
		//line.Dir = XMVector3Normalize(vMove);
		line.Dir = XMVectorSet(0.0f, 0.0f, -1.0f, 0.0f);
		//float length = XMVectorGetX(XMVector3Length(vMove));
		float length = 1.0f;

		XMVECTOR linePosEnd = line.Pos + line.Dir * length;
		vnDebugDraw::Line(&line.Pos, &linePosEnd, debugLineColor);

		//壁との衝突判定
		XMVECTOR hit, nor;	//衝突位置取得変数
		bool result = isCollide(&hit, &nor, &line.Pos, &line.Dir, length);
		//int result = isCollideMesh(&hit, &nor, &line, length);

		if (result == true)
		{
			//衝突があった際の壁ずり処理
			vMove = vMove - XMVector3Dot(vMove, nor) * nor;
		}

		/*if (result >= 0)
		{
			//衝突があった際の壁ずり処理
			vMove = vMove - XMVector3Dot(vMove, nor) * nor;
		}*/

		//プレイヤーの座標に移動ベクトルを加算して更新
		pPlayer->addPosition(&vMove);

		vnFont::print(10.0f, 90.0f, L"wall_result : %s", result ? L"true" : L"false");

		vnFont::print(10.0f, 210.0f, L"line_Pos : %.3f, %.3f, %.3f",
			XMVectorGetX(line.Pos),
			XMVectorGetY(line.Pos),
			XMVectorGetZ(line.Pos)
		);

		vnFont::print(10.0f, 230.0f, L"linePosEnd : %.3f, %.3f, %.3f",
			XMVectorGetX(linePosEnd),
			XMVectorGetY(linePosEnd),
			XMVectorGetZ(linePosEnd)
		);
	}

	//プレイヤーの角度を進行方向に向ける
	if (isMoving)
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
		mSrc = XMMatrixRotationY(pPlayer->getRotationY());
		mDst = XMMatrixRotationY(rotPY);

		//マトリクスをクオータニオンに変換
		qSrc = XMQuaternionRotationMatrix(mSrc);
		qDst = XMQuaternionRotationMatrix(mDst);

		//球面線形補間での中間の姿勢（角度）を計算
		qAns = XMQuaternionSlerp(qSrc, qDst, 0.1f);	//第三引数の数値が大きいほど速く回転する

		//クオータニオンをマトリクスに変換
		mAns = XMMatrixRotationQuaternion(qAns);

		//マトリクスかオイラー角(Y軸回転値)を計算
		float ry = atan2f(-XMVectorGetZ(mAns.r[0]), XMVectorGetZ(mAns.r[2]));

		//計算された中間角度を設定
		pPlayer->setRotationY(ry);	//プレイヤーのY軸の回転角度を更新
	}

	if (vnKeyboard::trg(DIK_SPACE) && playerGroundID != 2)
	{
		if (playerGroundID == 3) jumpForce *= 2.0f;
		velocity = XMVectorSet(0.0f, jumpForce, 0.0f, 0.0f);
	}

	velocity += gravity;	//面との当たり判定が成立していないとき
	pPlayer->addPositionY(XMVectorGetY(velocity));

	vnCollide::stLine line;
	line.Pos = *pPlayer->getPosition();
	line.Pos = XMVectorAdd(line.Pos, XMVectorSet(0.0f, 0.1f, 0.0f, 0.0f));
	//line.Pos = XMVectorAdd(line.Pos, vMove * 1.0f);	//進行方向に5.0f進める
	line.Dir = XMVectorSet(0.0f, -1.0f, 0.0f, 0.0f);
	float length = 0.3f;

	//線分のデバッグ表示
	XMVECTOR linePosEnd = line.Pos + line.Dir * length;
	vnDebugDraw::Line(&line.Pos, &linePosEnd, debugLineColor);
	
	//地面判定
	XMVECTOR hit;	//衝突座標を受け取る変数
	//bool result = isCollide(&hit, NULL, &line.Pos, &line.Dir, length);
	int result = isCollideMesh(&hit, NULL, &line, length);
	playerGroundID = result;

	/*if (result == true)
	{
		//プレイヤーの位置をコライダーの上に移動
		pPlayer->setPositionY(XMVectorGetY(hit));

		//速度をリセット
		velocity = XMVectorZero();
	}*/

	if (result >= 0)
	{
		//isJump = false;

		//プレイヤーの位置をコライダーの上に移動
		pPlayer->setPositionY(XMVectorGetY(hit));

		//速度をリセット
		velocity = XMVectorZero();

		//vnModel_MaterialData* pMat = pGround->getMaterial();
		//vnModel_MeshData* pMesh = pGround->getMesh();
		//
		//pPlayer->setDiffuse(
		//	pMat[pMesh[result].MaterialID].Diffuse[0],	//R
		//	pMat[pMesh[result].MaterialID].Diffuse[1],	//G
		//	pMat[pMesh[result].MaterialID].Diffuse[2],	//B
		//	pMat[pMesh[result].MaterialID].Diffuse[3]	//A
		//);
		
	}

	//落下対策
	if (pPlayer->getPositionY() < -50.0f)
	{
		velocity = XMVectorZero();
		pPlayer->setPosition(0.0f, 0.0f, 0.0f);
	}

	/*if(result == true)
	{
		isJump = false;

		//プレイヤーの位置をコライダーの上に移動
		pPlayer->setPositionY(XMVectorGetY(hit));

		//速度をリセット
		velocity = XMVectorZero();
	}*/

	//マウスの移動量を取得
	float dx = vnMouse::getDX();
	float dy = vnMouse::getDY();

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

	//== カメラ座標の計算 ==
	XMVECTOR camBias = XMVectorSet(0.0f, 1.5f, 0.0f, 0.0f);	//カメラの位置のプレイヤーに対するオフセット
	XMVECTOR camTarget;	//カメラの注視点（プレイヤーの座標 + オフセット）
	XMVECTOR camPos;	//カメラの位置

	//回転していない基準となるベクトル
	XMVECTOR eye = XMVectorSet(0.0f, 0.0f, -radius, 0.0f);

	//回転マトリクスを作成
	XMMATRIX camRotate = XMMatrixRotationRollPitchYaw(phi, theta, 0.0f);

	//基準となるベクトルを回転させる
	eye = XMVector3TransformNormal(eye, camRotate);

	//回転の中心をプレイヤーにする（プレイヤーの座標を加算する）
	eye = XMVectorAdd(eye, *pPlayer->getPosition());

	camPos = XMVectorAdd(eye, camBias);

	//カメラの位置を更新
	vnCamera::setPosition(&camPos);

	//カメラの注視点を更新
	camTarget = XMVectorAdd(*pPlayer->getPosition(), camBias);

	vnCamera::setTarget(&camTarget);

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

	vnDebugDraw::Grid();
	vnDebugDraw::Axis();

	vnFont::print(10.0f, 10.0f, L"PlayerPos: %.3f, %.3f, %.3f",
		pPlayer->getPositionX(),	//x座標
		pPlayer->getPositionY(), 	//y座標
		pPlayer->getPositionZ()		//z座標
	);

	vnFont::print(10.0f, 50.0f, L"PlayerRotY: %.3f",
		pPlayer->getRotationY()		//y軸の回転角度
	);

	vnFont::print(10.0f, 70.0f, L"ground_result : %s", result ? L"true" : L"false");
	vnFont::print(10.0f, 110.0f, L"VertexNum : %d", pGround->getVertexNum());
	vnFont::print(10.0f, 130.0f, L"IndexNum : %d", pGround->getIndexNum());
	vnFont::print(10.0f, 150.0f, L"MeshNum : %d", pGround->getMeshNum());

	vnFont::print(10.0f, 170.0f, L"Hit Mesh : %d", result);
	vnFont::print(10.0f, 190.0f, L"GroundID : %d", playerGroundID);

	vnScene::execute();
}

//描画関数
void SceneGroundTest::render()
{
	////オブジェクトの描画
	//pPlayer->render();
	//pGround->render();
	//pSky->render();

	//for (int i = 0; i < FENCE_NUM; i++)
	//{
	//	pFence[i]->render();
	//}

	DebugLineCollide();

	vnScene::render();
}

bool SceneGroundTest::isCollide(XMVECTOR* out, XMVECTOR* nor, XMVECTOR* linePos, XMVECTOR* lineDir, float length)
{
	bool result = false;	//return用変数

	//地面のモデルから三角形を取り出す
	//頂点配列の数
	int vtxNum = pGround->getVertexNum();

	//インデックス配列の数
	int idxNum = pGround->getIndexNum();

	//頂点配列
	vnVertex3D* vtx = pGround->getVertex();

	//インデックス配列
	LPWORD idx = pGround->getIndex();

	XMMATRIX world = *pGround->getWorld();

	//直線情報
	vnCollide::stLine line;
	line.Pos = *linePos;
	line.Dir = *lineDir;

	//三角形の情報
	vnCollide::stTriangle tri;

	for (int i = 0; i < idxNum; i += 3)
	{
		//各３頂点番号を取得
		int idx0 = idx[i + 0];
		int idx1 = idx[i + 1];
		int idx2 = idx[i + 2];

		//各３頂点の位置を取得
		XMVECTOR vtx0 = XMVectorSet(
			vtx[idx0].x,
			vtx[idx0].y,
			vtx[idx0].z,
			0.0f
		);	//vertex0

		XMVECTOR vtx1 = XMVectorSet(
			vtx[idx1].x,
			vtx[idx1].y,
			vtx[idx1].z,
			0.0f
		);	//vertex1

		XMVECTOR vtx2 = XMVectorSet(
			vtx[idx2].x,
			vtx[idx2].y,
			vtx[idx2].z,
			0.0f
		);	//vertex2

		//ワールド座標に変換
		vtx0 = XMVector3TransformCoord(vtx0, world);
		vtx1 = XMVector3TransformCoord(vtx1, world);
		vtx2 = XMVector3TransformCoord(vtx2, world);

		//平面（三角形）の情報
		tri.fromPoints(&vtx0, &vtx1, &vtx2);

		XMVECTOR hit;

		if (vnCollide::isCollide(&hit, &line, &tri, length))
		{
			*out = hit;
			if (nor) *nor = tri.plane.Normal;
			result = true;
		}
	}
	return result;
}

//線分と地形（三角形群）の衝突を調べる関数（メッシュ単位）
//return -1 : 衝突無し
// >= 0 : メッシュ番号
int SceneGroundTest::isCollideMesh(XMVECTOR* out, XMVECTOR* nor, vnCollide::stLine* line, float length)
{
	int result = -1;	//return用変数

	//地面とプレイヤーの当たり判定
	//頂点配列の数
	int vtxNum = pGround->getVertexNum();

	//インデックス配列の数
	int idxNum = pGround->getIndexNum();

	//メッシュの数
	int meshNum = pGround->getMeshNum();

	//頂点配列
	vnVertex3D* vtx = pGround->getVertex();

	//インデックス配列
	LPWORD idx = pGround->getIndex();

	vnModel_MeshData* pMesh = pGround->getMesh();

	XMMATRIX world = *pGround->getWorld();

	for (int m = 0; m < meshNum; m++)
	{
		//メッシュ単位の情報
		int iNum = pMesh[m].IndexNum;		//メッシュ単位のインデックス数
		int s_idx = pMesh[m].StartIndex;	//メッシュ単位のインデックスの先頭番号

		for (int i = 0; i < iNum; i += 3)
		{
			//各３頂点番号を取得
			int idx0 = idx[s_idx + i + 0];
			int idx1 = idx[s_idx + i + 1];
			int idx2 = idx[s_idx + i + 2];

			//各３頂点の位置を取得
			XMVECTOR vtx0 = XMVectorSet(
				vtx[idx0].x,
				vtx[idx0].y,
				vtx[idx0].z,
				0.0f
			);	//vertex0

			XMVECTOR vtx1 = XMVectorSet(
				vtx[idx1].x,
				vtx[idx1].y,
				vtx[idx1].z,
				0.0f
			);	//vertex1

			XMVECTOR vtx2 = XMVectorSet(
				vtx[idx2].x,
				vtx[idx2].y,
				vtx[idx2].z,
				0.0f
			);	//vertex2

			//ワールド座標に変換
			vtx0 = XMVector3TransformCoord(vtx0, world);
			vtx1 = XMVector3TransformCoord(vtx1, world);
			vtx2 = XMVector3TransformCoord(vtx2, world);

			//平面（三角形）の情報
			/*vnCollide::stTriangle tri;
			tri.fromPoints(&vtx0, &vtx1, &vtx2);

			XMVECTOR hit;
			if (vnCollide::isCollide(&hit, line, &tri))
			{
				//衝突座標を返却用変数に代入
				*out = hit;
				if (nor) *nor = tri.plane.Normal;
				result = m;	//衝突したメッシュ番号を返却
			}*/

			XMVECTOR v1, v2;
			v1 = XMVectorSubtract(vtx1, vtx0);
			v2 = XMVectorSubtract(vtx2, vtx0);

			planeNormal = XMVector3Cross(v1, v2);	//外積で法線ベクトルを求める
			planeNormal = XMVector3Normalize(planeNormal);	//正規化

			XMVECTOR vDot = XMVector3Dot(planeNormal, vtx0);	//ある１頂点と法線ベクトルから内積を求める
			planeDistance = -XMVectorGetX(vDot);	//距離
			
			float s, d;
			XMVECTOR vS = XMVector3Dot(planeNormal, line->Pos);
			s = XMVectorGetX(vS);
			s += planeDistance;

			XMVECTOR vD = XMVector3Dot(planeNormal, line->Pos + line->Dir);
			d = XMVectorGetX(vD);
			d += planeDistance;

			float t = s / (s - d);	//傾き
			float dif = s - d;	//floatの差

			if (fabsf(dif < 0.000001f)) continue;
			if (t < 0) continue;		//Directionの逆側は当たらない（半直線）
			if (t > length) continue;	//一定距離以上当たらない（線分）

			XMVECTOR hit = line->Pos + line->Dir * t;
			
			//①各３頂点の距離を求める（0 -> 1, 1 -> 2, 2 -> 0）
			XMVECTOR edge0 = XMVectorSubtract(vtx1, vtx0);
			XMVECTOR edge1 = XMVectorSubtract(vtx2, vtx1);
			XMVECTOR edge2 = XMVectorSubtract(vtx0, vtx2);

			//rayと各３頂点の位置の差分
			XMVECTOR hitEdge0 = XMVectorSubtract(hit, vtx0);
			XMVECTOR hitEdge1 = XMVectorSubtract(hit, vtx1);
			XMVECTOR hitEdge2 = XMVectorSubtract(hit, vtx2);

			//③　①と②の外積を求める（求めたy成分で触れているか判定する）
			XMVECTOR cross0 = XMVector3Cross(edge0, hitEdge0);
			XMVECTOR cross1 = XMVector3Cross(edge1, hitEdge1);
			XMVECTOR cross2 = XMVector3Cross(edge2, hitEdge2);

			//法線ベクトルとの内積を求める
			float fC = XMVectorGetX(XMVector3Dot(cross0, planeNormal));
			float sC = XMVectorGetX(XMVector3Dot(cross1, planeNormal));
			float tC = XMVectorGetX(XMVector3Dot(cross2, planeNormal));

			if (fC >= 0.0f && sC >= 0.0f && tC >= 0.0f)
			{
				//衝突座標を返却用変数に代入
				*out = hit;
				if (nor) *nor = planeNormal;//tri.plane.Normal;
				result = m;	//衝突したメッシュ番号を返却
			}
		}	//End of Vertex Loop
	}	//End of Mesh Loop
	return result;
}

void SceneGroundTest::DebugLineCollide()
{
	//地面のモデルから三角形を取り出す
//頂点配列の数
	int vtxNum = pGround->getVertexNum();

	//インデックス配列の数
	int idxNum = pGround->getIndexNum();

	//頂点配列
	vnVertex3D* vtx = pGround->getVertex();

	//インデックス配列
	LPWORD idx = pGround->getIndex();

	XMMATRIX world = *pGround->getWorld();

	for (int i = 0; i < idxNum; i += 3)
	{
		//各３頂点番号を取得
		int idx0 = idx[i + 0];
		int idx1 = idx[i + 1];
		int idx2 = idx[i + 2];

		//各３頂点の位置を取得
		XMVECTOR vtx0 = XMVectorSet(
			vtx[idx0].x,
			vtx[idx0].y,
			vtx[idx0].z,
			0.0f
		);	//vertex0

		XMVECTOR vtx1 = XMVectorSet(
			vtx[idx1].x,
			vtx[idx1].y,
			vtx[idx1].z,
			0.0f
		);	//vertex1

		XMVECTOR vtx2 = XMVectorSet(
			vtx[idx2].x,
			vtx[idx2].y,
			vtx[idx2].z,
			0.0f
		);	//vertex2

		//ワールド座標に変換
		vtx0 = XMVector3TransformCoord(vtx0, world);
		vtx1 = XMVector3TransformCoord(vtx1, world);
		vtx2 = XMVector3TransformCoord(vtx2, world);

		vnDebugDraw::Line(&vtx0, &vtx1, debugLineColor);
		vnDebugDraw::Line(&vtx1, &vtx2, debugLineColor);
		vnDebugDraw::Line(&vtx2, &vtx0, debugLineColor);
	}
}
