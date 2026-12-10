#include "ButtonPage.h"
USING_NS_CC;

// 0x2127b0
ButtonPage::~ButtonPage()
{
}

ButtonPage* ButtonPage::create(CCArray* buttons, CCPoint pos, int perRow, float buttonSize)
{
	ButtonPage* ret = new ButtonPage();
	if (ret->init(buttons, pos, perRow, buttonSize)) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return NULL;
}

bool ButtonPage::init(CCArray* buttons, CCPoint pos, int perRow, float buttonSize)
{
	if (!CCLayer::init())
		return false;

	CCMenu* menu = CCMenu::create();
	this->addChild(menu);

	float halfSize = buttonSize * 0.5f;
	float startY = pos.y - halfSize;
	float startX = pos.x - perRow * 0.5f * buttonSize - (perRow - 1) * 0.5f * 4.0f;

	for (unsigned int i = 0; i < buttons->count(); i++) {
		int row = floor(i / (float)perRow);
		int col = (int)i % perRow;
		CCNode* btn = (CCNode*)buttons->objectAtIndex(i);
		menu->addChild(btn);
		float step = buttonSize + 4.0f;
		btn->setPosition(menu->convertToNodeSpace(ccp(halfSize + startX + col * step, startY - row * step)));
	}


	return true;
}
