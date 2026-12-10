#ifndef __GeometryDash__ColorActionSprite__
#define __GeometryDash__ColorActionSprite__

#include "cocos2d.h"

// 2.011: sizeof 0x1c0 (ColorActionSprite::create @0x3ded30); the per-color-channel sprite
// GJEffectManager keeps (its color/opacity are the channel's current values)
class ColorActionSprite : public cocos2d::CCSprite {
protected:
	cocos2d::ccColor3B m_activeColor; // 0x1b8 (the constructor leaves both colors uninitialised)
public:
	static ColorActionSprite* create();
	virtual bool init();

	// vtable 0x260..0x26c; getActiveColor is non-const and returns a reference in 2.011
	virtual cocos2d::ccColor3B& getActiveColor() { return m_activeColor; }
	virtual void setActiveColor(const cocos2d::ccColor3B& color) { m_activeColor = color; }
	CC_SYNTHESIZE(cocos2d::ccColor3B, m_queuedColorChange, QueuedColorChange); // 0x1bb
};

#endif
