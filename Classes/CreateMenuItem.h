#ifndef __GeometryDash__CreateMenuItem__
#define __GeometryDash__CreateMenuItem__

#include "cocos2d.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"

// 1.3: size 0x164 (operator new in CreateMenuItem::create; ctor inlined there)
class CreateMenuItem : public CCMenuItemSpriteExtra {
public:
	CreateMenuItem() {}
	virtual ~CreateMenuItem();
	static CreateMenuItem* create(cocos2d::CCNode* normalSprite, cocos2d::CCNode* selectedSprite, cocos2d::CCObject* target, cocos2d::SEL_MenuHandler selector);
	bool init(cocos2d::CCNode* normalSprite, cocos2d::CCNode* selectedSprite, cocos2d::CCObject* target, cocos2d::SEL_MenuHandler selector);

	CC_SYNTHESIZE(std::string, m_objectFrame, ObjectFrame); // 0x160 (1.3)
};

#endif /* defined(__GeometryDash__CreateMenuItem__) */
