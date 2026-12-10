#ifndef __GeometryDash__EndPortalObject__
#define __GeometryDash__EndPortalObject__

#include "cocos2d.h"
#include "GameObject.h"

// sizeof 0x2c0 (EndPortalObject::create @0x217220)
class EndPortalObject : public GameObject {
public:
	// inlined into create @0x217220: only 0x2bc is set beyond GameObject's ctor
	EndPortalObject() : m_gradientBar(nullptr) {}
	CREATE_FUNC(EndPortalObject);
	virtual bool init();

	virtual void setPosition(cocos2d::CCPoint const& position);
	virtual void setVisible(bool visible);
	virtual void triggerObject();
	virtual void calculateSpawnXPos();

	void updateColors(cocos2d::ccColor3B color);

	cocos2d::CCSprite* m_gradientBar; // 0x3a4
};

#endif /* defined(__GeometryDash__EndPortalObject__) */
