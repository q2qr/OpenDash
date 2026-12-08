#ifndef _CHECKPOINT_OBJECT_H_
#define _CHECKPOINT_OBJECT_H_
#include "cocos2d.h"
#include "GameObject.h"
#include "ColorAction.h"
#include "PlayerCheckpoint.h"

// defined in PlayLayer.h
enum class EnterEffect;

// sizeof == 0x134 (operator new in CheckpointObject::create @0x1e0fb0)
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
	CC_SYNTHESIZE_RETAIN(ColorAction*, m_dLineColorAction, DLineColorAction); // 0x110 (1.93; replaces the tint-object colour)
	CC_SYNTHESIZE_RETAIN(ColorAction*, m_customColor01Action, CustomColor01Action); // 0x114
	CC_SYNTHESIZE_RETAIN(ColorAction*, m_customColor02Action, CustomColor02Action); // 0x118
	CC_SYNTHESIZE_RETAIN(ColorAction*, m_customColor03Action, CustomColor03Action); // 0x11c
	CC_SYNTHESIZE_RETAIN(ColorAction*, m_customColor04Action, CustomColor04Action); // 0x120
	CC_SYNTHESIZE(EnterEffect, m_activeEnterEffect, ActiveEnterEffect); // 0x124
	CC_SYNTHESIZE(GameObject*, m_portalObject, PortalObject); // 0x128
	CC_SYNTHESIZE(double, m_timeStamp, TimeStamp); // 0x12c
};

#endif // _CHECKPOINT_OBJECT_H_
