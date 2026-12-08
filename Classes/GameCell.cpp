#include "GameCell.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "PlatformToolbox.h"
USING_NS_CC;

GameCell::GameCell(const char* identifier, float width, float height) : TableViewCell(identifier, width, height)
{
	init();
}

bool GameCell::init()
{
	m_unk150 = 0;
	return true;
}

void GameCell::draw()
{
	CCSize size = CCSize(m_width, m_height);
	ccDrawColor4B(0, 0, 0, 75);
	glLineWidth(2.0f);
	ccDrawLine(CCPoint(1.0f, size.height), CCPoint(size.width - 1.0f, size.height));
}

void GameCell::loadFromString(std::string game)
{
	m_mainLayer->removeAllChildrenWithCleanup(true);

	m_url = CCString::createWithFormat("http://www.robtopgames.com/download/%s%i", game.c_str(), 1)->getCString();

	CCSprite* sprite = PlatformToolbox::spriteFromSavedFile(CCString::createWithFormat("promo_%s.png", game.c_str())->getCString());
	if (!sprite)
		return;

	if (CCDirector::sharedDirector()->getContentScaleFactor() == 4.0f)
		sprite->setScale(2.0f);

	CCMenuItemSpriteExtra* item = CCMenuItemSpriteExtra::create(sprite, NULL, this, menu_selector(GameCell::onTouch));
	item->setDarkenClick(true);
	item->setShouldAnimate(false);
	item->setScale(0.98f);
	item->setOriginalScale(0.98f);

	CCMenu* menu = CCMenu::create(item, NULL);
	m_mainLayer->addChild(menu);
	menu->setPosition(CCPoint(m_width * 0.5f, m_height * 0.5f));
}

void GameCell::onTouch(CCObject* sender)
{
	CCApplication::sharedApplication()->openURL(m_url.c_str());
}

void GameCell::updateBGColor(int index)
{
	if (index & 1) {
		m_backgroundLayer->setColor(ccc3(0, 0, 0));
		m_backgroundLayer->setOpacity(0);
	}
	else {
		m_backgroundLayer->setColor(ccc3(0, 0, 0));
		m_backgroundLayer->setOpacity(150);
	}
}
