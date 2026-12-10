#ifndef __GeometryDash__PulseEffectAction__
#define __GeometryDash__PulseEffectAction__

#include "cocos2d.h"

// TODO: enumerator names unknown. GJEffectManager::colorForPulseEffect: 1 pulses towards the
// (copied) color transformed by the HSV value, 2 pulses towards the target color, others keep the color.
enum PulseEffectType {
	kPulseEffectTypeHSV = 1,
	kPulseEffectTypeColor = 2
};

// 2.011: sizeof 0x120 (PulseEffectAction::create @0x3df410); one running pulse trigger
class PulseEffectAction : public cocos2d::CCNode {
public:
	PulseEffectAction();
	static PulseEffectAction* create(float fadeIn, float hold, float fadeOut, PulseEffectType type, int targetID, cocos2d::ccColor3B color, cocos2d::ccHSVValue hsv, int copyColorIdx, bool mainOnly, bool secondaryOnly);
	bool init(float fadeIn, float hold, float fadeOut, PulseEffectType type, int targetID, cocos2d::ccColor3B color, cocos2d::ccHSVValue hsv, int copyColorIdx, bool mainOnly, bool secondaryOnly);
	static PulseEffectAction* createFromString(std::string str);

	bool isFinished();
	static float valueForDelta(float delta, float fadeIn, float hold, float fadeOut);
	void step(float dt);
	std::string getSaveString();

protected:
	float m_fadeIn; // 0xe8
	float m_hold; // 0xec
	float m_fadeOut; // 0xf0

	// declaration order = vtable order (0x1b0..0x1d4)
	CC_SYNTHESIZE(float, m_deltaTime, DeltaTime); // 0xf4
	CC_SYNTHESIZE_READONLY(int, m_targetID, TargetID); // 0xf8
	CC_SYNTHESIZE_READONLY(float, m_value, Value); // 0xfc
	CC_SYNTHESIZE_READONLY(cocos2d::ccColor3B, m_targetColor, TargetColor); // 0x100
	CC_SYNTHESIZE_READONLY(PulseEffectType, m_type, Type); // 0x104
	CC_SYNTHESIZE_READONLY(cocos2d::ccHSVValue, m_hsvValue, HSVValue); // 0x108
	CC_SYNTHESIZE_READONLY(int, m_copyColorIdx, CopyColorIdx); // 0x118
	CC_SYNTHESIZE_READONLY(bool, m_groupMainOnly, GroupMainOnly); // 0x11c
	CC_SYNTHESIZE_READONLY(bool, m_groupSecondaryOnly, GroupSecondaryOnly); // 0x11d
};

#endif
