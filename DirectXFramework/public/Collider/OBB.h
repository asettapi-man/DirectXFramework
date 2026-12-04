#pragma once

class OBB
{
private:
	static constexpr DWORD DEBUGLINECOLOR = 0xff00ff00;	//デバッグ用の線の色

	BoundingOrientedBox localOBB;	//基準となるOBB
	BoundingOrientedBox worldOBB;	//変換を行うOBB
	bool isEnable;	//当たり判定有効フラグ

public:
	OBB();	//コンストラクタ

	//初期化
	void Initialize(const XMFLOAT3& center, const XMFLOAT3& extents, const XMFLOAT4 orientation);

	//当たり判定の設定
	bool Intersects(const OBB& other) const;	//AABB同士の当たり判定

	inline BoundingOrientedBox& GetWorldOBB() { return worldOBB; }	//変換用OBBの取得
	inline bool GetEnable() { return isEnable; }					//当たり判定有効フラグの取得

	inline void SetOBBCenter(const XMFLOAT3& center) { worldOBB.Center = center; }									//OBBのCenter設定
	inline void SetOBBExtents(const XMFLOAT3& extents) { worldOBB.Extents = extents; }								//OBBのExtents設定
	inline void SetOBBOrientation(const XMVECTOR& quaternion) { XMStoreFloat4(&worldOBB.Orientation, quaternion); }	//OBBのOrientation設定
	inline void SetEnable(bool enable) { isEnable = enable; }														//当たり判定有効フラグの設定

	//==デバッグ用==
	//当たり判定の線表示
	void DebugLineRenderer();
};
