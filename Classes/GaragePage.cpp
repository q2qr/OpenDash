#include "GaragePage.h"
#include "GameManager.h"
#include "GameToolbox.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;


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

	CCMenu* menu = CCMenu::create();
	addChild(menu, 2);

	m_selectSprite = CCSprite::createWithSpriteFrameName("GJ_select_001.png");
	m_selectSprite->setScale(0.85f);
	addChild(m_selectSprite, 1);

	CCArray* row1 = CCArray::create();
	CCArray* row2 = CCArray::create();
	CCArray* row3 = CCArray::create();

	std::string prefix;
	int selectedID;
	int unlockType;
	int count;
	switch (type) {
	case IconType::Cube:
		prefix = "player";
		selectedID = GM->getPlayerFrame();
		unlockType = (int)UnlockType::Cube;
		count = 38;
		break;
	case IconType::Ship:
		prefix = "ship";
		selectedID = GM->getPlayerShip();
		unlockType = (int)UnlockType::Ship;
		count = 14;
		break;
	case IconType::Ball:
		prefix = "player_ball";
		selectedID = GM->getPlayerBall();
		unlockType = (int)UnlockType::Ball;
		count = 7;
		break;
	case IconType::UFO:
		prefix = "bird";
		selectedID = GM->getPlayerBird();
		unlockType = (int)UnlockType::Bird;
		count = 7;
		break;
	case IconType::Special:
		prefix = "player_special";
		selectedID = GM->getPlayerStreak();
		unlockType = (int)UnlockType::Special;
		count = 2;
		break;
	default:
		// TODO: the binary leaves these uninitialised here (unreachable for valid IconTypes)
		selectedID = 0;
		unlockType = 0;
		count = 0;
		break;
	}

	CCMenuItemSpriteExtra* selectedItem = NULL;
	for (int i = 1; i <= count; i++) {
		CCSprite* iconSprite;
		if (GM->isIconUnlocked(i, type)) {
			CCSprite* square = CCSprite::createWithSpriteFrameName("playerSquare_001.png");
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
		menu->addChild(item);

		if (i <= 14)
			row1->addObject(item);
		else if (i > 28)
			row3->addObject(item);
		else
			row2->addObject(item);

		if (i == selectedID)
			selectedItem = item;
	}

	float y = winSize.height * 0.5f - 5.0f;
	GameToolbox::alignItemsHorisontally(row1, 5.0f, menu->convertToNodeSpace(ccp(winSize.width * 0.5f, y)));
	GameToolbox::alignItemsHorisontally(row2, 5.0f, menu->convertToNodeSpace(ccp(winSize.width * 0.5f, y - 31.0f)));
	GameToolbox::alignItemsHorisontally(row3, 5.0f, menu->convertToNodeSpace(ccp(winSize.width * 0.5f, y - 62.0f)));

	if (selectedItem)
		m_selectSprite->setPosition(menu->convertToWorldSpace(selectedItem->getPosition()));

    return true;
}

void GaragePage::onSelect(CCObject* sender)
{
	(m_garage->*m_handler)(sender);

	if (m_garage->getDoSelect()) {
		CCNode* node = (CCNode*)sender;
		m_selectSprite->setPosition(convertToNodeSpace(node->getParent()->convertToWorldSpace(node->getPosition())));
	}
}