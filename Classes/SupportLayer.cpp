#include "SupportLayer.h"
#include "GameToolbox.h"
#include "AppDelegate.h"
#include "PlatformToolbox.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;

SupportLayer* SupportLayer::create()
{
	SupportLayer* pRet = new SupportLayer();
	if (pRet->init("Support"))
	{
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return NULL;
}

void SupportLayer::exitLayer(CCObject*)
{
	GJDropDownLayer::exitLayer();
}

void SupportLayer::customSetup()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	ButtonSprite* emailSpr = ButtonSprite::create("Email Support", 220, 0, 1.0f, true);
	CCMenuItemSpriteExtra* emailBtn = CCMenuItemSpriteExtra::create(emailSpr, NULL, this, menu_selector(SupportLayer::onEmail));
	CCMenu* menu = CCMenu::create(emailBtn, NULL);
	menu->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 50.0f));
	m_internalLayer->addChild(menu, 1);

	float leftX = winSize.width * 0.5f - 55.0f;
	float rightX = winSize.width * 0.5f + 45.0f;

	CCMenu* logoMenu = CCMenu::create();

	CCSprite* developedBy = CCSprite::createWithSpriteFrameName("developedBy_001.png");
	m_internalLayer->addChild(developedBy);
	developedBy->setPosition(ccp(leftX, winSize.height * 0.5f - 20.0f));

	CCSprite* robtopSpr = CCSprite::createWithSpriteFrameName("robtoplogo_small.png");
	CCMenuItemSpriteExtra* robtopBtn = CCMenuItemSpriteExtra::create(robtopSpr, NULL, this, menu_selector(SupportLayer::onRobTop));
	logoMenu->addChild(robtopBtn);
	robtopBtn->setPosition(logoMenu->convertToNodeSpace(ccp(rightX, developedBy->getPosition().y)));

	CCSprite* poweredBy = CCSprite::createWithSpriteFrameName("poweredBy_001.png");
	m_internalLayer->addChild(poweredBy);
	poweredBy->setPosition(ccp(leftX, developedBy->getPosition().y - 50.0f));

	CCSprite* cocosSpr = CCSprite::createWithSpriteFrameName("cocos2DxLogo.png");
	CCMenuItemSpriteExtra* cocosBtn = CCMenuItemSpriteExtra::create(cocosSpr, NULL, this, menu_selector(SupportLayer::onCocos2d));
	logoMenu->addChild(cocosBtn);
	cocosBtn->setPosition(logoMenu->convertToNodeSpace(ccp(rightX, poweredBy->getPosition().y)));

	m_internalLayer->addChild(logoMenu, 2);
}

void SupportLayer::onEmail(CCObject*)
{
	if (!GameToolbox::doWeHaveInternet())
		return;

	std::string userID = PlatformToolbox::getUniqueUserID();
	int platform = AppDelegate::get()->getIsIOS();
	std::string body = CCString::createWithFormat("\n\nGame: %s\n\nUserID: %s\n\nPlatform: %i\n\nVersion: %i - %i",
		"Geometry Dash", userID.c_str(), platform, 4, 4)->getCString();

	PlatformToolbox::sendMail("Geometry Dash Support", body.c_str(), "support@robtopgames.com");
}

void SupportLayer::onRobTop(CCObject*)
{
	CCApplication::sharedApplication()->openURL("http://www.robtopgames.com");
}

void SupportLayer::onCocos2d(CCObject*)
{
	CCApplication::sharedApplication()->openURL("http://www.cocos2d-x.org");
}
