#ifndef _CC_ALERT_CIRCLE_H
#define _CC_ALERT_CIRCLE_H

#include "cocos2d.h"

class CCCircleAlert;

class CCAlertCircle : public cocos2d::CCNode {
public:
	CCAlertCircle() : m_circle(NULL) {}
	virtual ~CCAlertCircle();

	static CCAlertCircle* create();
	virtual bool init();
	virtual void draw();

	CC_SYNTHESIZE_READONLY(CCCircleAlert*, m_circle, Circle); // 0xe8
};

// global helper defined in CCAlertCircle.cpp, used by PlayerObject
float Slerp2D(float a, float b, float t);

#endif
