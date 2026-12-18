//--------------------------------------------------------------//
//	"vn_effect.cpp"												//
//		エフェクト(パーティクル)クラス							//
//													2026/12/01	//
//														Ichii	//
//--------------------------------------------------------------//
#include "../framework.h"
#include "../Framework/environment.h"

//パーティクルの最大数
#define vnPARTICLE_MAX	(1024)

vnEmitter::vnEmitter(stDesc* pDesc)
{
	//パーティクルの作成 & 初期化
	pParticle = new vnParticle[vnPARTICLE_MAX];

	for (int i = 0; i < vnPARTICLE_MAX; i++)
	{
		pParticle[i].Pos = XMVectorSet(0.0f, 0.0f, 0.0f, 0.0f);
		pParticle[i].Vel = XMVectorSet(0.0f, 0.0f, 0.0f, 0.0f);
		pParticle[i].Life = 0.0f;
	}

	//描画情報の初期化
	HRESULT hr = S_OK;

	TexMetadata metadata = {};
	ScratchImage scratchImg = {};

	texbuff = NULL;
	basicDescHeap = NULL;

	//テクスチャの拡張子
	if (pDesc->texture_file == NULL)
	{
		MessageBoxW(hWnd, L"テクスチャの読み込みに失敗しました。", L"エラー", MB_OK | MB_ICONERROR);
	}

	const WCHAR* ext = wcsrchr(pDesc->texture_file, L'.');

	//テクスチャの読み込み
	if (ext != NULL)
	{
		if (wcscmp(ext, L".tga") == 0 || wcscmp(ext, L".TGA") == 0)
		{
			hr = LoadFromTGAFile(pDesc->texture_file, TGA_FLAGS_NONE, &metadata, scratchImg);
		}
		else
		{
			hr = LoadFromWICFile(pDesc->texture_file, WIC_FLAGS_NONE, &metadata, scratchImg);
		}
		if (hr == S_OK)
		{
			const Image* img = scratchImg.GetImage(0, 0, 0);

			D3D12_HEAP_PROPERTIES texHeapProp = {};
			texHeapProp.Type = D3D12_HEAP_TYPE_CUSTOM;
			texHeapProp.CPUPageProperty = D3D12_CPU_PAGE_PROPERTY_WRITE_BACK;
			texHeapProp.MemoryPoolPreference = D3D12_MEMORY_POOL_L0;
			texHeapProp.CreationNodeMask = 0;
			texHeapProp.VisibleNodeMask = 0;

			D3D12_RESOURCE_DESC resDesc = {};
			resDesc.Format = metadata.format;
			resDesc.Width = metadata.width;
			resDesc.Height = (UINT)metadata.height;
			resDesc.DepthOrArraySize = (UINT16)metadata.arraySize;
			resDesc.SampleDesc.Count = 1;
			resDesc.SampleDesc.Quality = 0;
			resDesc.MipLevels = (UINT16)metadata.mipLevels;
			resDesc.Dimension = static_cast<D3D12_RESOURCE_DIMENSION>(metadata.dimension);
			resDesc.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;
			resDesc.Flags = D3D12_RESOURCE_FLAG_NONE;

			hr = vnDirect3D::getDevice()->CreateCommittedResource(
				&texHeapProp,
				D3D12_HEAP_FLAG_NONE,
				&resDesc,
				D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,
				nullptr,
				IID_PPV_ARGS(&texbuff)
			);
			texbuff->SetName(L"vnEffect::texbuff");

			hr = texbuff->WriteToSubresource(0,
				NULL,
				img->pixels,
				(UINT)img->rowPitch,
				(UINT)img->slicePitch
			);
		}
	}

	{
		D3D12_DESCRIPTOR_HEAP_DESC descHeapDesc = {};
		descHeapDesc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE;
		descHeapDesc.NodeMask = 0;
		descHeapDesc.NumDescriptors = 2;
		descHeapDesc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV;
		hr = vnDirect3D::getDevice()->CreateDescriptorHeap(&descHeapDesc, IID_PPV_ARGS(&basicDescHeap));

		//定数バッファ
		D3D12_HEAP_PROPERTIES constHeapProp = {};
		constHeapProp.Type = D3D12_HEAP_TYPE_UPLOAD;
		constHeapProp.CPUPageProperty = D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
		constHeapProp.MemoryPoolPreference = D3D12_MEMORY_POOL_UNKNOWN;
		constHeapProp.CreationNodeMask = 1;
		constHeapProp.VisibleNodeMask = 1;

		D3D12_RESOURCE_DESC constDesc = {};
		constDesc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
		constDesc.Width = ((sizeof(stConstantBuffer) + 0xff) & ~0xff);
		constDesc.Height = 1;
		constDesc.DepthOrArraySize = 1;
		constDesc.MipLevels = 1;
		constDesc.Format = DXGI_FORMAT_UNKNOWN;
		constDesc.SampleDesc.Count = 1;
		constDesc.Flags = D3D12_RESOURCE_FLAG_NONE;
		constDesc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
		hr = vnDirect3D::getDevice()->CreateCommittedResource(
			&constHeapProp,
			D3D12_HEAP_FLAG_NONE,
			&constDesc,
			D3D12_RESOURCE_STATE_GENERIC_READ,
			nullptr,
			IID_PPV_ARGS(&constBuff)
		);
		constBuff->SetName(L"vnEffect::constBuff");

		D3D12_CPU_DESCRIPTOR_HANDLE basicHeapHandle = basicDescHeap->GetCPUDescriptorHandleForHeapStart();
		//シェーダリソースビューの作成
		if (texbuff != NULL)
		{
			//テクスチャビュー作成
			D3D12_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
			srvDesc.Format = metadata.format;
			srvDesc.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
			srvDesc.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D;
			srvDesc.Texture2D.MipLevels = 1;

			vnDirect3D::getDevice()->CreateShaderResourceView(texbuff,
				&srvDesc,
				basicHeapHandle
			);
		}
		else
		{
			vnDirect3D::getDevice()->CreateShaderResourceView(vnDirect3D::getWhiteTexture(),
				vnDirect3D::getWhiteTextueViewDesc(),
				basicHeapHandle
			);
		}
		basicHeapHandle.ptr += vnDirect3D::getDevice()->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);


		D3D12_CONSTANT_BUFFER_VIEW_DESC cbvDesc = {};
		cbvDesc.BufferLocation = constBuff->GetGPUVirtualAddress();
		cbvDesc.SizeInBytes = (UINT)constBuff->GetDesc().Width;
		//定数バッファビューの作成
		vnDirect3D::getDevice()->CreateConstantBufferView(&cbvDesc, basicHeapHandle);

		hr = constBuff->Map(0, NULL, (void**)&pConstBuffer);
	}

	{//頂点バッファ
		const int vnum = vnPARTICLE_MAX * 4;

		const UINT vertexBufferSize = sizeof(vnVertex3D) * vnum;

		D3D12_HEAP_PROPERTIES heapprop = {};
		heapprop.Type = D3D12_HEAP_TYPE_UPLOAD;
		heapprop.CPUPageProperty = D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
		heapprop.MemoryPoolPreference = D3D12_MEMORY_POOL_UNKNOWN;

		D3D12_RESOURCE_DESC resdesc = {};
		resdesc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
		resdesc.Width = vertexBufferSize;
		resdesc.Height = 1;
		resdesc.DepthOrArraySize = 1;
		resdesc.MipLevels = 1;
		resdesc.Format = DXGI_FORMAT_UNKNOWN;
		resdesc.SampleDesc.Count = 1;
		resdesc.Flags = D3D12_RESOURCE_FLAG_NONE;
		resdesc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;

		hr = vnDirect3D::getDevice()->CreateCommittedResource(
			&heapprop,
			D3D12_HEAP_FLAG_NONE,
			&resdesc,
			D3D12_RESOURCE_STATE_GENERIC_READ,
			NULL,
			IID_PPV_ARGS(&vertBuff)
		);
		vertBuff->SetName(L"vnEffect::vertBuff");

		hr = vertBuff->Map(0, NULL, reinterpret_cast<void**>(&vtx));

		vertexBufferView.BufferLocation = vertBuff->GetGPUVirtualAddress();
		vertexBufferView.StrideInBytes = sizeof(vnVertex3D);
		vertexBufferView.SizeInBytes = vertexBufferSize;
	}

	{//インデックスバッファ
		const int inum = vnPARTICLE_MAX * 6;
		const UINT indexBufferSize = sizeof(WORD) * inum;

		D3D12_HEAP_PROPERTIES heapprop = {};
		heapprop.Type = D3D12_HEAP_TYPE_UPLOAD;
		heapprop.CPUPageProperty = D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
		heapprop.MemoryPoolPreference = D3D12_MEMORY_POOL_UNKNOWN;

		D3D12_RESOURCE_DESC resdesc = {};
		resdesc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
		resdesc.Width = indexBufferSize;
		resdesc.Height = 1;
		resdesc.DepthOrArraySize = 1;
		resdesc.MipLevels = 1;
		resdesc.Format = DXGI_FORMAT_UNKNOWN;
		resdesc.SampleDesc.Count = 1;
		resdesc.Flags = D3D12_RESOURCE_FLAG_NONE;
		resdesc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;

		hr = vnDirect3D::getDevice()->CreateCommittedResource(
			&heapprop,
			D3D12_HEAP_FLAG_NONE,
			&resdesc,
			D3D12_RESOURCE_STATE_GENERIC_READ,
			nullptr,
			IID_PPV_ARGS(&pIndexBuffer)
		);
		pIndexBuffer->SetName(L"vnEffect::pIndexBuffer");

		//インデックスデータのコピー
		pIndexBuffer->Map(0, nullptr, (void**)&idx);

		//インデックスバッファビューを作成
		indexBufferView.BufferLocation = pIndexBuffer->GetGPUVirtualAddress();
		indexBufferView.Format = DXGI_FORMAT_R16_UINT;
		indexBufferView.SizeInBytes = indexBufferSize;

		//インデックスデータの初期化
		memset(idx, 0, sizeof(WORD)* inum);
	}

	//頂点データの初期化
	for (int i = 0; i < vnPARTICLE_MAX; i++)
	{
		//頂点カラーを設定
		vtx[i * 4 + 0].r = 1.0f;	vtx[i * 4 + 0].g = 1.0f;	vtx[i * 4 + 0].b = 1.0f;	vtx[i * 4 + 0].a = 1.0f;
		vtx[i * 4 + 1].r = 1.0f;	vtx[i * 4 + 1].g = 1.0f;	vtx[i * 4 + 1].b = 1.0f;	vtx[i * 4 + 1].a = 1.0f;
		vtx[i * 4 + 2].r = 1.0f;	vtx[i * 4 + 2].g = 1.0f;	vtx[i * 4 + 2].b = 1.0f;	vtx[i * 4 + 2].a = 1.0f;
		vtx[i * 4 + 3].r = 1.0f;	vtx[i * 4 + 3].g = 1.0f;	vtx[i * 4 + 3].b = 1.0f;	vtx[i * 4 + 3].a = 1.0f;

		//uvを設定
		vtx[i * 4 + 0].u = 0.0f;	vtx[i * 4 + 0].v = 0.0f;
		vtx[i * 4 + 1].u = 1.0f;	vtx[i * 4 + 1].v = 0.0f;
		vtx[i * 4 + 2].u = 0.0f;	vtx[i * 4 + 2].v = 1.0f;
		vtx[i * 4 + 3].u = 1.0f;	vtx[i * 4 + 3].v = 1.0f;
	}

	IndexNum = 0;

	//マテリアル関連
	Diffuse = XMVectorSet(1.0f, 1.0f, 1.0f, 1.0f);
	Ambient = XMVectorSet(0.0f, 0.0f, 0.0f, 0.0f);
	Specular = XMVectorSet(0.0f, 0.0f, 0.0f, 1.0f);
	TillingOffset = XMVectorSet(1.0f, 1.0f, 0.0f, 0.0f);

	desc = *pDesc;

	emit = true;

	setTransparent(true);

	setLighting(false);

	setZWrite(false);
}

