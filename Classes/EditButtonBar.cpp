#include "EditButtonBar.h"
#include "ButtonPage.h"
#include "CreateMenuItem.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;

// 0x3205d0
EditButtonBar::~EditButtonBar()
{
	CC_SAFE_RELEASE(m_pages);
	CC_SAFE_RELEASE(m_buttonArray);
}

// 0x321370
EditButtonBar* EditButtonBar::create(CCArray* buttons, CCPoint pos, int tab, bool createItems, int buttonsPerRow, int rows)
{
	EditButtonBar* ret = new EditButtonBar();
	if (ret->init(buttons, pos, tab, createItems, buttonsPerRow, rows)) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return NULL;
}

// 0x321290
bool EditButtonBar::init(CCArray* buttons, CCPoint pos, int tab, bool createItems, int buttonsPerRow, int rows)
{
	if (!CCNode::init())
		return false;

	m_buttonArray = CCArray::create();
	m_buttonArray->retain();
	m_buttonArray->addObjectsFromArray(buttons);
	m_pages = CCArray::create();
	m_pages->retain();
	m_position = pos;
	m_tab = tab;
	m_createItems = createItems;
	loadFromItems(m_buttonArray, buttonsPerRow, rows, false);
	return true;
}

// 0x321240
void EditButtonBar::reloadItems(int buttonsPerRow, int rows)
{
	if (m_buttonArray)
		loadFromItems(m_buttonArray, buttonsPerRow, rows, false);
}

// 0x320b40
void EditButtonBar::loadFromItems(CCArray* items, int buttonsPerRow, int rows, bool keepPage)
{
	int currentPage = 0;
	if (m_scrollLayer)
		currentPage = m_scrollLayer->getCurrentScreen();

	items->retain();
	if (m_buttonArray) {
		for (unsigned int i = 0; i < m_buttonArray->count(); i++)
			((CCNode*)m_buttonArray->objectAtIndex(i))->removeFromParentAndCleanup(false);
		m_buttonArray->release();
	}
	m_buttonArray = items;
	m_pages->removeAllObjects();
	removeAllChildren();
	m_scrollLayer = NULL;

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCArray* pageButtons = CCArray::create();
	pageButtons->addObject(CCArray::create());
	int page = 0;

	float width = winSize.width - 240.0f;
	float rowSpacing = (float)(rows * 4 - 4);
	float rowsF = (float)rows;
	float buttonWidth = (width - (float)(buttonsPerRow * 4 - 4)) / (float)buttonsPerRow;
	float buttonHeight = (78.0f - rowSpacing) / rowsF;
	int perPage = rows * buttonsPerRow;
	float scale = MIN(buttonWidth / 40.0f, buttonHeight / 40.0f);
	float size = 40.0f * scale;

	for (unsigned int i = 0; i < items->count(); i++) {
		CCMenuItemSpriteExtra* btn = (CCMenuItemSpriteExtra*)items->objectAtIndex(i);
		btn->setScale(scale);
		btn->setOriginalScale(scale);
		CCArray* current = (CCArray*)pageButtons->objectAtIndex(page);
		// tag 0 marks a page break (setupCreateMenu adds a CCNode with tag 0)
		bool pageBreak = btn->getTag() == 0;

		if (!pageBreak && m_createItems) {
			// note: done before the page-full check below, so a button that starts a new page keeps the previous page index
			((CreateMenuItem*)btn)->setPage(page);
			((CreateMenuItem*)btn)->setTab(m_tab);
		}

		if (current->count() < (unsigned int)perPage) {
			if (pageBreak) {
				page++;
				pageButtons->addObject(CCArray::create());
			}
			else {
				current->addObject(btn);
			}
		}
		else {
			CCArray* next = CCArray::create();
			if (!pageBreak)
				next->addObject(btn);
			page++;
			pageButtons->addObject(next);
		}
	}

	for (unsigned int i = 0; i < pageButtons->count(); i++) {
		m_pages->addObject(ButtonPage::create((CCArray*)pageButtons->objectAtIndex(i), m_position, buttonsPerRow, size));
	}

	m_scrollLayer = BoomScrollLayer::create(m_pages, 0, m_pages->count() > 1);
	// TODO(BoomScrollLayer::setOnlyShowOnePage): needed here
	// m_scrollLayer->setOnlyShowOnePage(true);
	m_scrollLayer->setDotScale(0.4f);
	addChild(m_scrollLayer);
	m_scrollLayer->setPagesIndicatorPosition(ccp(winSize.width * 0.5f, 2.0f));
	m_scrollLayer->setTouchEnabled(false);

	if (m_pages->count() > 1) {
		CCMenu* menu = CCMenu::create();
		addChild(menu);

		const char* arrow = "GJ_arrow_02_001.png";
		CCSprite* leftSpr = CCSprite::createWithSpriteFrameName(arrow);
		leftSpr->setScale(0.6f);
		CCMenuItemSpriteExtra* leftBtn = CCMenuItemSpriteExtra::create(leftSpr, NULL, this, menu_selector(EditButtonBar::onLeft));
		menu->addChild(leftBtn);
		float xOffset = winSize.width * 0.5f + 16.0f;
		float y = m_position.y - (size * rowsF + rowSpacing) * 0.5f;
		leftBtn->setPosition(menu->convertToNodeSpace(ccp(m_position.x - xOffset, y)));

		CCSprite* rightSpr = CCSprite::createWithSpriteFrameName(arrow);
		rightSpr->setScale(0.6f);
		rightSpr->setFlipX(true);
		CCMenuItemSpriteExtra* rightBtn = CCMenuItemSpriteExtra::create(rightSpr, NULL, this, menu_selector(EditButtonBar::onRight));
		menu->addChild(rightBtn);
		rightBtn->setPosition(menu->convertToNodeSpace(ccp(xOffset + m_position.x, y)));

		leftBtn->setSizeMult(1.1f);
		rightBtn->setSizeMult(1.1f);
	}

	if (currentPage > 0 && keepPage)
		m_scrollLayer->instantMoveToPage(currentPage);
}

// 0x320720
int EditButtonBar::getPage()
{
	return m_scrollLayer->getRelativePageForNum(m_scrollLayer->getCurrentScreen());
}

// 0x320770
void EditButtonBar::goToPage(int page)
{
	m_scrollLayer->getTotalPages(); // result unused in the binary
	m_scrollLayer->instantMoveToPage(page - 1);
	m_scrollLayer->instantMoveToPage(page);
}

// 0x3207e0
void EditButtonBar::onLeft(CCObject*)
{
	goToPage(m_scrollLayer->getCurrentScreen() - 1);
}

// 0x320830
void EditButtonBar::onRight(CCObject*)
{
	goToPage(m_scrollLayer->getCurrentScreen() + 1);
}
