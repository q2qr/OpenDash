#ifndef __CCSPRITEPART_H__
#define __CCSPRITEPART_H__

#include "cocos2d.h"

// size 0x1c4
class CCSpritePart : public cocos2d::CCSprite {
public:
	CCSpritePart();
	virtual ~CCSpritePart();

	static CCSpritePart* create(cocos2d::CCTexture2D* texture);
	static CCSpritePart* createWithSpriteFrameName(char const* frame);

	void hideInactive();
	bool getBeingUsed();
	void setBeingUsed(float used);
	void resetTextureRect();
	void updateColorFrames(char const* frame);
	void useColorModeWithFrame(char const* frame);
	void updateDisplayFrame(char const* frame);
	void updateAllColors(cocos2d::ccColor3B color, cocos2d::ccColor3B darkColor, cocos2d::ccColor3B lightColor);

	bool m_beingUsed; // 0x1b7
	cocos2d::CCSprite* m_darkSprite; // 0x1b8
	cocos2d::CCSprite* m_lightSprite; // 0x1bc
	CC_SYNTHESIZE(bool, m_useColorMode, UseColorMode); // 0x1c0
};

#endif // __CCSPRITEPART_H__
