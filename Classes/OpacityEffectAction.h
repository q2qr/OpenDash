#ifndef __GeometryDash__OpacityEffectAction__
#define __GeometryDash__OpacityEffectAction__

#include "cocos2d.h"

class GJEffectManager;

// 2.011: sizeof 0x104 (OpacityEffectAction::create @0x3dee80); one running alpha trigger on a group
class OpacityEffectAction : public cocos2d::CCNode {
	friend class GJEffectManager; // updateOpacityEffects reads m_finished directly
public:
	OpacityEffectAction();
	static OpacityEffectAction* create(float duration, float fromOpacity, float toOpacity, int targetID);
	bool init(float duration, float fromOpacity, float toOpacity, int targetID);
	static OpacityEffectAction* createFromString(std::string str);

	void step(float dt);
	std::string getSaveString();

protected:
	float m_duration; // 0xe8
	float m_fromOpacity; // 0xec
	float m_toOpacity; // 0xf0
	bool m_finished; // 0xf4

	// declaration order = vtable order (0x1b0..0x1c0)
	CC_SYNTHESIZE(float, m_deltaTime, DeltaTime); // 0xf8
	CC_SYNTHESIZE(int, m_targetID, TargetID); // 0xfc
	CC_SYNTHESIZE_READONLY(float, m_opacity, Opacity); // 0x100
};

#endif
