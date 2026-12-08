//--------------------------------------------------------------//
//	"connectable_object.h"										//
//	資材クラス													//
//  アンカーと資材の共通基底クラス								//
//									           最終修正日 12/5	//
//--------------------------------------------------------------//

#pragma once

class ConnectableObject
{
protected:
	bool isConnect;	//接続可能フラグ

public:
	virtual bool CanConnect() const{ return isConnect; }	//接続可能か調べる

	virtual bool GetIsConnect() const { return isConnect; }		//接続可能フラグ取得
	virtual void SetIsConnect(bool flag) { isConnect = flag; }	//接続可能フラグ設定
};