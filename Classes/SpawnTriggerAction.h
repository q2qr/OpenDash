#ifndef __GeometryDash__SpawnTriggerAction__
#define __GeometryDash__SpawnTriggerAction__

#include "cocos2d.h"

// 2.011: sizeof 0xf8 (SpawnTriggerAction::create @0x3e0000); a pending spawn trigger (spawns its
// target group once the delay has run out, see GJEffectManager::updateSpawnTriggers)
class SpawnTriggerAction : public cocos2d::CCNode {
public:
	SpawnTriggerAction();
	static SpawnTriggerAction* create(float delay, int targetID);
	bool init(float delay, int targetID);
	static SpawnTriggerAction* createFromString(std::string str);

	void step(float dt);
	bool isFinished();
	std::string getSaveString();

protected:
	bool m_finished; // 0xe8

	// declaration order = vtable order (0x1b0..0x1c0)
	CC_SYNTHESIZE(float, m_delayTime, DelayTime); // 0xec
	CC_SYNTHESIZE(float, m_deltaTime, DeltaTime); // 0xf0
	CC_SYNTHESIZE_READONLY(int, m_targetID, TargetID); // 0xf4
};

#endif
