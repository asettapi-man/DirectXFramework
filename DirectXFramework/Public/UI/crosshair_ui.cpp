//--------------------------------------------------------------//
//	"crosshair_ui.cpp"											//
//	クロスヘア表示クラス										//
//  クロスヘアの変更や表示を担当								//
//									           最終修正日 12/16	//
//--------------------------------------------------------------//

#include "../../framework.h"
#include "../../Framework/environment.h"
#include "crosshair_ui.h"

// == 定数 ==
constexpr float WIDTH = 200.0f;	//画像の横幅
constexpr float HEIGHT = 200.0f;	//画像の縦幅

/// <summary>
/// コンストラクタ
/// </summary>
CrosshairUI::CrosshairUI()
{
	//クロスヘア画像の初期化
	normalCrosshair = new vnSprite(
		(float)vnMainFrame::screenCenterX,
		(float)vnMainFrame::screenCenterY,
		WIDTH,
		HEIGHT,
		L"data/image/normalCrosshair_white.png"
	);

	actionCrosshair = new vnSprite(
		(float)vnMainFrame::screenCenterX,
		(float)vnMainFrame::screenCenterY,
		WIDTH,
		HEIGHT,
		L"data/image/actionCrosshair_white.png"
	);
}

/// <summary>
/// クロスヘア表示変更
/// </summary>
/// <param name="flag">trueでアクションクロスヘアに変更</param>
void CrosshairUI::UpdateCrosshairUI(bool flag)
{
	//クロスヘアの切り替え
	normalCrosshair->setRenderEnable(!flag);
	actionCrosshair->setRenderEnable(flag);
}
