#ifndef __GeometryDash__RingObject__
#define __GeometryDash__RingObject__

#include "cocos2d.h"
#include "GameObject.h"

// 1.3: size 0x32c (same as GameObject: no members of its own). The jump orbs, keys 36 and 84.
class RingObject : public GameObject {
public:
	virtual ~RingObject() {}
	static RingObject* create(const char* frame);
	bool init(const char* frame);

	virtual void setScale(float scale);
	virtual void setPosition(cocos2d::CCPoint const &position);
	virtual void setVisible(bool visible);
	virtual void resetObject();
	virtual void triggerActivated();
	virtual void powerOnObject();
	virtual void powerOffObject();

	void spawnCircle();
	void updateColors(cocos2d::ccColor3B color);
};

#endif
