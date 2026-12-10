#include "InfoAlertButton.h"
#include "FLAlertLayer.h"
USING_NS_CC;

// 0x401670
InfoAlertButton* InfoAlertButton::create(std::string title, std::string description, float scale)
{
	InfoAlertButton* pRet = new InfoAlertButton();
	if (pRet && pRet->init(title, description, scale)) {
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

// 0x4015a0
bool InfoAlertButton::init(std::string title, std::string description, float scale)
{
	CCSprite* sprite = CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png");
	sprite->setScale(scale);
	if (!CCMenuItemSpriteExtra::init(sprite, nullptr, nullptr, nullptr))
		return false;
	setSizeMult(1.5f);
	m_title = title;
	m_description = description;
	return true;
}

// 0x4014b0
void InfoAlertButton::activate()
{
	if (!m_bEnabled)
		return;
	FLAlertLayer::create(nullptr, m_title.c_str(), m_description, "OK", nullptr, 400.0f)->show();
}
