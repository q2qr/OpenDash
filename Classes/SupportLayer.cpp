#include "SupportLayer.h"
#include "GJAccountManager.h"
#include "GameManager.h"
#include "GameLevelManager.h"
#include "GameToolbox.h"
#include "AchievementManager.h"
#include "AppDelegate.h"
#include "PlatformToolbox.h"
#include "FLAlertLayer.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "RT_COCOS/CCMenuItemToggler.h"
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

SupportLayer::~SupportLayer()
{
	if (GameLevelManager::sharedState()->getUActionDelegate() == this)
		GameLevelManager::sharedState()->setUActionDelegate(nullptr);
}

void SupportLayer::exitLayer()
{
	GJDropDownLayer::exitLayer(NULL);
}

void SupportLayer::createToggleButton(std::string text, SEL_MenuHandler callback, bool toggled, CCMenu* menu, CCPoint position)
{
	// identical to OptionsLayer::createToggleButton in the binary
	CCSprite* onSprite = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
	CCSprite* offSprite = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");

	onSprite->setScale(0.8f);
	offSprite->setScale(0.8f);

	CCMenuItemToggler* toggler = CCMenuItemToggler::create(onSprite, offSprite, this, callback);
	toggler->toggle(toggled);
	menu->addChild(toggler);
	toggler->setPosition(menu->convertToNodeSpace(position));
	toggler->setSizeMult(1.5f);

	CCLabelBMFont* label = CCLabelBMFont::create(text.c_str(), "bigFont.fnt");
	m_internalLayer->addChild(label);
	label->setAnchorPoint(ccp(0.0f, 0.5f));
	label->setPosition(position + ccp(onSprite->getContentSize().width * 0.5f * 0.8f + 8.0f, 0.0f));

	if (label->getContentSize().width > 120.0f)
		label->setScale(120.0f / label->getContentSize().width);

	label->setScale(label->getScale() > 0.5f ? 0.5f : label->getScale());
}

void SupportLayer::customSetup()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	ButtonSprite* faqSpr = ButtonSprite::create("FAQ", 220, 0, 1.0f, true);
	CCMenuItemSpriteExtra* faqBtn = CCMenuItemSpriteExtra::create(faqSpr, NULL, this, menu_selector(SupportLayer::onFAQ));
	ButtonSprite* emailSpr = ButtonSprite::create("Email Support", 220, 0, 1.0f, true);
	CCMenuItemSpriteExtra* emailBtn = CCMenuItemSpriteExtra::create(emailSpr, NULL, this, menu_selector(SupportLayer::onEmail));
	CCMenu* menu = CCMenu::create(faqBtn, emailBtn, NULL);
	menu->alignItemsVerticallyWithPadding(15.0f);
	menu->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 60.0f));

	createToggleButton("Low Detail Mode", menu_selector(SupportLayer::onLowDetail), !GM->getPerformanceMode(), menu,
		ccp(winSize.width * 0.5f - 160.0f, winSize.height * 0.5f - 90.0f));

	ButtonSprite* restoreSpr = ButtonSprite::create("Restore", 220, 0, 0.4f, false, "bigFont.fnt", "GJ_button_04.png", 25.0f);
	CCMenuItemSpriteExtra* restoreBtn = CCMenuItemSpriteExtra::create(restoreSpr, NULL, this, menu_selector(SupportLayer::onRestore));
	menu->addChild(restoreBtn);
	restoreBtn->setPosition(menu->convertToNodeSpace(ccp(winSize.width * 0.5f + 135.0f, winSize.height * 0.5f - 90.0f)));

	if (GJAccountManager::sharedState()->getAccountID() > 0)
	{
		ButtonSprite* reqSpr = ButtonSprite::create("Req", 220, 0, 0.4f, false, "bigFont.fnt", "GJ_button_04.png", 25.0f);
		CCMenuItemSpriteExtra* reqBtn = CCMenuItemSpriteExtra::create(reqSpr, NULL, this, menu_selector(SupportLayer::onRequestAccess));
		menu->addChild(reqBtn);
		reqBtn->setPosition(menu->convertToNodeSpace(ccp(winSize.width * 0.5f + 60.0f, winSize.height * 0.5f - 90.0f)));
	}

	m_internalLayer->addChild(menu, 1);

	float leftX = winSize.width * 0.5f - 55.0f;
	float rightX = winSize.width * 0.5f + 45.0f;

	CCMenu* logoMenu = CCMenu::create();

	CCSprite* developedBy = CCSprite::createWithSpriteFrameName("developedBy_001.png");
	m_internalLayer->addChild(developedBy);
	developedBy->setPosition(ccp(leftX, winSize.height * 0.5f));

	CCSprite* robtopSpr = CCSprite::createWithSpriteFrameName("robtoplogo_small.png");
	CCMenuItemSpriteExtra* robtopBtn = CCMenuItemSpriteExtra::create(robtopSpr, NULL, this, menu_selector(SupportLayer::onRobTop));
	logoMenu->addChild(robtopBtn);
	robtopBtn->setPosition(logoMenu->convertToNodeSpace(ccp(rightX, developedBy->getPosition().y)));

	CCSprite* poweredBy = CCSprite::createWithSpriteFrameName("poweredBy_001.png");
	m_internalLayer->addChild(poweredBy);
	poweredBy->setPosition(ccp(leftX, developedBy->getPosition().y - 35.0f));

	CCSprite* cocosSpr = CCSprite::createWithSpriteFrameName("cocos2DxLogo.png");
	CCMenuItemSpriteExtra* cocosBtn = CCMenuItemSpriteExtra::create(cocosSpr, NULL, this, menu_selector(SupportLayer::onCocos2d));
	logoMenu->addChild(cocosBtn);
	cocosBtn->setPosition(logoMenu->convertToNodeSpace(ccp(rightX, poweredBy->getPosition().y)));

	CCLabelBMFont* fmodLabel = CCLabelBMFont::create("FMOD by Firelight Technologies", "goldFont.fnt");
	fmodLabel->setScale(0.4f);
	m_internalLayer->addChild(fmodLabel);
	fmodLabel->setPosition(ccp(winSize.width * 0.5f, poweredBy->getPosition().y - 26.0f));

	if (!AchievementManager::sharedState()->isAchievementEarned("geometry.ach.secret08"))
	{
		CCLabelBMFont* blockbite = CCLabelBMFont::create("\"blockbite\"", "chatFont.fnt");
		addChild(blockbite, 3);
		blockbite->setScale(0.5f);
		blockbite->setColor(ccc3(255, 255, 255));
		blockbite->setOpacity(0);
		blockbite->setPosition(ccp(winSize.width - 32.0f, 8.0f));
		blockbite->runAction(CCFadeTo::create(10.0f, 100));
	}

	m_internalLayer->addChild(logoMenu, 2);
}

