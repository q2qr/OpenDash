#ifndef _CHECKPOINT_OBJECT_H_
#define _CHECKPOINT_OBJECT_H_
#include "cocos2d.h"
#include "GameObject.h"
#include "ColorAction.h"
#include "PlayerCheckpoint.h"

// defined in PlayLayer.h
enum class EnterEffect;

// sizeof == 0x128 (operator new in CheckpointObject::create @0x1d6ac0)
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
	CC_SYNTHESIZE_RETAIN(PlayerCheckpoint*, m_playerCheck01, PlayerCheck01); // 0xec
	CC_SYNTHESIZE_RETAIN(PlayerCheckpoint*, m_playerCheck02, PlayerCheck02); // 0xf0
	CC_SYNTHESIZE(bool, m_dualMode, DualMode); // 0xf4
	CC_SYNTHESIZE(bool, m_isFlipped, IsFlipped); // 0xf5
	CC_SYNTHESIZE(cocos2d::CCPoint, m_cameraPos, CameraPos); // 0xf8
	CC_SYNTHESIZE_RETAIN(ColorAction*, m_bgColorAction, BgColorAction); // 0x100
	CC_SYNTHESIZE_RETAIN(ColorAction*, m_lineColorAction, LineColorAction); // 0x104
	CC_SYNTHESIZE_RETAIN(ColorAction*, m_objColorAction, ObjColorAction); // 0x108
	CC_SYNTHESIZE_RETAIN(ColorAction*, m_gColorAction, GColorAction); // 0x10c
	CC_SYNTHESIZE_RETAIN(ColorAction*, m_tintObjColorAction, TintObjColorAction); // 0x110
	CC_SYNTHESIZE(EnterEffect, m_activeEnterEffect, ActiveEnterEffect); // 0x114
	CC_SYNTHESIZE(GameObject*, m_portalObject, PortalObject); // 0x118
	CC_SYNTHESIZE(double, m_timeStamp, TimeStamp); // 0x11c
	CC_SYNTHESIZE(bool, m_tintObjectsUseBlend, TintObjectsUseBlend); // 0x124
};

#endif // _CHECKPOINT_OBJECT_H_
