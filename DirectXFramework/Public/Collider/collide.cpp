//--------------------------------------------------------------//
//	"vn_collide.h"												//
//		衝突演算のインターフェース								//
//													2026/11/10	//
//														Ichii	//
//--------------------------------------------------------------//

#include "../../framework.h"
#include "../../Framework/environment.h"

//２点から直線の情報を作成
void vnCollide::stLine::fromPoints(const XMVECTOR* p1, const XMVECTOR* p2)
{
	Pos = *p1;							//始点
	Dir = XMVectorSubtract(*p2, *p1);	//方向
	Dir = XMVector3Normalize(Dir);
}

//３点から平面の情報を作成
void vnCollide::stPlane::fromPoints(const XMVECTOR* p1, const XMVECTOR* p2, const XMVECTOR* p3)
{
	XMVECTOR v, w;
	v = XMVectorSubtract(*p3, *p1);
	w = XMVectorSubtract(*p2, *p1);
	Normal = XMVector3Cross(v, w);
	Normal = XMVector3Normalize(Normal);
	Distance = -XMVectorGetX(XMVector3Dot(Normal, *p1));
}

//３点から三角形の情報を作成
void vnCollide::stTriangle::fromPoints(const XMVECTOR* p1, const XMVECTOR* p2, const XMVECTOR* p3)
{
	plane.fromPoints(p1, p2, p3);
	v[0] = *p1;
	v[1] = *p2;
	v[2] = *p3;
}

//直線と点の最近傍距離を示す直線上の点を求める
void vnCollide::closesPoint(XMVECTOR* ret, const stLine* line, const XMVECTOR* pos)
{
	XMVECTOR v;
	v = XMVectorSubtract(*pos, line->Dir);

	float vx = XMVectorGetX(v);
	float vy = XMVectorGetY(v);
	float vz = XMVectorGetZ(v);
	if (ISZERO(vx) && ISZERO(vy) && ISZERO(vz))
	{
		//Lineの視点と点が一致
		*ret = line->Pos;
		return;
	}

	float dot = XMVectorGetX(XMVector3Dot(v, line->Dir));
	*ret = line->Pos + line->Dir * dot;
}

//直線と平面の交点を調べる
bool vnCollide::isCollide(XMVECTOR* hit, const stLine* line, const stPlane* plane, float length)
{
	float s, d;
	XMVECTOR vS = XMVector3Dot(plane->Normal, line->Pos);
	s = XMVectorGetX(vS);
	s += plane->Distance;

	XMVECTOR vD = XMVector3Dot(plane->Normal, line->Pos + line->Dir);
	d = XMVectorGetX(vD);
	d += plane->Distance;

	//平行の関係
	if (ISZERO(s - d)) return false;

	float t = s / (s - d);	//傾き

	if (t < 0.0f || t > length) return false;

	*hit = line->Pos + line->Dir * t;

	return true;
}

//直線と三角形の交点を調べる
bool vnCollide::isCollide(XMVECTOR* hit, const stLine* line, const stTriangle* tri, float length)
{
	//平面と平行であればfalse
	if (!vnCollide::isCollide(hit, line, &tri->plane, length)) return false;

	//衝突判定
	//三角形の辺のベクトル作成
	XMVECTOR edge0 = XMVectorSubtract(tri->v[1], tri->v[0]);
	XMVECTOR edge1 = XMVectorSubtract(tri->v[2], tri->v[1]);
	XMVECTOR edge2 = XMVectorSubtract(tri->v[0], tri->v[2]);

	//衝突点と三角形の各頂点のベクトル作成
	XMVECTOR hitEdge0 = XMVectorSubtract(*hit, tri->v[0]);
	XMVECTOR hitEdge1 = XMVectorSubtract(*hit, tri->v[1]);
	XMVECTOR hitEdge2 = XMVectorSubtract(*hit, tri->v[2]);

	//三角形の辺と衝突点のベクトルの外積を計算（法線ベクトルと同じ方向かどうかを判定するため）
	XMVECTOR cross0 = XMVector3Cross(edge0, hitEdge0);
	XMVECTOR cross1 = XMVector3Cross(edge1, hitEdge1);
	XMVECTOR cross2 = XMVector3Cross(edge2, hitEdge2);

	//外積と法線ベクトルの内積を計算
	float dot0 = XMVectorGetX(XMVector3Dot(cross0, tri->plane.Normal));
	float dot1 = XMVectorGetX(XMVector3Dot(cross1, tri->plane.Normal));
	float dot2 = XMVectorGetX(XMVector3Dot(cross2, tri->plane.Normal));

	//内積の値がすべて+または-か調べる
	if ((dot0 > 0.0f && dot1 > 0.0f && dot2 > 0.0f)
		|| (dot0 < 0.0f && dot1 < 0.0f && dot2 < 0.0f))
	{
		return true;
	}
	else
	{
		return false;
	}
}

int vnCollide::isCollide(XMVECTOR* hit, const stLine* line, const stSphere* sphere)
{
	int ret = 0;	//出力結果

	XMVECTOR v = XMVectorSubtract(line->Pos, sphere->Pos);
	float vx = XMVectorGetX(v);
	float vy = XMVectorGetY(v);
	float vz = XMVectorGetZ(v);

	if (ISZERO(vx) && ISZERO(vy) && ISZERO(vz))
	{
		//直線が球中心に重なっている場合
		hit[ret++] = line->Pos + line->Dir * sphere->Radius;
		hit[ret++] = line->Pos + line->Dir * (-sphere->Radius);
	}
	else
	{
		XMVECTOR nv = XMVector3Normalize(v);

		XMVECTOR vdt = XMVector3Dot(nv, line->Dir);
		XMVECTOR vdl = XMVector3Length(v);
		float dt = XMVectorGetX(vdt);
		//範囲指定
		if (dt > 1.0f) dt = 1.0f;
		else if (dt < -1.0f) dt = -1.0f;

		float dl = XMVectorGetX(vdl);
		float dr = dl * sqrt(1.0f - dt * dt);	//直線と球中心の最近傍距離


		if (dr <= sphere->Radius)
		{
			//球の半径より直線が近ければ衝突
			float dq = sqrtf(sphere->Radius * sphere->Radius - dr * dr);
			float ds = dl * dt;
			float dm = ds - dq;	//直線の視点からの各衝突位置（マイナス側）
			float dp = ds + dq;	//直線の視点からの各衝突位置（プラス側）
			hit[ret++] = line->Pos + line->Dir * (-dm);
			if (!ISZERO(dq))
			{
				hit[ret++] = line->Pos + line->Dir * (-dp);
			}
		}
	}
	return ret;
}
