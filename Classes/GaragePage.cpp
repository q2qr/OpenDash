#include "GaragePage.h"
#include "GameManager.h"
#include "GameToolbox.h"
#include "BoomScrollLayer.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;

// inlined into create in the binary
GaragePage::GaragePage()
{
	m_garage = NULL;
	m_selectSprite = NULL;
	m_selectedItem = NULL;
	m_itemsPerPage = 0;
}

GaragePage::~GaragePage()
{
}

GaragePage* GaragePage::create(IconType type, GJGarageLayer* garage, SEL_MenuHandler selector)
{
	GaragePage* ret = new GaragePage();
	if (ret) {
		if (ret->init(type, garage, selector)) {
			ret->autorelease();
			return ret;
		}

		delete ret;
	}

	return NULL;
}

bool GaragePage::init(IconType type, GJGarageLayer* garage, SEL_MenuHandler selector)
{
	if (!CCLayer::init())
		return false;

	m_garage = garage;
	m_handler = selector;
	m_type = type;

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_selectSprite = CCSprite::createWithSpriteFrameName("GJ_select_001.png");
	m_selectSprite->setScale(0.85f);
	addChild(m_selectSprite, 1);

	CCArray* items = CCArray::create();
	m_itemsPerPage = 36;

	std::string prefix;
	int selectedID;
	int unlockType;
	int count;
	switch (type) {
	case IconType::Cube:
		prefix = "player";
		selectedID = GM->getPlayerFrame();
		unlockType = (int)UnlockType::Cube;
		count = 48;
		break;
	case IconType::Ship:
		prefix = "ship";
		selectedID = GM->getPlayerShip();
		unlockType = (int)UnlockType::Ship;
		count = 18;
		break;
	case IconType::Ball:
		prefix = "player_ball";
		selectedID = GM->getPlayerBall();
		unlockType = (int)UnlockType::Ball;
		count = 10;
		break;
	case IconType::UFO:
		prefix = "bird";
		selectedID = GM->getPlayerBird();
		unlockType = (int)UnlockType::Bird;
		count = 10;
		break;
	case IconType::Special:
		prefix = "player_special";
		selectedID = GM->getPlayerStreak();
		unlockType = (int)UnlockType::Special;
		count = 2;
		break;
	default:
		// no default case in the binary (IconType::Dart included): these stay uninitialised there, zeroed here
		selectedID = 0;
		unlockType = 0;
		count = 0;
		break;
	}

	CCSprite* square = CCSprite::createWithSpriteFrameName("playerSquare_001.png");
	float squareWidth = square->getTextureRect().size.width;

	for (int i = 1; i <= count; i++) {
		CCSprite* iconSprite;
		if (GM->isIconUnlocked(i, type)) {
			iconSprite = CCSprite::createWithSpriteFrameName(CCString::createWithFormat("%s_%02d_001.png", prefix.c_str(), i)->getCString());
			const char* secondFrame = CCString::createWithFormat("%s_%02d_2_001.png", prefix.c_str(), i)->getCString();
			if (unlockType != (int)UnlockType::Special) {
				CCSprite* secondSprite = CCSprite::createWithSpriteFrameName(secondFrame);
				iconSprite->addChild(secondSprite, -1);
				secondSprite->setPosition(iconSprite->convertToNodeSpace(CCPointZero));
				iconSprite->setColor(ccc3(175, 175, 175));
				secondSprite->setColor(ccc3(255, 255, 255));
			}

			float scale = square->getContentSize().width * 0.85f / iconSprite->getContentSize().width;
			if (scale >= 0.85f)
				scale = 0.85f;
			iconSprite->setScale(scale);
		}
		else {
			// 1.93: locked cubes 47 and 48 are not shown at all
			if (type == IconType::Cube && (unsigned int)(i - 47) <= 1)
				continue;

			std::string lockFrame("GJ_lock_001.png");
			iconSprite = CCSprite::createWithSpriteFrameName("playerSquare_001.png");
			CCSprite* lockSprite = CCSprite::createWithSpriteFrameName(lockFrame.c_str());
			iconSprite->addChild(lockSprite);
			lockSprite->setPosition(ccp(iconSprite->getTextureRect().size.width * 0.5f, iconSprite->getTextureRect().size.height * 0.5f));
			iconSprite->setColor(ccc3(175, 175, 175));
			if (i == 13 && type == IconType::Cube)
				m_garage->setRateSprite(iconSprite);
			iconSprite->setScale(0.85f);
		}

		CCMenuItemSpriteExtra* item = CCMenuItemSpriteExtra::create(iconSprite, NULL, this, menu_selector(GaragePage::onSelect));
		item->setTag(i);
		items->addObject(item);

		if (i == selectedID)
			m_selectedItem = item;
	}

	float y = winSize.height * 0.5f - 5.0f;
	ListButtonBar* bar = ListButtonBar::create(items, ccp(winSize.width * 0.5f, y - 31.0f), 12, 3, 5.0f, 5.0f,
		(float)(int)(squareWidth * 0.85f), 220.0f, 1);
	addChild(bar, 100);
	bar->setDelegate(this);
	bar->setTag((int)type);
	bar->goToPage((selectedID - 1) / m_itemsPerPage);

	bar->m_scrollLayer->setPagesIndicatorPosition(ccp(winSize.width * 0.5f, y - 62.0f - 15.0f));
	bar->m_scrollLayer->setDotScale(0.5f);
	bar->m_scrollLayer->setShowPagesIndicator(false);

	return true;
}

void GaragePage::updateSelect(CCNode* node)
{
	if (!node)
		return;

	m_selectSprite->setPosition(convertToNodeSpace(node->getParent()->convertToWorldSpace(node->getPosition())));
	m_selectSprite->setVisible(true);
	m_selectedItem = node;
}

void GaragePage::listButtonBarSwitchedPage(ListButtonBar* bar, int page)
{
	int selectedID;
	switch ((IconType)bar->getTag()) {
	case IconType::Cube: selectedID = GM->getPlayerFrame(); break;
	case IconType::Ship: selectedID = GM->getPlayerShip(); break;
	case IconType::Ball: selectedID = GM->getPlayerBall(); break;
	case IconType::UFO: selectedID = GM->getPlayerBird(); break;
	case IconType::Special: selectedID = GM->getPlayerStreak(); break;
	default: selectedID = 0; break;
	}

	// only pages 0 and 1 are considered; updateSelect sets the sprite visible again right after (as in the binary)
	if (selectedID <= m_itemsPerPage)
		m_selectSprite->setVisible(page == 0);
	else
		m_selectSprite->setVisible(page == 1);
	updateSelect(m_selectedItem);
}

void GaragePage::onSelect(CCObject* sender)
{
	(m_garage->*m_handler)(sender);

	if (m_garage->getDoSelect())
		updateSelect((CCNode*)sender);
}
