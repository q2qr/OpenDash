#include "ListButtonPage.h"
USING_NS_CC;

ListButtonPage* ListButtonPage::create(CCArray* buttons, CCPoint position, int columns, int rows,
	float spacingX, float spacingY, float buttonSize)
{
	ListButtonPage* pRet = new ListButtonPage();
	if (pRet->init(buttons, position, columns, rows, spacingX, spacingY, buttonSize))
	{
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return NULL;
}

bool ListButtonPage::init(CCArray* buttons, CCPoint position, int columns, int rows,
	float spacingX, float spacingY, float buttonSize)
{
	if (!CCLayer::init())
		return false;

	CCMenu* menu = CCMenu::create();
	addChild(menu);

	float rowStep = buttonSize + spacingY;
	float startY = 0.5f * (rows - 1) * rowStep + position.y;
	float startX = position.x - 0.5f * (float)columns * buttonSize - (columns - 1) * 0.5f * spacingX;

	// 2.011: a separate grid slot; an entry tagged -2 is not added and moves the next button to a new row
	int slot = 0;
	for (unsigned int i = 0; i < buttons->count(); i++)
	{
		int row = (int)floor((float)slot / (float)columns);
		int column = slot % columns;

		CCNode* button = (CCNode*)buttons->objectAtIndex(i);
		if (button->getTag() == -2) {
			slot += columns - column;
			continue;
		}
		slot++;
		menu->addChild(button);
		button->setPosition(menu->convertToNodeSpace(CCPoint(
			buttonSize * 0.5f + startX + column * (buttonSize + spacingX),
			startY - row * rowStep)));
	}

	return true;
}
