#ifndef __CCSPRITEPART_H__
#define __CCSPRITEPART_H__

#include "cocos2d.h"
#include "RT_COCOS/CCSpritePlus.h"

// size 0x1c8 (2.0: derives from CCSpritePlus; 1.93's dark/light color-mode sprites are gone)
class CCSpritePart : public CCSpritePlus {
public:
	CCSpritePart();
	virtual ~CCSpritePart();

	static CCSpritePart* create(cocos2d::CCTexture2D* texture);
	static CCSpritePart* createWithSpriteFrameName(char const* frame);

	void hideInactive();
	bool getBeingUsed();
	void setBeingUsed(bool used);
	void resetTextureRect();
	void updateDisplayFrame(char const* frame);

	bool m_beingUsed; // 0x1c2
	CC_SYNTHESIZE(std::string, m_activeFrame, ActiveFrame); // 0x1c4 (vtable 0x270 / 0x274)
};

#endif // __CCSPRITEPART_H__
