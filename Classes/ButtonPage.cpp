#include "ButtonPage.h"
USING_NS_CC;

// 0x2127b0
ButtonPage::~ButtonPage()
{
}

// 0x212c40
ButtonPage* ButtonPage::create(CCArray* buttons, CCPoint pos)
{
	ButtonPage* ret = new ButtonPage();
	if (ret->init(buttons, pos)) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return NULL;
}

// 0x212aa0
bool ButtonPage::init(CCArray* buttons, CCPoint pos)
{
	if (!CCLayer::init())
		return false;

	CCMenu* menu = CCMenu::create();
	this->addChild(menu);

	float startY = pos.y - 18.0f;
	float startX = pos.x - 108.0f - 10.0f;

	for (int i = 0; i < buttons->count(); i++) {
		int row = floor(i / 6.0f);
		CCNode* btn = (CCNode*)buttons->objectAtIndex(i);
		menu->addChild(btn);
		btn->setPosition(menu->convertToNodeSpace(ccp(startX + 18.0f + (i % 6) * 40, startY - row * 40)));
	}

	return true;
}
