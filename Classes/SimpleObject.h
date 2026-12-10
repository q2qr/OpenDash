#ifndef __GeometryDash__SimpleObject__
#define __GeometryDash__SimpleObject__

#include "cocos2d.h"

// new in 2.0; size 0x1c (operator new in SimpleObject::create @0x3dec90)
class SimpleObject : public cocos2d::CCObject {
public:
	virtual ~SimpleObject();
	static SimpleObject* create();
	bool init();

	CC_SYNTHESIZE(cocos2d::ccColor3B, m_color, Color); // 0x18 (vtable 0x28 / 0x2c)
};

#endif
