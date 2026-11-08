#ifndef __GeometryDash__CreateMenuItem__
#define __GeometryDash__CreateMenuItem__

#include "cocos2d.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"

// size 0x134 (operator new in CreateMenuItem::create @0x1dedb0; ctor inlined there)
class CreateMenuItem : public CCMenuItemSpriteExtra {
public:
	CreateMenuItem() : m_page(0), m_tab(0) {}
	virtual ~CreateMenuItem();
	static CreateMenuItem* create(cocos2d::CCNode* normalSprite, cocos2d::CCNode* selectedSprite, cocos2d::CCObject* target, cocos2d::SEL_MenuHandler selector);
	bool init(cocos2d::CCNode* normalSprite, cocos2d::CCNode* selectedSprite, cocos2d::CCObject* target, cocos2d::SEL_MenuHandler selector);

	CC_SYNTHESIZE(std::string, m_objectFrame, ObjectFrame); // 0x128
	CC_SYNTHESIZE(int, m_page, Page); // 0x12c
	CC_SYNTHESIZE(int, m_tab, Tab); // 0x130
};

#endif /* defined(__GeometryDash__CreateMenuItem__) */