vnEmitter::~vnEmitter()
{
	SAFE_RELEASE(basicDescHeap);
	SAFE_RELEASE(texbuff);
	SAFE_RELEASE(constBuff);
	SAFE_RELEASE(vertBuff);
	SAFE_RELEASE(pIndexBuffer);

	delete[] pParticle;
}

void vnEmitter::execute()
{
	XMVECTOR world;
	getWorldPosition(&world);

	//パーティクルの放出
	float currentEmission = 0;	//放出数
	for (int i = 0; i < vnPARTICLE_MAX; i++)
	{
		if (!emit) break;

		if (pParticle[i].Life > 0.0f) continue;	//放出中は対象外

		//放出の初期設定
		pParticle[i].Pos = world;
		pParticle[i].Vel = XMVectorSet(
			(float)(rand() % 2000) / 1000.0f - 1.0f,	//-1 ~ 1
			(float)(rand() % 1000) / 1000.0f,			//-1 ~ 1
			(float)(rand() % 2000) / 1000.0f - 1.0f,	//-1 ~ 1
			0.0f);
		pParticle[i].Vel *= 0.15f;

		float rate = (float)(rand() % 1000) / 1000.0f;
		pParticle[i].Life = (desc.LifeMax - desc.LifeMin) * rate + desc.LifeMin * (1 - rate);
		pParticle[i].LifeMax = pParticle[i].Life;

		XMVECTOR col;
		float rateR = (float)(rand() % 1000) / 1000.0f;
		float rateG = (float)(rand() % 1000) / 1000.0f;
		float rateB = (float)(rand() % 1000) / 1000.0f;
		float rateA = (float)(rand() % 1000) / 1000.0f;
		float colR = (XMVectorGetX(desc.ColorMax) - XMVectorGetX(desc.ColorMin)) * rateR + XMVectorGetX(desc.ColorMin) * (1 - rateR);
		float colG = (XMVectorGetX(desc.ColorMax) - XMVectorGetX(desc.ColorMin)) * rateG + XMVectorGetX(desc.ColorMin) * (1 - rateG);
		float colB = (XMVectorGetX(desc.ColorMax) - XMVectorGetX(desc.ColorMin)) * rateB + XMVectorGetX(desc.ColorMin) * (1 - rateB);
		float colA = (XMVectorGetX(desc.ColorMax) - XMVectorGetX(desc.ColorMin)) * rateA + XMVectorGetX(desc.ColorMin) * (1 - rateA);
		pParticle[i].Col = XMVectorSet(colR, colG, colB, colA);

		rate = (float)(rand() % 1000) / 1000.0f;
		pParticle[i].Size = (desc.SizeMax - desc.SizeMin) * rate + desc.SizeMin * (1 - rate);

		currentEmission++;

		if (currentEmission > desc.Emission) break;
	}

	//パーティクルの動作
	for (int i = 0; i < vnPARTICLE_MAX; i++)
	{
		if (pParticle[i].Life <= 0.0f) continue;	//放出中は対象外

		pParticle[i].Pos = XMVectorAdd(pParticle[i].Pos, pParticle[i].Vel);
		pParticle[i].Life -= 1.0f;
	}
}

