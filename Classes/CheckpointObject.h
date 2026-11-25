#ifndef _CHECKPOINT_OBJECT_H_
#define _CHECKPOINT_OBJECT_H_
#include "cocos2d.h"
#include "GameObject.h"

// defined in PlayLayer.h
enum class EnterEffect;

// 1.3: sizeof == 0x18c (operator new in CheckpointObject::create @0x138f78, which memsets the object to 0 and inlines
// the constructor, so there is no user-provided constructor here: `new CheckpointObject()` value-initializes).
// Offsets below are the 1.3 ARM offsets (cocos2d-x 2.0.1 base classes, CCPoint is a 0x20-byte CCObject there).
class CheckpointObject : public cocos2d::CCNode {
public:
	virtual ~CheckpointObject();
	static CheckpointObject* create();
	bool init();

	GameObject* getObject();
	void setObject(GameObject* obj);

	GameObject* m_object; // 0x128
	CC_SYNTHESIZE(cocos2d::CCPoint, m_playerPos, PlayerPos); // 0x12c
	CC_SYNTHESIZE(float, m_playerYVel, PlayerYVel); // 0x14c
	CC_SYNTHESIZE(bool, m_flipGravity, FlipGravity); // 0x150
	CC_SYNTHESIZE(bool, m_flyMode, FlyMode); // 0x151
	CC_SYNTHESIZE(bool, m_rollMode, RollMode); // 0x152
	CC_SYNTHESIZE(bool, m_canJump, CanJump); // 0x153
	CC_SYNTHESIZE(int, m_ghostType, GhostType); // 0x154
	CC_SYNTHESIZE(bool, m_isFlipped, IsFlipped); // 0x158
	CC_SYNTHESIZE(cocos2d::CCPoint, m_cameraPos, CameraPos); // 0x15c
	CC_SYNTHESIZE(cocos2d::ccColor3B, m_bgColor, BGColor); // 0x17c
	CC_SYNTHESIZE(cocos2d::ccColor3B, m_groundColor, GroundColor); // 0x17f
	CC_SYNTHESIZE(EnterEffect, m_activeEnterEffect, ActiveEnterEffect); // 0x184
	CC_SYNTHESIZE(GameObject*, m_portalObject, PortalObject); // 0x188
};

#endif // _CHECKPOINT_OBJECT_H_
