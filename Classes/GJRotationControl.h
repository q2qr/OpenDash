#ifndef __GeometryDash__GJRotationControl__
#define __GeometryDash__GJRotationControl__

#include "cocos2d.h"

class GJRotationControlDelegate {
public:
	virtual void angleChanged(float delta) {}
	virtual void angleChangeBegin() {}
	virtual void angleChangeEnded() {}
};

// size 0x13c (operator new in GJRotationControl::create); the free-rotate knob of the editor
class GJRotationControl : public cocos2d::CCLayer {
public:
	GJRotationControl();
	virtual ~GJRotationControl() {}
	static GJRotationControl* create();
	virtual bool init();
	virtual void draw();
	virtual bool ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	virtual void ccTouchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	virtual void ccTouchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	virtual void ccTouchCancelled(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);

	void setAngle(float angle);
	void updateSliderPosition(cocos2d::CCPoint pos);
	void finishTouch();

	cocos2d::CCPoint m_cursorDifference; // 0x118 (touch position - knob position at touch start)
	cocos2d::CCPoint m_controlPosition; // 0x120
	cocos2d::CCSprite* m_controlSprite; // 0x128
	float m_startValue; // 0x12c (angle when the touch began)
	float m_currentValue; // 0x130
	int m_touchID; // 0x134 (-1 = no touch)
	CC_SYNTHESIZE(GJRotationControlDelegate*, m_delegate, Delegate); // 0x138
};

#endif /* defined(__GeometryDash__GJRotationControl__) */
