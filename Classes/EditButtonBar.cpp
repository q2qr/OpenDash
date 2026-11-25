#include "EditButtonBar.h"
#include "ButtonPage.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;

// 0x212810
EditButtonBar::~EditButtonBar()
{
	CC_SAFE_RELEASE(m_pages);
}

// 1.3 0x16da9c
EditButtonBar* EditButtonBar::create(CCArray* buttons, CCPoint pos)
{
	EditButtonBar* ret = new EditButtonBar();
	if (ret->init(buttons, pos)) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return NULL;
}

// 1.3 0x16d760
bool EditButtonBar::init(CCArray* buttons, CCPoint pos)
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

	m_scrollLayer = BoomScrollLayer::create(m_pages, 0, m_pages->count() > 2);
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

// 1.3 0x16d720
void EditButtonBar::onLeft(CCObject*)
{
	m_scrollLayer->instantMoveToPage(m_scrollLayer->getCurrentScreen() - 1);
}

// 1.3 0x16d740
void EditButtonBar::onRight(CCObject*)
{
	m_scrollLayer->instantMoveToPage(m_scrollLayer->getCurrentScreen() + 1);
}
