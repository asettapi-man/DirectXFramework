#pragma once

#include "model.h"
#include "connectable_object.h"
#include "Collider/AABB.h"

class Anchor : public ConnectableObject
{
private:
	AABB aabb;
	vnModel* model;

public:
	Anchor(const WCHAR* folder, const WCHAR* file, const XMFLOAT3& center, const XMFLOAT3& extents);	//コンストラクタ
	~Anchor();	//デストラクタ

	void Render();	//描画処理

	vnModel* GetModel() const { return model; }
	AABB& GetAABB() { return aabb; }
};