void vnEmitter::setVertexPosition()
{
#ifdef _DEBUG
	//4頂点をビルボードにする
	IndexNum = 0;

	//カメラのビューマトリクスを取得
	XMMATRIX mBillboard = *vnCamera::getView();

	//移動成分を除去
	mBillboard.r[3] = XMVectorSet(0.0f, 0.0f, 0.0f, 1.0f);

	//逆行列を計算（※アフィン変換の回転成分のみのため、転置行列と同じになる）
	mBillboard = XMMatrixTranspose(mBillboard);

	XMVECTOR worldPos;	//ワールド座標の取得
	getWorldPosition(&worldPos);

	int index = 0;
	for (int i = 0; i < vnPARTICLE_MAX; i++)
	{
		if (pParticle[i].Life <= 0.0f) continue;

		float overLifeTime = pParticle[i].Life / pParticle[i].LifeMax;

		XMVECTOR v[4];	//基本座標
		v[0] = XMVectorSet(-pParticle[i].Size,  pParticle[i].Size, 0.0f, 0.0f);
		v[1] = XMVectorSet( pParticle[i].Size,  pParticle[i].Size, 0.0f, 0.0f);
		v[2] = XMVectorSet(-pParticle[i].Size, -pParticle[i].Size, 0.0f, 0.0f);
		v[3] = XMVectorSet( pParticle[i].Size, -pParticle[i].Size, 0.0f, 0.0f);

		//基本座標（BasePos）にビルボードマトリクスを乗算
		for (int j = 0; j < 4; j++)
		{
			v[j] = XMVector3TransformNormal(v[j], mBillboard);

			//パーティクルの位置に変換
			v[j] = XMVectorAdd(v[j], pParticle[i].Pos);

			//描画用頂点に設定
			vtx[i * 4 + j].x = XMVectorGetX(v[j]);
			vtx[i * 4 + j].y = XMVectorGetY(v[j]);
			vtx[i * 4 + j].z = XMVectorGetZ(v[j]);

			vtx[i * 4 + j].r = XMVectorGetX(pParticle[i].Col);
			vtx[i * 4 + j].g = XMVectorGetY(pParticle[i].Col);
			vtx[i * 4 + j].b = XMVectorGetZ(pParticle[i].Col);
			vtx[i * 4 + j].a = XMVectorGetW(pParticle[i].Col * overLifeTime);
		}

		//インデックスを設定
		idx[index * 6 + 0] = index * 4 + 0; idx[index * 6 + 1] = index * 4 + 1; idx[index * 6 + 2] = index * 4 + 2;
		idx[index * 6 + 3] = index * 4 + 1; idx[index * 6 + 4] = index * 4 + 3; idx[index * 6 + 5] = index * 4 + 2;
		index++;

		IndexNum += 6;

		//vnDebugDraw::Line(&v[0], &v[1]);
		//vnDebugDraw::Line(&v[1], &v[3]);
		//vnDebugDraw::Line(&v[3], &v[2]);
		//vnDebugDraw::Line(&v[2], &v[0]);

		//vnDebugDraw::Line(&pParticle[i].pos, &Position, 0xff000000);
	}
#endif
}

