#ifndef __GeometryDash__GroupCommandObject__
#define __GeometryDash__GroupCommandObject__

#include "cocos2d.h"

// 2.011: sizeof 0x124 (GroupCommandObject::create @0x3ddcf0); one running move trigger. It tweens
// its own Value with CCActionTween ("1" = x, "2" = y) and collects the per-frame change in DeltaValue.
class GroupCommandObject : public cocos2d::CCNode {
public:
	GroupCommandObject();
	virtual ~GroupCommandObject();
	CREATE_FUNC(GroupCommandObject);
	virtual bool init();
	static GroupCommandObject* createFromString(std::string str);
	static const char* easeToText(int easing);

	virtual void updateTweenAction(float value, const char* key); // vtable 0x1ac

	void step(float dt);
	cocos2d::CCActionInterval* getEasedAction(cocos2d::CCActionInterval* action, int easing);
	void runMoveCommand(cocos2d::CCPoint offset, float duration, int easing, bool lockX, bool lockY);
	void resetDelta();
	std::string getSaveString();

	// declaration order = vtable order (0x1b0..0x20c)
	CC_SYNTHESIZE(cocos2d::CCPoint, m_target, Target); // 0xe8
	CC_SYNTHESIZE(int, m_easing, Easing); // 0xf0
	CC_SYNTHESIZE(float, m_duration, Duration); // 0xf4
	CC_SYNTHESIZE(float, m_deltaTime, DeltaTime); // 0xf8
	CC_SYNTHESIZE(int, m_targetGroupID, TargetGroupID); // 0xfc
	CC_SYNTHESIZE(cocos2d::CCPoint, m_value, Value); // 0x100
	CC_SYNTHESIZE(cocos2d::CCPoint, m_deltaValue, DeltaValue); // 0x108
	CC_SYNTHESIZE(cocos2d::CCPoint, m_totalValue, TotalValue); // 0x110
	CC_SYNTHESIZE(bool, m_isFinished, IsFinished); // 0x118
	CC_SYNTHESIZE(bool, m_lastRound, LastRound); // 0x119
	CC_SYNTHESIZE(bool, m_lockX, LockX); // 0x11a
	CC_SYNTHESIZE(bool, m_lockY, LockY); // 0x11b

protected:
	cocos2d::CCActionInterval* m_actionX; // 0x11c (retained; the y tween when there is no x tween)
	cocos2d::CCActionInterval* m_actionY; // 0x120 (retained)
};

#endif
