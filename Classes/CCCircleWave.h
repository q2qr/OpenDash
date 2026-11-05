#ifndef _CC_CIRCLE_WAVE_H
#define _CC_CIRCLE_WAVE_H

#include "cocos2d.h"

class CCCircleWave;

// draw(): 0 -> ccDrawFilledCircle, anything else -> ccDrawCircle (callers only ever set 1)
enum class CircleMode {
	Filled = 0,
	Outline = 1
};

class CCCircleWaveDelegate {
public:
	virtual void circleWaveWillBeRemoved(CCCircleWave* wave) {}
};

class CCCircleWave : public cocos2d::CCNode {
public:
	CCCircleWave();
	virtual ~CCCircleWave();

	static CCCircleWave* create(float startRadius, float endRadius, float duration, bool fadeIn);
	static CCCircleWave* create(float startRadius, float endRadius, float duration, bool fadeIn, bool easeOut);
	bool init(float startRadius, float endRadius, float duration, bool fadeIn, bool easeOut);
	void baseSetup(float radius);

	virtual void draw();
	void followObject(cocos2d::CCNode* target, bool onlyOnce);
	void updatePosition(float dt);
	void removeMeAndCleanup();

	virtual void updateTweenAction(float value, const char* key);

protected:
	cocos2d::CCNode* m_target; // 0xe8

	CC_SYNTHESIZE(float, m_width, Width); // 0xec
	CC_SYNTHESIZE(float, m_radius, Radius); // 0xf0
	CC_SYNTHESIZE(float, m_opacity, Opacity); // 0xf4
	CC_SYNTHESIZE(cocos2d::ccColor3B, m_color, Color); // 0xf8
	CC_SYNTHESIZE(cocos2d::CCPoint, m_position, Position); // 0xfc
	CC_SYNTHESIZE(CircleMode, m_circleMode, CircleMode); // 0x104
	CC_SYNTHESIZE(int, m_lineWidth, LineWidth); // 0x108
	CC_SYNTHESIZE(float, m_opacityMod, OpacityMod); // 0x10c
	CC_SYNTHESIZE(bool, m_blendAdditive, BlendAdditive); // 0x110
	CC_SYNTHESIZE(CCCircleWaveDelegate*, m_delegate, Delegate); // 0x114
};

#endif
