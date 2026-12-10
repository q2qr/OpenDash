// Decompiled by CallocGD: https://github.com/CallocGD/GD-2.205-Decompiled/blob/main/GD/code/headers/CCSpritePlus.h
#ifndef __CCSPRITEPLUS_H__
#define __CCSPRITEPLUS_H__

#include "cocos2d.h"

/* Core Component in all GameObjects */
class CCSpritePlus : public cocos2d::CCSprite {

public:
	CCSpritePlus();
	virtual ~CCSpritePlus();

	cocos2d::CCArray* m_followers; // 0x1b8
	CCSpritePlus* m_followingSprite; // 0x1bc
	bool m_hasFollower; // 0x1c0

	void addFollower(cocos2d::CCNode* sprite);

	// not static in the binary: both take a this pointer they don't use
	CCSpritePlus* createWithSpriteFrame(cocos2d::CCSpriteFrame* frame);
	CCSpritePlus* createWithSpriteFrameName(char const* frame);
	void followSprite(CCSpritePlus* sprite);

	virtual bool initWithSpriteFrameName(char const* name);
	void removeFollower(cocos2d::CCNode* sprite);

	/* -- overrides -- */

	virtual void setPosition(cocos2d::CCPoint const &pos);
	virtual void setRotation(float fRotation);
	virtual void setScale(float fScale);
	virtual void setScaleX(float fScaleX);
	virtual void setScaleY(float fScaleY);

	// new virtuals (vtable 0x260 / 0x264 in 2.011); CCSprite::setFlipX/Y are not virtual in this fork
	virtual void setFlipX(bool value);
	virtual void setFlipY(bool value);

	// new in 2.0 (vtable 0x268 / 0x26c): setScale/setScaleX/setScaleY pass the scale on to the followers when set
	CC_SYNTHESIZE(bool, m_followScale, FollowScale); // 0x1c1

	virtual bool initWithTexture(cocos2d::CCTexture2D* texture);

	void stopFollow();
};

#endif // __CCSPRITEPLUS_H__
