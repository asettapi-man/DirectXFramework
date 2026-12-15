#pragma once

class PenetrationResolver
{
public:
	//XMVECTOR PenetrationDistance();		 //OBB‚Ì‰Ÿ‚µ–ß‚µ‹——£‚ğ‹‚ß‚é‹¤’ÊŠÖ”

	void ResolveAABBPenetration();		//AABB * AABB
	void ResolveOBBPenetration();		//OBB * OBB
	void ResolveAABBToOBBPenetration();	//AABB * OBB
};
