#ifndef __GeometryDash__GJGroundLayer__
#define __GeometryDash__GJGroundLayer__

#include "cocos2d.h"

// 1.3: sizeof == 0x144 (operator new in GJGroundLayer::create @0x181e10, which memsets the object to 0 and inlines
// the constructor, so there is no user-provided constructor here: `new GJGroundLayer()` value-initializes).
// showGround/fadeInGround/fadeOutGround are not virtual in 1.3 (the vtable has only draw and the two getters).
class GJGroundLayer : public cocos2d::CCLayer {
public:
	~GJGroundLayer();
	static GJGroundLayer* create();
	bool init();
	void draw();

	void showGround();
	void fadeInGround(float duration);
	void fadeOutGround(float duration);

	// variables
	CC_SYNTHESIZE_READONLY(cocos2d::CCSprite*, m_groundSprite, GroundSprite); // 0x13c
	CC_SYNTHESIZE_READONLY(float, m_groundWidth, GroundWidth); // 0x140
};

#endif
