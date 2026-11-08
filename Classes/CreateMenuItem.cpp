#include "CreateMenuItem.h"
USING_NS_CC;

// 0x1d9be0
CreateMenuItem::~CreateMenuItem()
{
}

// 0x1dedb0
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

// 0x1ded60
bool CreateMenuItem::init(CCNode* normalSprite, CCNode* selectedSprite, CCObject* target, SEL_MenuHandler selector)
{
	return CCMenuItemSpriteExtra::init(normalSprite, selectedSprite, target, selector);
}
