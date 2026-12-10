#ifndef __GeometryDash__GJSpriteColor__
#define __GeometryDash__GJSpriteColor__

#include "cocos2d.h"

// 2.011: sizeof 0x110 (GJSpriteColor::create @0x272850); a GameObject's main/secondary color channel
class GJSpriteColor : public cocos2d::CCNode {
public:
	GJSpriteColor();
	static GJSpriteColor* create();
	virtual bool init();

	int getColorMode();
	void setDefaultColorMode(int mode);
	void setCustomColorMode(int mode);
	void resetCustomColorMode();

	// declaration order = vtable order (0x1b0..0x1e4)
	CC_SYNTHESIZE_READONLY(int, m_customColorMode, CustomColorMode); // 0xe8
	CC_SYNTHESIZE_READONLY(int, m_defaultColorMode, DefaultColorMode); // 0xec
	CC_SYNTHESIZE(float, m_customOpacityMod, CustomOpacityMod); // 0xf0
	CC_SYNTHESIZE(cocos2d::ccHSVValue, m_hsvValue, HSVValue); // 0xf4
	CC_SYNTHESIZE(bool, m_enableHSV, EnableHSV); // 0x104
	CC_SYNTHESIZE(float, m_baseOpacityMod, BaseOpacityMod); // 0x108
	CC_SYNTHESIZE(bool, m_customBlend, CustomBlend); // 0x10c
	CC_SYNTHESIZE(cocos2d::ccColor3B, m_customColor, CustomColor); // 0x10d
};

#endif
