#ifndef __GeometryDash__GJGroundLayer__
#define __GeometryDash__GJGroundLayer__

#include "cocos2d.h"

// sizeof == 0x134 (operator new in GJGroundLayer::create @0x367fb0, 2.011)
class GJGroundLayer : public cocos2d::CCLayer {
public:
	GJGroundLayer();
	virtual ~GJGroundLayer();
	static GJGroundLayer* create(int groundID, int lineID);
	bool init(int groundID, int lineID);
	virtual void draw();

	virtual void showGround();
	virtual void fadeInGround(float duration);
	virtual void fadeOutGround(float duration);
	void fadeInFinished();

	void deactivateGround();
	void createLine(int lineID);
	void loadGroundSprites(int count, bool firstLayer);
	void updateGroundWidth();
	void updateGroundPos(cocos2d::CCPoint pos);
	void updateGround01Color(cocos2d::ccColor3B color);
	void updateGround02Color(cocos2d::ccColor3B color);
	void updateLineBlend(bool additive);
	void hideShadows();
	void positionGround(float y);
	float getGroundY();

	// variables
	CC_SYNTHESIZE_READONLY(cocos2d::CCSprite*, m_groundSprite3, GroundSprite3); // 0x118 ground texture sprite holding the tiled ground sprites
	CC_SYNTHESIZE_READONLY(cocos2d::CCSprite*, m_groundSprite4, GroundSprite4); // 0x11c second ground layer (groundSquare_%02d_2_001.png, ground IDs 8..11 only)
	CC_SYNTHESIZE_READONLY(float, m_groundWidth, GroundWidth); // 0x120 ground texture width
	CC_SYNTHESIZE_READONLY(cocos2d::CCSprite*, m_line, Line); // 0x124
	CC_SYNTHESIZE_READONLY(bool, m_isActive, IsActive); // 0x128
	bool m_lineBlending; // 0x129 floor line uses additive blending
	float m_groundYOffset; // 0x12c 128 - ground texture height
	int m_lineID; // 0x130 1 or 2 (floorLine_%02d_001.png)
};

class GJFlyGroundLayer : public GJGroundLayer {
public:
	virtual ~GJFlyGroundLayer();
	static GJFlyGroundLayer* create();
	bool init();
};

#endif
