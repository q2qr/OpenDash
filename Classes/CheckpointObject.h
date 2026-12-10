#ifndef _CHECKPOINT_OBJECT_H_
#define _CHECKPOINT_OBJECT_H_
#include "cocos2d.h"
#include "GameObject.h"
#include "ColorAction.h"
#include "PlayerCheckpoint.h"

// defined in PlayLayer.h
enum class EnterEffect;

// sizeof == 0x114 (operator new in CheckpointObject::create @0x226830, 2.011)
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
	CC_SYNTHESIZE(EnterEffect, m_activeEnterEffect, ActiveEnterEffect); // 0x100
	CC_SYNTHESIZE(GameObject*, m_portalObject, PortalObject); // 0x104
	CC_SYNTHESIZE(double, m_timeStamp, TimeStamp); // 0x108
	CC_SYNTHESIZE(std::string, m_colorManagerState, ColorManagerState); // 0x110 (new in 2.0; GJEffectManager::getCurrentStateString)
};

#endif // _CHECKPOINT_OBJECT_H_
