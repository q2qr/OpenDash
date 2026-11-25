#include "OptionsLayer.h"
#include "TutorialLayer.h"
#include "SupportLayer.h"
#include "SongsLayer.h"
#include "PlatformToolbox.h"
#include "GameManager.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemToggler.h"
#include "AppDelegate.h"
USING_NS_CC;

OptionsLayer::~OptionsLayer()
{
	if (GooglePlayManager::sharedState()->getDelegate2() == this)
		GooglePlayManager::sharedState()->setDelegate2(NULL);
}

OptionsLayer* OptionsLayer::create()
{
	OptionsLayer* pRet = new OptionsLayer();
	pRet->m_optionsMenu = NULL;
	pRet->m_gpSignIn = NULL;
	pRet->m_gpSignOut = NULL;
	pRet->m_openSupport = false;
	pRet->m_openSongs = false;
	if (pRet->init("Options"))
	{
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return NULL;
}

void OptionsLayer::FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked)
{
}

void OptionsLayer::layerHidden()
{
	GJDropDownLayer* layer = NULL;
	if (m_openSupport)
	{
		CCLog("Open Support");
		layer = SupportLayer::create();
	}
	else if (m_openSongs)
	{
		CCLog("Open Songs");
		layer = SongsLayer::create();
	}

	if (layer)
	{
		this->getParent()->addChild(layer, 100);
		layer->showLayer(false);
	}

	GJDropDownLayer::layerHidden();
}

void OptionsLayer::createToggleButton(std::string text, SEL_MenuHandler callback, bool toggled, CCMenu* menu, CCPoint position)
{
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

void OptionsLayer::customSetup()
{
	m_openSongs = false;
	m_openSupport = false;

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	ButtonSprite* supportSpr = ButtonSprite::create("Support", 130, 0, 1.0f, true);
	CCMenuItemSpriteExtra* supportBtn = CCMenuItemSpriteExtra::create(supportSpr, NULL, this, menu_selector(OptionsLayer::onSupport));

	ButtonSprite* helpSpr = ButtonSprite::create("How to play", 130, 0, 1.0f, true);
	CCMenuItemSpriteExtra* helpBtn = CCMenuItemSpriteExtra::create(helpSpr, NULL, this, menu_selector(OptionsLayer::onHelp));

	m_optionsMenu = CCMenu::create(supportBtn, helpBtn, NULL);
	m_optionsMenu->alignItemsHorizontallyWithPadding(10.0f);
	m_optionsMenu->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 80.0f));

	float buttonHeight = supportBtn->getContentSize().height * supportBtn->getScaleY();

	ButtonSprite* rateSpr = ButtonSprite::create("Rate", 130, 0, 1.0f, true);
	CCMenuItemSpriteExtra* rateBtn = CCMenuItemSpriteExtra::create(rateSpr, NULL, this, menu_selector(OptionsLayer::onRate));
	m_optionsMenu->addChild(rateBtn);
	rateBtn->setPosition(supportBtn->getPosition() + ccp(0.0f, -buttonHeight - 10.0f));

	ButtonSprite* songsSpr = ButtonSprite::create("Soundtracks", 130, 0, 1.0f, true);
	CCMenuItemSpriteExtra* songsBtn = CCMenuItemSpriteExtra::create(songsSpr, NULL, this, menu_selector(OptionsLayer::onSoundtracks));
	m_optionsMenu->addChild(songsBtn);
	songsBtn->setPosition(helpBtn->getPosition() + ccp(0.0f, -buttonHeight - 10.0f));

	m_internalLayer->addChild(m_optionsMenu, 1);

	CCMenu* toggleMenu = CCMenu::create();
	float leftX = winSize.width * 0.5f - 140.0f;
	float rightX = winSize.width * 0.5f + 40.0f;
	float midY = winSize.height * 0.5f;

	createToggleButton("Music", menu_selector(OptionsLayer::onMusic), !GM->getMusicEnabled(), toggleMenu, ccp(leftX, midY));
	createToggleButton("SFX", menu_selector(OptionsLayer::onFX), !GM->getFxEnabled(), toggleMenu, ccp(rightX, midY));
	createToggleButton("Auto-Checkpoints", menu_selector(OptionsLayer::onAutoCheckpoints), !GM->getAutoCheckpoints(), toggleMenu, ccp(leftX, midY - 40.0f));
	createToggleButton("Auto-Retry", menu_selector(OptionsLayer::onAutoRetry), !GM->getAutoRetryLevel(), toggleMenu, ccp(rightX, midY - 40.0f));

	// 1.3 binary calls AppDelegate::get()->getIsIOS() (vtable 0x44) once here and discards the result.
	// TODO: unclear what source construct produced this (an if with an empty body?).
	AppDelegate::get()->getIsIOS();

	if (AppDelegate::get()->getIsIOS())
		createToggleButton("GameCenter", menu_selector(OptionsLayer::onGC), !GM->getGameCenterEnabled(), toggleMenu, ccp(rightX, midY - 80.0f));

	if (!AppDelegate::get()->getIsIOS())
	{
		GooglePlayManager::sharedState()->setDelegate2(this);

		CCSprite* signInSpr = CCSprite::createWithSpriteFrameName("gplusSignIn_001.png");
		CCSprite* signOutSpr = CCSprite::createWithSpriteFrameName("gplusSignOut_001.png");
		m_gpSignIn = CCMenuItemSpriteExtra::create(signInSpr, NULL, this, menu_selector(OptionsLayer::onGPSignIn));
		m_gpSignOut = CCMenuItemSpriteExtra::create(signOutSpr, NULL, this, menu_selector(OptionsLayer::onGPSignOut));
		toggleMenu->addChild(m_gpSignIn);
		toggleMenu->addChild(m_gpSignOut);
		m_gpSignIn->setPosition(toggleMenu->convertToNodeSpace(ccp(winSize.width * 0.5f, midY - 80.0f)));
		m_gpSignOut->setPosition(m_gpSignIn->getPosition());

		this->toggleGP();
	}
	m_internalLayer->addChild(toggleMenu);
}

