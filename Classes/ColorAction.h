#ifndef _COLOR_ACTION_H_
#define _COLOR_ACTION_H_

#include "cocos2d.h"

// 2.011: sizeof 0x12c (operator new in ColorAction::create @0x3e03b0). One color channel's settings
// (from/to color, opacity, blend, HSV, copy-color index) plus its running tween state.
// 2.011 replaces the 1.93 SettingsColorObject with it and drops the 1.93 TimeStamp member.
class ColorAction : public cocos2d::CCNode {
	// these read/write m_fromColor / m_fromOpacity directly in 2.011
	friend class GJEffectManager;
	friend class LevelSettingsObject;
	friend class ColorChannelSprite;
public:
	ColorAction();
	static ColorAction* create();
	static ColorAction* create(cocos2d::ccColor3B color, bool blend, int custom);
	static ColorAction* create(cocos2d::ccColor3B fromColor, cocos2d::ccColor3B toColor, float duration, double unused, bool blend);
	static ColorAction* create(cocos2d::ccColor3B fromColor, cocos2d::ccColor3B toColor, float duration, double unused, bool blend, int custom, float fromOpacity, float toOpacity);
	// the double is never read in 2.011 (it was 1.93's timeStamp)
	bool init(cocos2d::ccColor3B fromColor, cocos2d::ccColor3B toColor, float duration, double unused, bool blend, int custom, float fromOpacity, float toOpacity);

	void step(float dt);
	void resetAction();
	void updateCustomColor(cocos2d::ccColor3B color1, cocos2d::ccColor3B color2);
	void setupFromDict(cocos2d::CCDictionary* dict);
	void setupFromString(std::string str);
	ColorAction* getCopy();
	std::string getSaveString();

protected:
	bool m_finished; // 0xe8 (TODO: name unknown, no accessor; set by step once the tween is done)

	// declaration order = vtable order (0x1b0..0x234)
	CC_SYNTHESIZE(cocos2d::ccColor3B, m_currentColor, CurrentColor); // 0xe9
	CC_SYNTHESIZE(float, m_currentOpacity, CurrentOpacity); // 0xec
	CC_SYNTHESIZE(float, m_deltaTime, DeltaTime); // 0xf0
	CC_SYNTHESIZE(cocos2d::ccColor3B, m_fromColor, FromColor); // 0xf4
	CC_SYNTHESIZE(cocos2d::ccColor3B, m_toColor, ToColor); // 0xf7
	CC_SYNTHESIZE(float, m_duration, Duration); // 0xfc
	CC_SYNTHESIZE(bool, m_blend, Blend); // 0x100
	CC_SYNTHESIZE(int, m_custom, Custom); // 0x104
	CC_SYNTHESIZE(int, m_index, Index); // 0x108
	CC_SYNTHESIZE(float, m_fromOpacity, FromOpacity); // 0x10c
	CC_SYNTHESIZE(float, m_toOpacity, ToOpacity); // 0x110
	CC_SYNTHESIZE(cocos2d::ccHSVValue, m_hsvValue, HSVValue); // 0x114
	CC_SYNTHESIZE(int, m_inheritColorIndex, InheritColorIndex); // 0x124
	CC_SYNTHESIZE(bool, m_didProcess, DidProcess); // 0x128
	CC_SYNTHESIZE(bool, m_copyOpacity, CopyOpacity); // 0x129
	CC_SYNTHESIZE(bool, m_ignore, Ignore); // 0x12a
	CC_SYNTHESIZE(bool, m_ignoreCopyColor, IgnoreCopyColor); // 0x12b
};

#endif
