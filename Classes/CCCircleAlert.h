#ifndef _CC_CIRCLE_ALERT_H
#define _CC_CIRCLE_ALERT_H

#include "cocos2d.h"
#include "CCCircleWave.h"

class CCCircleAlert : public CCCircleWave {
public:
	static CCCircleAlert* create(float startRadius, float endRadius, float duration);
	bool init(float startRadius, float endRadius, float duration);
};

#endif