void OptionsLayer::exitLayer(CCObject*)
{
	GJDropDownLayer::exitLayer();
}

void OptionsLayer::toggleGP()
{
	if (PlatformToolbox::isSignedInGooglePlay())
	{
		m_gpSignIn->setVisible(false);
		m_gpSignOut->setVisible(true);
	}
	else
	{
		m_gpSignIn->setVisible(true);
		m_gpSignOut->setVisible(false);
	}
}

void OptionsLayer::googlePlaySignedIn()
{
	this->toggleGP();
}

void OptionsLayer::onGC(CCObject*)
{
	GM->setGameCenterEnabled(!GM->getGameCenterEnabled());
	if (GM->getGameCenterEnabled())
		PlatformToolbox::activateGameCenter();
}

void OptionsLayer::onGPSignIn(CCObject*)
{
	if (PlatformToolbox::isSignedInGooglePlay())
		this->toggleGP();
	else
		PlatformToolbox::signInGooglePlay();
}

void OptionsLayer::onGPSignOut(CCObject*)
{
	if (!PlatformToolbox::isSignedInGooglePlay())
	{
		this->toggleGP();
		return;
	}

	PlatformToolbox::signOutGooglePlay();
	GM->setDidSyncAchievements(false);
	m_gpSignIn->setVisible(true);
	m_gpSignOut->setVisible(false);
}

void OptionsLayer::onSupport(CCObject*)
{
	m_openSupport = true;
	m_openSongs = false;
	this->exitLayer();
}

void OptionsLayer::onSoundtracks(CCObject*)
{
	m_openSongs = true;
	m_openSupport = false;
	this->exitLayer();
}

void OptionsLayer::onHelp(CCObject*)
{
	TutorialLayer::create()->show();
}

void OptionsLayer::onRate(CCObject*)
{
	GM->rateGame();
}

void OptionsLayer::onMusic(CCObject*)
{
	GM->toggleMusic();
}

void OptionsLayer::onFX(CCObject*)
{
	GM->toggleFX();
}

void OptionsLayer::onAutoCheckpoints(CCObject*)
{
	GM->setAutoCheckpoints(!GM->getAutoCheckpoints());
}

void OptionsLayer::onAutoRetry(CCObject*)
{
	GM->setAutoRetryLevel(!GM->getAutoRetryLevel());
}

void OptionsLayer::onRecordReplays(CCObject*)
{
	GM->setRecordGameplay(!GM->getRecordGameplay());
	GM->getRecordGameplay();
}
