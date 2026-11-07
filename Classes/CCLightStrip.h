#ifndef _CC_LIGHT_STRIP_H
#define _CC_LIGHT_STRIP_H

#include "cocos2d.h"

// One ray of a CCLightFlash: a trapezoid that tweens its "width"/"height" outwards.
class CCLightStrip : public cocos2d::CCNode {
public:
	CCLightStrip();

	static CCLightStrip* create(float fromWidth, float toWidth, float toHeight, float duration, float delay);
	bool init(float fromWidth, float toWidth, float toHeight, float duration, float delay);

	virtual void draw();
	virtual void updateTweenAction(float value, const char* key);

protected:
	float m_fromWidth; // 0xe8
	float m_toWidth; // 0xec
	float m_toHeight; // 0xf0
	float m_duration; // 0xf4

	CC_SYNTHESIZE(cocos2d::ccColor3B, m_color, Color); // 0xf8
	CC_SYNTHESIZE(float, m_opacity, Opacity); // 0xfc
	CC_SYNTHESIZE(float, m_width, Width); // 0x100
	CC_SYNTHESIZE(float, m_height, Height); // 0x104
};

#endif