void vnEmitter::render()
{
	setVertexPosition();

#if 1
	//ワールドマトリクスの計算
	XMMATRIX trans = XMMatrixTranslation(getPositionX(), getPositionY(), getPositionZ());
	XMMATRIX rotate = XMMatrixRotationRollPitchYaw(getRotationX(), getRotationY(), getRotationZ());
	XMMATRIX scale = XMMatrixScaling(getScaleX(), getScaleY(), getScaleZ());
	Local = scale * rotate * trans;

	if (pParent == NULL)
	{
		World = Local;
	}
	else
	{
		World = Local * (*pParent->getWorld());
	}

	XMMATRIX W = XMMatrixIdentity();
	XMMATRIX WVP = *vnCamera::getScreen();

	//頂点座標の設定
	setVertexPosition();

	//コンスタントバッファに情報を設定
	XMStoreFloat4x4(&pConstBuffer->WVP, XMMatrixTranspose(WVP));
	XMStoreFloat4x4(&pConstBuffer->World, W);
	XMStoreFloat4(&pConstBuffer->LightDir, *vnLight::getILightDir());
	XMStoreFloat4(&pConstBuffer->LightCol, *vnLight::getLightColor());
	XMStoreFloat4(&pConstBuffer->LightAmb, *vnLight::getAmbient());
	XMStoreFloat4(&pConstBuffer->CameraPos, *vnCamera::getPosition());
	XMStoreFloat4(&pConstBuffer->Diffuse, Diffuse);
	XMStoreFloat4(&pConstBuffer->Ambient, Ambient);
	XMStoreFloat4(&pConstBuffer->Specular, Specular);
	XMStoreFloat4(&pConstBuffer->TilingOffset, TillingOffset);

	vnDirect3D::getCommandList()->SetPipelineState(pPipelineState[vnObject::renderFlag]);

	vnDirect3D::getCommandList()->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	vnDirect3D::getCommandList()->SetDescriptorHeaps(1, &basicDescHeap);
	vnDirect3D::getCommandList()->SetGraphicsRootDescriptorTable(0, basicDescHeap->GetGPUDescriptorHandleForHeapStart());
	vnDirect3D::getCommandList()->IASetVertexBuffers(0, 1, &vertexBufferView);
	vnDirect3D::getCommandList()->IASetIndexBuffer(&indexBufferView);
	
	vnDirect3D::getCommandList()->DrawIndexedInstanced(IndexNum, 1, 0, 0, 0);
#endif
}

void vnEmitter::setEmit(bool flag)
{
	emit = flag;
}

bool vnEmitter::getEmit()
{
	return emit;
}
