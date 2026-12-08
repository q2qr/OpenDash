#ifndef __GeometryDash__CreateMenuItem__
#define __GeometryDash__CreateMenuItem__

#include "cocos2d.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"

// 1.93: size 0x138 (operator new in CreateMenuItem::create @0x242040; ctor inlined there, 0x12c is not initialized)
class CreateMenuItem : public CCMenuItemSpriteExtra {
public:
	CreateMenuItem() : m_page(0), m_tab(0) {}
	virtual ~CreateMenuItem();
	static CreateMenuItem* create(cocos2d::CCNode* normalSprite, cocos2d::CCNode* selectedSprite, cocos2d::CCObject* target, cocos2d::SEL_MenuHandler selector);
	bool init(cocos2d::CCNode* normalSprite, cocos2d::CCNode* selectedSprite, cocos2d::CCObject* target, cocos2d::SEL_MenuHandler selector);

	CC_SYNTHESIZE(std::string, m_objectFrame, ObjectFrame); // 0x128
	CC_SYNTHESIZE(int, m_objectKey, ObjectKey); // 0x12c (1.93)
	CC_SYNTHESIZE(int, m_page, Page); // 0x130
	CC_SYNTHESIZE(int, m_tab, Tab); // 0x134
};

#endif /* defined(__GeometryDash__CreateMenuItem__) */
