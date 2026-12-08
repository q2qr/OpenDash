#include "ShareLevelLayer.h"
#include "ShareLevelSettingsLayer.h"
#include "UploadPopup.h"
#include "GJGameLevel.h"
#include "GameToolbox.h"
#include "ButtonSprite.h"
#include "TextArea.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x1f8030)
ShareLevelLayer::ShareLevelLayer()
{
	m_level = nullptr;
}

// 0x2672d0
ShareLevelLayer::~ShareLevelLayer()
{
	CC_SAFE_RELEASE(m_level);
}

// 0x267da0
ShareLevelLayer* ShareLevelLayer::create(GJGameLevel* level)
{
	ShareLevelLayer* pRet = new ShareLevelLayer();
	if (pRet && pRet->init(level))
	{
		pRet->autorelease();
		return pRet;
	}
	else
	{
		delete pRet;
		pRet = NULL;
		return NULL;
	}
}

// 0x267490
bool ShareLevelLayer::init(GJGameLevel* level)
{
	if (!initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	m_level = level;
	m_level->retain();
	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("square04_001.png", CCRect(0, 0, 80, 80));
	bg->setOpacity(255);
	bg->setColor(ccc3(0, 0, 0));
	bg->setContentSize(CCSize(420, 260));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	CCLabelBMFont* nameLabel = CCLabelBMFont::create(m_level->getLevelName().c_str(), "goldFont.fnt");
	m_internalLayer->addChild(nameLabel);
	nameLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 130.0f - 25.0f));

	TextArea* nameInfo = TextArea::create("<cy>You can't change the name once it's shared.</c>", 400.0f, 0, ccp(0.5f, 1.0f), "chatFont.fnt");
	m_internalLayer->addChild(nameInfo);
	nameInfo->setPosition(nameLabel->getPosition() + ccp(0, -20));
	nameInfo->setScale(0.8f);

	std::string levelDesc = level->getLevelDesc();
	const char* desc = "(No description provided)";
	if (levelDesc != "")
		desc = levelDesc.c_str();
	TextArea* descText = TextArea::create(desc, 380.0f, 0, ccp(0.5f, 1.0f), "chatFont.fnt");
	m_internalLayer->addChild(descText);
	descText->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 20.0f));

	TextArea* rightsText = TextArea::create("By sharing a level you give the rights to use the level (in any way) to the creators of Geometry Dash.", 380.0f, 0, ccp(0.5f, 1.0f), "chatFont.fnt");
	m_internalLayer->addChild(rightsText);
	rightsText->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 130.0f + 75.0f));
	rightsText->setScale(0.8f);

	m_controlTouchID = -1;
	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);

	CCArray* buttons = CCArray::create();

	CCMenuItemSpriteExtra* cancelBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Cancel"), nullptr, this, menu_selector(ShareLevelLayer::onClose));
	m_buttonMenu->addChild(cancelBtn);
	buttons->addObject(cancelBtn);

	CCMenuItemSpriteExtra* shareBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Share Level"), nullptr, this, menu_selector(ShareLevelLayer::onShare));
	m_buttonMenu->addChild(shareBtn);
	buttons->addObject(shareBtn);

	GameToolbox::alignItemsHorisontally(buttons, 15.0f, m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 130.0f + 25.0f)));

	CCSprite* settingsSpr = CCSprite::createWithSpriteFrameName("GJ_optionsBtn02_001.png");
	settingsSpr->setScale(0.8f);
	CCMenuItemSpriteExtra* settingsBtn = CCMenuItemSpriteExtra::create(settingsSpr, nullptr, this, menu_selector(ShareLevelLayer::onSettings));
	settingsBtn->setSizeMult(2.0f);
	m_buttonMenu->addChild(settingsBtn);
	settingsBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f + 210.0f - 26.0f, winSize.height * 0.5f + 130.0f - 26.0f)));

	return true;
}

// 0x2669a0
void ShareLevelLayer::onClose(CCObject* sender)
{
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

// 0x2669f0
void ShareLevelLayer::keyBackClicked()
{
	onClose(nullptr);
}

// 0x2686b0
void ShareLevelLayer::onShare(CCObject* sender)
{
	UploadPopup::create(m_level)->show();
	onClose(nullptr);
}

// 0x269850
void ShareLevelLayer::onSettings(CCObject* sender)
{
	ShareLevelSettingsLayer::create(m_level)->show();
}
