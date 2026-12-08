#ifndef __GeometryDash__RingObject__
#define __GeometryDash__RingObject__

#include "cocos2d.h"
#include "GameObject.h"

// size 0x2bc (same as GameObject: no members of its own). The jump orbs, keys 36, 84 and 141.
class RingObject : public GameObject {
public:
	virtual ~RingObject() {}
	static RingObject* create(const char* frame);
	bool init(const char* frame);

	virtual void setScale(float scale);
	virtual void setRScale(float scale); // 1.93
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
