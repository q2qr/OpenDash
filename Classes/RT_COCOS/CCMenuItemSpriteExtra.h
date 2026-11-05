#ifndef __CCMENUITEMSPRITEEXTRA_H__
#define __CCMENUITEMSPRITEEXTRA_H__

#include "cocos2d.h"

class CCMenuItemSpriteExtra : public cocos2d::CCMenuItemSprite
{
public:
	CCMenuItemSpriteExtra();
	virtual ~CCMenuItemSpriteExtra();

	static CCMenuItemSpriteExtra* create(cocos2d::CCNode* normalSprite, cocos2d::CCNode* selectedSprite, cocos2d::CCObject* target, cocos2d::SEL_MenuHandler selector);
	virtual bool init(cocos2d::CCNode* normalSprite, cocos2d::CCNode* selectedSprite, cocos2d::CCObject* target, cocos2d::SEL_MenuHandler selector);

	virtual void activate();
	virtual void selected();
	virtual void unselected();

	void setSizeMult(float size);

	CC_SYNTHESIZE(float, m_scaleVar, ScaleVar); // 0x114
	CC_SYNTHESIZE(float, m_originalScale, OriginalScale); // 0x118
	CC_SYNTHESIZE(bool, m_shouldAnimate, ShouldAnimate); // 0x11c
	CC_SYNTHESIZE(bool, m_darkenClick, DarkenClick); // 0x11d
	CC_SYNTHESIZE(float, m_volume, Volume); // 0x120
	CC_SYNTHESIZE(std::string, m_clickSound, ClickSound); // 0x124
};

#endif // __CCMENUITEMSPRITEEXTRA_H__
