#include "CreateMenuItem.h"
USING_NS_CC;

// 0x23a6f0
CreateMenuItem::~CreateMenuItem()
{
}

// 0x242040
CreateMenuItem* CreateMenuItem::create(CCNode* normalSprite, CCNode* selectedSprite, CCObject* target, SEL_MenuHandler selector)
{
	CreateMenuItem* ret = new CreateMenuItem();
	if (ret->init(normalSprite, selectedSprite, target, selector)) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return NULL;
}

// 0x241ff0
bool CreateMenuItem::init(CCNode* normalSprite, CCNode* selectedSprite, CCObject* target, SEL_MenuHandler selector)
{
	return CCMenuItemSpriteExtra::init(normalSprite, selectedSprite, target, selector);
}
