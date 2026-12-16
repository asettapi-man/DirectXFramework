#pragma once

#include "../sprite.h"

class CrosshairUI
{
private:
	vnSprite* normalCrosshair;	//通常クロスヘア
	vnSprite* actionCrosshair;	//アクション時のクロスヘア

public:
	CrosshairUI();	//コンストラクタ

	inline vnSprite* GetNormalCrosshair() const { return normalCrosshair; }	//通常クロスヘア画像取得
	inline vnSprite* GetActionCrosshair() const { return actionCrosshair; }	//アクションクロスヘア画像取得

	void UpdateCrosshairUI(bool flag);	//クロスヘア表示変更
};