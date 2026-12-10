#ifndef _PLAYER_CHECKPOINT_H_
#define _PLAYER_CHECKPOINT_H_
#include "cocos2d.h"

// sizeof == 0x108 (operator new in PlayerCheckpoint::create @0x226730, 2.011)
class PlayerCheckpoint : public cocos2d::CCNode {
public:
	PlayerCheckpoint();
	virtual ~PlayerCheckpoint();
	static PlayerCheckpoint* create();
	bool init();

	CC_SYNTHESIZE(cocos2d::CCPoint, m_playerPos, PlayerPos); // 0xe8
	CC_SYNTHESIZE(float, m_playerYVel, PlayerYVel); // 0xf0
	CC_SYNTHESIZE(bool, m_flipGravity, FlipGravity); // 0xf4
	CC_SYNTHESIZE(bool, m_flyMode, FlyMode); // 0xf5
	CC_SYNTHESIZE(bool, m_rollMode, RollMode); // 0xf6
	CC_SYNTHESIZE(bool, m_birdMode, BirdMode); // 0xf7
	CC_SYNTHESIZE(bool, m_dartMode, DartMode); // 0xf8 (new in 1.93)
	CC_SYNTHESIZE(bool, m_robotMode, RobotMode); // 0xf9 (new in 2.0)
	CC_SYNTHESIZE(bool, m_canJump, CanJump); // 0xfa
	CC_SYNTHESIZE(int, m_ghostType, GhostType); // 0xfc
	CC_SYNTHESIZE(bool, m_isScaled, IsScaled); // 0x100
	CC_SYNTHESIZE(float, m_timeMod, TimeMod); // 0x104
};

#endif // _PLAYER_CHECKPOINT_H_
