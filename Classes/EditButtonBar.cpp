#include "EditButtonBar.h"
#include "ButtonPage.h"
#include "CreateMenuItem.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;

// 0x212810
EditButtonBar::~EditButtonBar()
{
	CC_SAFE_RELEASE(m_pages);
}

// 0x2131e0
EditButtonBar* EditButtonBar::create(CCArray* buttons, CCPoint pos, int tab, bool createItems)
{
	EditButtonBar* ret = new EditButtonBar();
	if (ret->init(buttons, pos, tab, createItems)) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return NULL;
}

// 0x212d10
bool EditButtonBar::init(CCArray* buttons, CCPoint pos, int tab, bool createItems)
{
	// the binary does not call CCNode::init here
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_pages = CCArray::create();
	m_pages->retain();

	CCArray* pageButtons = CCArray::create();
	pageButtons->addObject(CCArray::create());
	int page = 0;

	for (unsigned int i = 0; i < buttons->count(); i++) {
		CCNode* btn = (CCNode*)buttons->objectAtIndex(i);
		CCArray* current = (CCArray*)pageButtons->objectAtIndex(page);
		// tag 0 marks a page break (setupCreateMenu adds a CCNode with tag 0)
		bool pageBreak = btn->getTag() == 0;

		if (!pageBreak && createItems) {
			// note: done before the page-full check below, so a button that starts a new page keeps the previous page index
			((CreateMenuItem*)btn)->setPage(page);
			((CreateMenuItem*)btn)->setTab(tab);
		}

		if (current->count() > 11) {
			CCArray* next = CCArray::create();
			if (!pageBreak)
				next->addObject(btn);
			page++;
			pageButtons->addObject(next);
		}
		else if (pageBreak) {
			page++;
			pageButtons->addObject(CCArray::create());
		}
		else {
			current->addObject(btn);
		}
	}

	for (unsigned int i = 0; i < pageButtons->count(); i++)
		m_pages->addObject(ButtonPage::create((CCArray*)pageButtons->objectAtIndex(i), pos));

	m_scrollLayer = BoomScrollLayer::create(m_pages, 0, m_pages->count() > 1);
	this->addChild(m_scrollLayer);
	m_scrollLayer->setPagesIndicatorPosition(ccp(winSize.width * 0.5f, CCDirector::sharedDirector()->getScreenBottom() + 5.0f));
	m_scrollLayer->setTouchEnabled(false);

	if (m_pages->count() > 1) {
		CCMenu* menu = CCMenu::create();
		this->addChild(menu);

		const char* arrow = "GJ_arrow_02_001.png";
		CCSprite* leftSpr = CCSprite::createWithSpriteFrameName(arrow);
		leftSpr->setScale(0.8f);
		// onLeft/onRight take no sender in the binary
		CCMenuItemSpriteExtra* leftBtn = CCMenuItemSpriteExtra::create(leftSpr, NULL, this, (SEL_MenuHandler)(&EditButtonBar::onLeft));
		menu->addChild(leftBtn);
		float y = pos.y - 36.0f - 2.0f;
		leftBtn->setPosition(menu->convertToNodeSpace(ccp(pos.x - 134.0f, y)));

		CCSprite* rightSpr = CCSprite::createWithSpriteFrameName(arrow);
		rightSpr->setScale(0.8f);
		rightSpr->setFlipX(true);
		CCMenuItemSpriteExtra* rightBtn = CCMenuItemSpriteExtra::create(rightSpr, NULL, this, (SEL_MenuHandler)(&EditButtonBar::onRight));
		menu->addChild(rightBtn);
		rightBtn->setPosition(menu->convertToNodeSpace(ccp(134.0f + pos.x, y)));
	}

	return true;
}

// 0x212940
int EditButtonBar::getPage()
{
	return m_scrollLayer->getRelativePageForNum(m_scrollLayer->getCurrentScreen());
}

// 0x212990
void EditButtonBar::goToPage(int page)
{
	m_scrollLayer->getTotalPages(); // result unused in the binary
	m_scrollLayer->instantMoveToPage(page - 1);
	m_scrollLayer->instantMoveToPage(page);
}

// 0x212a00
void EditButtonBar::onLeft(CCObject*)
{
	goToPage(m_scrollLayer->getCurrentScreen() - 1);
}

// 0x212a50
void EditButtonBar::onRight(CCObject*)
{
	goToPage(m_scrollLayer->getCurrentScreen() + 1);
}
