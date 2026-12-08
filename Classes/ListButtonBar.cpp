#include "ListButtonBar.h"
#include "ListButtonPage.h"
#include "BoomScrollLayer.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;

ListButtonBar::~ListButtonBar()
{
	CC_SAFE_RELEASE(m_pages);
}

ListButtonBar* ListButtonBar::create(CCArray* buttons, CCPoint position, int columns, int rows,
	float spacingX, float spacingY, float buttonSize, float arrowOffset, int arrowType)
{
	ListButtonBar* pRet = new ListButtonBar();
	pRet->m_scrollLayer = NULL;
	pRet->m_pages = NULL;
	pRet->m_delegate = NULL;
	if (pRet->init(buttons, position, columns, rows, spacingX, spacingY, buttonSize, arrowOffset, arrowType))
	{
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return NULL;
}

bool ListButtonBar::init(CCArray* buttons, CCPoint position, int columns, int rows,
	float spacingX, float spacingY, float buttonSize, float arrowOffset, int arrowType)
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_pages = CCArray::create();
	m_pages->retain();

	// split the buttons into pages; a button tagged -1 starts a new page and is not added
	CCArray* pageButtons = CCArray::create();
	pageButtons->addObject(CCArray::create());
	unsigned int perPage = columns * rows;
	int pageIndex = 0;
	for (unsigned int i = 0; i < buttons->count(); i++)
	{
		CCNode* button = (CCNode*)buttons->objectAtIndex(i);
		CCArray* page = (CCArray*)pageButtons->objectAtIndex(pageIndex);
		bool pageBreak = button->getTag() == -1;
		if (page->count() < perPage && !pageBreak)
		{
			page->addObject(button);
			continue;
		}
		CCArray* newPage = CCArray::create();
		if (!pageBreak)
			newPage->addObject(button);
		pageIndex++;
		pageButtons->addObject(newPage);
	}

	for (unsigned int i = 0; i < pageButtons->count(); i++)
	{
		CCArray* page = (CCArray*)pageButtons->objectAtIndex(i);
		m_pages->addObject(ListButtonPage::create(page, position, columns, rows, spacingX, spacingY, buttonSize));
	}

	m_scrollLayer = BoomScrollLayer::create(m_pages, 0, m_pages->count() > 1);
	addChild(m_scrollLayer);
	m_scrollLayer->setPagesIndicatorPosition(CCPoint(winSize.width * 0.5f, CCDirector::sharedDirector()->getScreenBottom() + 6.0f));
	m_scrollLayer->setTouchEnabled(false);

	if (m_pages->count() > 1)
	{
		CCMenu* menu = CCMenu::create();
		addChild(menu);

		const char* arrowFrame = CCString::createWithFormat("GJ_arrow_%02d_001.png", arrowType)->getCString();

		CCSprite* leftSpr = CCSprite::createWithSpriteFrameName(arrowFrame);
		leftSpr->setScale(0.8f);
		CCMenuItemSpriteExtra* leftBtn = CCMenuItemSpriteExtra::create(leftSpr, NULL, this, menu_selector(ListButtonBar::onLeft));
		menu->addChild(leftBtn);
		leftBtn->setSizeMult(1.5f);
		leftBtn->setPosition(menu->convertToNodeSpace(position + CCPoint(-arrowOffset, 0.0f)));

		CCSprite* rightSpr = CCSprite::createWithSpriteFrameName(arrowFrame);
		rightSpr->setScale(0.8f);
		rightSpr->setFlipX(true);
		CCMenuItemSpriteExtra* rightBtn = CCMenuItemSpriteExtra::create(rightSpr, NULL, this, menu_selector(ListButtonBar::onRight));
		menu->addChild(rightBtn);
		rightBtn->setPosition(menu->convertToNodeSpace(position + CCPoint(arrowOffset, 0.0f)));
		rightBtn->setSizeMult(1.5f);
	}
	else
	{
		m_scrollLayer->setShowPagesIndicator(false);
	}

	return true;
}

int ListButtonBar::getPage()
{
	return m_scrollLayer->getRelativePageForNum(m_scrollLayer->getCurrentScreen());
}

void ListButtonBar::goToPage(int page)
{
	m_scrollLayer->getTotalPages(); // result unused in 1.93
	m_scrollLayer->instantMoveToPage(page - 1);
	m_scrollLayer->instantMoveToPage(page);
	if (m_delegate)
		m_delegate->listButtonBarSwitchedPage(this, page);
}

void ListButtonBar::onLeft(CCObject* sender)
{
	goToPage(m_scrollLayer->getCurrentScreen() - 1);
}

void ListButtonBar::onRight(CCObject* sender)
{
	goToPage(m_scrollLayer->getCurrentScreen() + 1);
}
