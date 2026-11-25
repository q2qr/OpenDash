#ifndef _CC_CIRCLE_WAVE_H
#define _CC_CIRCLE_WAVE_H

#include "cocos2d.h"

// draw(): 0 -> ccDrawFilledCircle, anything else -> ccDrawCircle (callers only ever set 1)
enum class CircleMode {
	Filled = 0,
	Outline = 1
};

// 1.3: sizeof == 0x168 (operator new in CCCircleWave::create @0x1351a4, which memsets the object to 0 and inlines
// the constructor, so there is no user-provided constructor here: `new CCCircleWave()` value-initializes).
class CCCircleWave : public cocos2d::CCNode {
public:
	virtual ~CCCircleWave();

	static CCCircleWave* create(float startRadius, float endRadius, float duration, bool fadeIn);
	bool init(float startRadius, float endRadius, float duration, bool fadeIn);
	void baseSetup(float radius);

	virtual void draw();
	void followObject(cocos2d::CCNode* target);
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void updatePosition(float dt = 0.0f);

	virtual void updateTweenAction(float value, const char* key);

protected:
	cocos2d::CCNode* m_target; // 0x128

	CC_SYNTHESIZE(float, m_width, Width); // 0x12c
	CC_SYNTHESIZE(float, m_radius, Radius); // 0x130
	CC_SYNTHESIZE(float, m_opacity, Opacity); // 0x134
	CC_SYNTHESIZE(cocos2d::ccColor3B, m_color, Color); // 0x138
	CC_SYNTHESIZE(cocos2d::CCPoint, m_position, Position); // 0x13c
	CC_SYNTHESIZE(CircleMode, m_circleMode, CircleMode); // 0x15c
	CC_SYNTHESIZE(int, m_lineWidth, LineWidth); // 0x160
	CC_SYNTHESIZE(float, m_opacityMod, OpacityMod); // 0x164
};

#endif
