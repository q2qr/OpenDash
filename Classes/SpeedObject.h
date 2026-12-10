#ifndef __GeometryDash__SpeedObject__
#define __GeometryDash__SpeedObject__

#include "cocos2d.h"

class GameObject;

// size 0xf4. No user constructor: create() value-initialises (zeroes) the object before CCNode::CCNode().
class SpeedObject : public cocos2d::CCNode {
public:
	static SpeedObject* create(int speedMod, float xPos);
	bool init(int speedMod, float xPos);

	CC_SYNTHESIZE_READONLY(int, m_speedMod, SpeedMod); // 0xe8
	CC_SYNTHESIZE_READONLY(float, m_xPos, XPos); // 0xec

	virtual ~SpeedObject();
	void setSource(GameObject* source);
	GameObject* m_source; // 0xf0 (retained)
};

#endif
