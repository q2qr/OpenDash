#ifndef __GeometryDash__TeleportPortalObject__
#define __GeometryDash__TeleportPortalObject__

#include "GameObject.h"

// new in 2.0; size 0x3b8 (operator new in TeleportPortalObject::create @0x32d3b0)
class TeleportPortalObject : public GameObject {
public:
	TeleportPortalObject();
	virtual ~TeleportPortalObject();
	static TeleportPortalObject* create(char const* frame);
	bool init(char const* frame);

	virtual void setPosition(cocos2d::CCPoint const& position);
	virtual void setRotation(float rotation);
	virtual void setStartPos(cocos2d::CCPoint position);
	virtual void customObjectSetup(std::map<std::string, std::string>* dict);
	virtual std::string getSaveString();
	virtual void addToGroup(int group);
	virtual void removeFromGroup(int group);

	// vtable 0x54c-0x554
	virtual void setRotation2(float rotation);
	virtual void addToGroup2(int group);
	virtual void removeFromGroup2(int group);

	void setPositionOverride(cocos2d::CCPoint position);
	void setStartPosOverride(cocos2d::CCPoint position);
	float getTeleportXOff(cocos2d::CCNode* node);

	int unk_0x3a4; // 0x3a4 TODO: not touched by any TeleportPortalObject function (create does not zero it)
	// vtable 0x558-0x574
	CC_SYNTHESIZE(TeleportPortalObject*, m_targetPortal, TargetPortal); // 0x3a8 (the linked exit portal)
	CC_SYNTHESIZE(bool, m_lockX, LockX); // 0x3ac
	CC_SYNTHESIZE(float, m_portalTargetY, PortalTargetY); // 0x3b0
	CC_SYNTHESIZE(bool, m_smoothEase, SmoothEase); // 0x3b4
};

#endif
