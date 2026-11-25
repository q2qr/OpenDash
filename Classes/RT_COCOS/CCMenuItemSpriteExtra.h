#ifndef __CCMENUITEMSPRITEEXTRA_H__
#define __CCMENUITEMSPRITEEXTRA_H__

#include "cocos2d.h"

// Win32 port: some 1.3 menu handlers take a CCNode* / SliderThumb* rather than CCObject*. GCC (Android) accepts
// menu_selector on them; MSVC refuses to change both the class and the parameter type of a member-function pointer
// in one cast, so this changes the parameter within the class first, then converts to the CCObject base. Same call
// on both sides: one pointer argument.
#define menu_selector_t(_CLASS, _FUNC) static_cast<cocos2d::SEL_MenuHandler>(reinterpret_cast<void (_CLASS::*)(cocos2d::CCObject*)>(&_CLASS::_FUNC))

class CCMenuItemSpriteExtra : public cocos2d::CCMenuItemSprite
{
public:
	CCMenuItemSpriteExtra();
	virtual ~CCMenuItemSpriteExtra();

	static CCMenuItemSpriteExtra* create(cocos2d::CCNode* normalSprite, cocos2d::CCNode* selectedSprite, cocos2d::CCObject* target, cocos2d::SEL_MenuHandler selector);
	bool init(cocos2d::CCNode* normalSprite, cocos2d::CCNode* selectedSprite, cocos2d::CCObject* target, cocos2d::SEL_MenuHandler selector);

	virtual void activate();
	virtual void selected();
	virtual void unselected();

	void setSizeMult(float size);

	CC_SYNTHESIZE(float, m_scaleVar, ScaleVar); // 0x114
	CC_SYNTHESIZE(float, m_originalScale, OriginalScale); // 0x118
	CC_SYNTHESIZE(bool, m_shouldAnimate, ShouldAnimate); // 0x11c
	CC_SYNTHESIZE(bool, m_darkenClick, DarkenClick); // 0x11d
	CC_SYNTHESIZE(float, m_volume, Volume); // 0x120
	CC_SYNTHESIZE(const char*, m_clickSound, ClickSound); // 0x124 (1.3: setClickSound(char const*), pointer stored as is)
};

#endif // __CCMENUITEMSPRITEEXTRA_H__
