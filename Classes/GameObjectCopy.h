#ifndef __GeometryDash__GameObjectCopy__
#define __GeometryDash__GameObjectCopy__

#include "cocos2d.h"

class GameObject;

// size 0x30 (operator new in GameObjectCopy::create); stores an object's transform so it can be restored
class GameObjectCopy : public cocos2d::CCObject {
public:
	virtual ~GameObjectCopy();
	static GameObjectCopy* create(GameObject* obj);
	bool init(GameObject* obj);
	void resetObject();

	CC_SYNTHESIZE_READONLY(GameObject*, m_object, Object); // 0x18 (retained)
	cocos2d::CCPoint m_position; // 0x1c
	float m_rotation; // 0x24
	bool m_flipX; // 0x28
	bool m_flipY; // 0x29
	float m_customScale; // 0x2c
};

#endif /* defined(__GeometryDash__GameObjectCopy__) */
