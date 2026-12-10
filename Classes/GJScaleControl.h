#ifndef _GJ_SCALE_CONTROL_H_
#define _GJ_SCALE_CONTROL_H_

#include "cocos2d.h"

class GameObject;
class Slider;

// 2.011: vtable order scaleChanged, scaleChangeBegin, scaleChangeEnded (empty bodies @0x2b61d0..0x2b61f0)
class GJScaleControlDelegate {
public:
	virtual void scaleChanged(float scale) {}
	virtual void scaleChangeBegin() {}
	virtual void scaleChangeEnded() {}
};

// 2.011: size 0x130 (operator new in GJScaleControl::create @0x2cf2c0; ctor inlined there)
class GJScaleControl : public cocos2d::CCLayer {
public:
	GJScaleControl();
	virtual ~GJScaleControl();
	static GJScaleControl* create();
	virtual bool init();

	virtual bool ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	virtual void ccTouchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	virtual void ccTouchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	virtual void ccTouchCancelled(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);

	void sliderChanged(cocos2d::CCObject* sender);
	void finishTouch();
	void loadValues(GameObject* object, cocos2d::CCArray* objects);
	float scaleFromValue(float value);
	float valueFromScale(float scale);
	void updateLabel(float scale);

	Slider* m_slider; // 0x118
	int m_touchID; // 0x11c (-1: no touch)
	float m_value; // 0x120 (scale at touch begin / last move)
	bool m_snapToOne; // 0x124 (set by loadValues; moves between 0.97 and 1.03 snap to 1)
	cocos2d::CCLabelBMFont* m_scaleLabel; // 0x128
	CC_SYNTHESIZE(GJScaleControlDelegate*, m_delegate, Delegate); // 0x12c (vtable 0x228/0x22c)
};

#endif
