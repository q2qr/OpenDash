#ifndef __GeometryDash__LoadingCircle__
#define __GeometryDash__LoadingCircle__

#include "cocos2d.h"

// size 0x194
class LoadingCircle : public cocos2d::CCLayerColor {
public:
	LoadingCircle();
	CREATE_FUNC(LoadingCircle);
	bool init();

	void show();
	void fadeAndRemove();

	void draw();
	void registerWithTouchDispatcher();
	bool ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	void ccTouchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	void ccTouchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	void ccTouchCancelled(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);

	CC_SYNTHESIZE_READONLY(cocos2d::CCSprite*, m_circle, Circle); // 0x188
	CC_SYNTHESIZE(cocos2d::CCNode*, m_targetScene, TargetScene); // 0x18c
	CC_SYNTHESIZE(bool, m_darkOverlay, DarkOverlay); // 0x190
};

#endif
