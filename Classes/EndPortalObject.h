#ifndef __GeometryDash__EndPortalObject__
#define __GeometryDash__EndPortalObject__

#include "cocos2d.h"
#include "GameObject.h"

// 1.3: sizeof 0x330 (EndPortalObject::create @0x16fd50, which memsets the object to 0 and inlines the constructor,
// so there is no user-provided constructor here: `new EndPortalObject()` value-initializes)
class EndPortalObject : public GameObject {
public:
	CREATE_FUNC(EndPortalObject);
	virtual bool init();

	virtual void setPosition(cocos2d::CCPoint const& position);
	virtual void setVisible(bool visible);
	virtual void triggerObject();
	virtual void calculateSpawnXPos();

	void updateColors(cocos2d::ccColor3B color);

	cocos2d::CCSprite* m_gradientBar; // 0x32c
};

#endif /* defined(__GeometryDash__EndPortalObject__) */
