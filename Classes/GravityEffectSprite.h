#ifndef __GeometryDash__GravityEffectSprite__
#define __GeometryDash__GravityEffectSprite__

#include "cocos2d.h"

// sizeof == 0x1b8 (operator new in GravityEffectSprite::create @0x1da560): no members of its own
class GravityEffectSprite : public cocos2d::CCSprite {
public:
	virtual ~GravityEffectSprite();
	static GravityEffectSprite* create();
	virtual bool init();
	virtual void draw();
	void updateSpritesColor(cocos2d::ccColor3B color);
};

#endif /* defined(__GeometryDash__GravityEffectSprite__) */
