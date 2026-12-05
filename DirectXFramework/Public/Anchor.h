#pragma once

#include "model.h"
#include "connectable_object.h"

class Anchor : public ConnectableObject
{
private:
	vnModel* model;

public:
	Anchor(const WCHAR* folder, const WCHAR* file, const XMFLOAT3& boxColliderCenter, const XMFLOAT3& boxColliderExtents);	//コンストラクタ
	~Anchor();	//デストラクタ

	vnModel* GetModel() const { return model; }
};