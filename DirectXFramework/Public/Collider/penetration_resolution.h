#pragma once

class PenetrationResolver
{
public:
	//XMVECTOR PenetrationDistance();		 //OBB‚Ì‰Ÿ‚µ–ß‚µ‹——£‚ğ‹‚ß‚é‹¤’ÊŠÖ”

	void ResolveAABBPenetration();		//AABB * AABB
	void ResolveOBBPenetration();		//OBB * OBB
	void ResolveAABBToOBBPenetration();	//AABB * OBB

	static bool ResolveFloorCollision(vnModel* model, const XMVECTOR& hit, XMVECTOR& velocity, float bottomY);	//‰º–Ê‚Ì‰Ÿ‚µ–ß‚µˆ—
	static bool ResolveWallCollision(vnModel* model, const XMVECTOR& nor, XMVECTOR& vMove);										//³–Ê‚Ì‰Ÿ‚µ–ß‚µˆ—
};
