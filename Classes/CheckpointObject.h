#ifndef _CHECKPOINT_OBJECT_H_
#define _CHECKPOINT_OBJECT_H_
#include "cocos2d.h"
#include "GameObject.h"
#include "ColorAction.h"

// defined in PlayLayer.h
enum class EnterEffect;

// sizeof == 0x13c (operator new in CheckpointObject::create @0x1a4760)
class CheckpointObject : public cocos2d::CCNode {
public:
	CheckpointObject();
	virtual ~CheckpointObject();
	static CheckpointObject* create();
	bool init();

	ColorAction* getColorAction(ColorAction* action, cocos2d::ccColor3B color);

	GameObject* getObject();
	void setObject(GameObject* obj);

	GameObject* m_object; // 0xe8
	CC_SYNTHESIZE(cocos2d::CCPoint, m_playerPos, PlayerPos); // 0xec
	CC_SYNTHESIZE(float, m_playerYVel, PlayerYVel); // 0xf4
	CC_SYNTHESIZE(bool, m_flipGravity, FlipGravity); // 0xf8
	CC_SYNTHESIZE(bool, m_flyMode, FlyMode); // 0xf9
	CC_SYNTHESIZE(bool, m_rollMode, RollMode); // 0xfa
	CC_SYNTHESIZE(bool, m_birdMode, BirdMode); // 0xfb
	CC_SYNTHESIZE(bool, m_canJump, CanJump); // 0xfc
	CC_SYNTHESIZE(int, m_ghostType, GhostType); // 0x100
	CC_SYNTHESIZE(bool, m_isFlipped, IsFlipped); // 0x104
	CC_SYNTHESIZE(bool, m_isScaled, IsScaled); // 0x105
	CC_SYNTHESIZE(float, m_timeMod, TimeMod); // 0x108
	CC_SYNTHESIZE(cocos2d::CCPoint, m_cameraPos, CameraPos); // 0x10c
	CC_SYNTHESIZE_RETAIN(ColorAction*, m_bgColorAction, BgColorAction); // 0x114
	CC_SYNTHESIZE_RETAIN(ColorAction*, m_lineColorAction, LineColorAction); // 0x118
	CC_SYNTHESIZE_RETAIN(ColorAction*, m_objColorAction, ObjColorAction); // 0x11c
	CC_SYNTHESIZE_RETAIN(ColorAction*, m_gColorAction, GColorAction); // 0x120
	CC_SYNTHESIZE_RETAIN(ColorAction*, m_tintObjColorAction, TintObjColorAction); // 0x124
	CC_SYNTHESIZE(EnterEffect, m_activeEnterEffect, ActiveEnterEffect); // 0x128
	CC_SYNTHESIZE(GameObject*, m_portalObject, PortalObject); // 0x12c
	CC_SYNTHESIZE(double, m_timeStamp, TimeStamp); // 0x130
	CC_SYNTHESIZE(bool, m_tintObjectsUseBlend, TintObjectsUseBlend); // 0x138
};

#endif // _CHECKPOINT_OBJECT_H_