void SupportLayer::onEmail(CCObject* sender)
{
	if (!GameToolbox::doWeHaveInternet())
		return;

	FLAlertLayer::create(this, "Send Email", "Do you want to send an <cg>email</c> to <cy>RobTop Games</c> support?", "Cancel", "Email", 300.0f)->show();
}

void SupportLayer::sendSupportMail()
{
	int platform = AppDelegate::get()->getIsIOS();
	std::string body = CCString::createWithFormat("\n\nGame: %s\n\nUserID: %s\n\nAccount: %s\n\nPlatform: %i\n\nVersion: %i - %i",
		"Geometry Dash", GM->getPlayerUDID().c_str(), GJAccountManager::sharedState()->getAccountUserName().c_str(), platform, 20, 29)->getCString();

	PlatformToolbox::sendMail("Geometry Dash Support", body.c_str(), "support@robtopgames.com");
}

void SupportLayer::FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked)
{
	if (button2Clicked)
		sendSupportMail();
}

void SupportLayer::onFAQ(CCObject* sender)
{
	CCApplication::sharedApplication()->openURL("http://www.robtopgames.com/gd/faq");
}

void SupportLayer::onLowDetail(CCObject* sender)
{
	GM->unloadBackground();
	GM->setPerformanceMode(!GM->getPerformanceMode());

	if (!GM->getShowedLowDetailDialog())
	{
		GM->setShowedLowDetailDialog(true);
		FLAlertLayer::create(NULL, "Low Detail Mode", "Low detail mode disables a lot of visual effects to increase performance.", "OK", NULL, 300.0f)->show();
	}
}

void SupportLayer::onRestore(CCObject* sender)
{
	if (GameToolbox::doWeHaveInternet())
		GameLevelManager::sharedState()->restoreItems(); // 0x22d7f0
}

void SupportLayer::onRobTop(CCObject* sender)
{
	CCApplication::sharedApplication()->openURL("http://www.robtopgames.com");
}

void SupportLayer::onCocos2d(CCObject* sender)
{
	CCApplication::sharedApplication()->openURL("http://www.cocos2d-x.org");
}

void SupportLayer::onRequestAccess(CCObject* sender)
{
	if (GM->getHasRatingPower())
	{
		FLAlertLayer::create(NULL, "Granted", "This account has access to the rating suggestion system.", "OK", NULL, 300.0f)->show();
		return;
	}

	GameLevelManager::sharedState()->setUActionDelegate(this);
	if (GameLevelManager::sharedState()->requestUserAccess())
	{
		m_uploadPopup = UploadActionPopup::create(this, "Loading...");
		m_uploadPopup->show();
	}
}

void SupportLayer::uploadActionFinished(int id, int type)
{
	if (type == (int)GJHttpType::RequestUserAccess && m_uploadPopup)
		m_uploadPopup->showSuccessMessage("Success! Access granted.");
}

void SupportLayer::uploadActionFailed(int id, int type)
{
	if (type == (int)GJHttpType::RequestUserAccess && m_uploadPopup)
		m_uploadPopup->showFailMessage("Failed. Nothing found.");
}

void SupportLayer::onClosePopup(UploadActionPopup* popup)
{
	popup->closePopup();
	m_uploadPopup = nullptr;
}
