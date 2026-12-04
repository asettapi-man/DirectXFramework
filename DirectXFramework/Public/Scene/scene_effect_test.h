#pragma once

#include "../Object/cube.h"
#include "../effect.h"

class SceneEffectTest : public vnScene
{
private:
	vnEmitter* pEmitter;	//エミッター

	//極座標の情報
	float radius;	//半径
	float theta;	//角度θ(平面角,経度)
	float phi;		//角度φ(仰角,緯度)

	//操作の種類
	int column;	//行
	int	row;	//列

	enum class eOperation
	{
		On,
		Off,
	};

	eOperation e[5][3];

public:
	
	bool initialize();
	void terminate();
	
	void execute();
	void render();
};
