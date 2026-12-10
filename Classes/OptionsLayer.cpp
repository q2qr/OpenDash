#include "OptionsLayer.h"
#include "TutorialLayer.h"
#include "SupportLayer.h"
#include "MoreOptionsLayer.h"
#include "VideoOptionsLayer.h"
#include "SongsLayer.h"
#include "AccountLayer.h"
#include "PlatformToolbox.h"
#include "EveryplayToolbox.h"
#include "FMODAudioEngine.h"
#include "GameManager.h"
#include "ButtonSprite.h"
#include "Slider.h"
#include "GameStatsManager.h"
#include "SecretLayer.h"
USING_NS_CC;

// 0x2a0680: only chains to GJDropDownLayer
OptionsLayer::~OptionsLayer()
{
}

OptionsLayer* OptionsLayer::create()
{
	OptionsLayer* pRet = new OptionsLayer();
	pRet->m_optionsMenu = NULL;
	pRet->m_recordToggle = NULL;
	pRet->m_layerToOpen = 0;
	pRet->m_recordSetupPending = false;
	if (pRet->init("Settings"))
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
	switch (m_layerToOpen)
	{
	case 1: layer = SongsLayer::create(); break;
	case 2: layer = SupportLayer::create(); break;
	case 3: layer = AccountLayer::create(); break;
	default: break;
	}

	if (layer)
	{
		this->getParent()->addChild(layer, 100);
		layer->showLayer(false);
	}

	GJDropDownLayer::layerHidden();
}

CCMenuItemToggler* OptionsLayer::createToggleButton(std::string text, SEL_MenuHandler callback, bool toggled, CCMenu* menu, CCPoint position)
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

	return toggler;
}

void OptionsLayer::customSetup()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_optionsMenu = CCMenu::create();
	CCPoint menuCenter = ccp(winSize.width * 0.5f, winSize.height * 0.5f + 80.0f);
	CCPoint base = m_optionsMenu->convertToNodeSpace(menuCenter);

	CCMenuItemSpriteExtra* accountBtn = CCMenuItemSpriteExtra::create(
		ButtonSprite::create("Account", 130, 0, 1.0f, true), NULL, this, menu_selector(OptionsLayer::onAccount));
	m_optionsMenu->addChild(accountBtn);

	CCMenuItemSpriteExtra* howToPlayBtn = CCMenuItemSpriteExtra::create(
		ButtonSprite::create("How to play", 130, 0, 1.0f, true), NULL, this, menu_selector(OptionsLayer::onHelp));
	m_optionsMenu->addChild(howToPlayBtn);

	CCMenuItemSpriteExtra* optionsBtn = CCMenuItemSpriteExtra::create(
		ButtonSprite::create("Options", 110, 0, 1.0f, true), NULL, this, menu_selector(OptionsLayer::onOptions));
	m_optionsMenu->addChild(optionsBtn);

	CCMenuItemSpriteExtra* rateBtn = CCMenuItemSpriteExtra::create(
		ButtonSprite::create("Rate", 78, 0, 1.0f, true), NULL, this, menu_selector(OptionsLayer::onRate));
	m_optionsMenu->addChild(rateBtn);

	CCMenuItemSpriteExtra* songsBtn = CCMenuItemSpriteExtra::create(
		ButtonSprite::create("Songs", 78, 0, 1.0f, true), NULL, this, menu_selector(OptionsLayer::onSoundtracks));
	m_optionsMenu->addChild(songsBtn);

	CCMenuItemSpriteExtra* helpBtn = CCMenuItemSpriteExtra::create(
		ButtonSprite::create("Help", 78, 0, 1.0f, true), NULL, this, menu_selector(OptionsLayer::onSupport));
	m_optionsMenu->addChild(helpBtn);

	accountBtn->setPosition(base + ccp(-79.0f, 0.0f));
	howToPlayBtn->setPosition(base + ccp(79.0f, 0.0f));
	optionsBtn->setPosition(base + ccp(-89.0f, -80.0f));
	rateBtn->setPosition(base + ccp(-105.0f, -40.0f));
	songsBtn->setPosition(base + ccp(0.0f, -40.0f));
	helpBtn->setPosition(base + ccp(105.0f, -40.0f));

	m_internalLayer->addChild(m_optionsMenu, 1);

	CCMenu* toggleMenu = CCMenu::create();

	m_recordToggle = createToggleButton("Record Replays", menu_selector(OptionsLayer::onRecordReplays),
		!GM->getRecordGameplay(), toggleMenu, menuCenter + ccp(9.0f, -80.0f));
	// onRecordReplays / tryEnableRecord flip it themselves
	m_recordToggle->setDontToggle(true);

	// 2.011: the vault lock, opens at 10 user coins
	bool vaultUnlocked = GameStatsManager::sharedState()->getStat("12") > 9;
	CCSprite* lockSprite = CCSprite::createWithSpriteFrameName(vaultUnlocked ? "GJ_lock_001.png" : "GJ_lockGray_001.png");
	CCMenuItemSpriteExtra* vaultBtn = CCMenuItemSpriteExtra::create(lockSprite, NULL, this, menu_selector(OptionsLayer::onSecretVault));
	toggleMenu->addChild(vaultBtn);
	vaultBtn->setPosition(toggleMenu->convertToNodeSpace(ccp(winSize.width - 20.0f, winSize.height - 18.0f)));
	if (!vaultUnlocked) {
		CCPoint pos(lockSprite->getContentSize().width * 0.5f, lockSprite->getContentSize().height * 0.5f - 21.0f);
		CCSprite* coinIcon = CCSprite::createWithSpriteFrameName("GJ_coinsIcon2_001.png");
		lockSprite->addChild(coinIcon);
		coinIcon->setPosition(pos + ccp(7.5f, 0.0f));
		coinIcon->setScale(0.5f);
		CCLabelBMFont* countLabel = CCLabelBMFont::create("10", "bigFont.fnt");
		lockSprite->addChild(countLabel);
		countLabel->setPosition(pos + ccp(-7.5f, 0.0f));
		countLabel->setScale(0.4f);
	}
	vaultBtn->setSizeMult(1.5f);

	CCLabelBMFont* musicLabel = CCLabelBMFont::create("Music", "bigFont.fnt");
	m_internalLayer->addChild(musicLabel);
	musicLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 34.0f));
	musicLabel->setScale(0.6f);

	m_musicSlider = Slider::create(this, menu_selector(OptionsLayer::musicSliderChanged));
	m_musicSlider->setBarVisibility(true);
	m_internalLayer->addChild(m_musicSlider);
	m_musicSlider->setPosition(musicLabel->getPosition() + ccp(0.0f, -20.0f));
	m_musicSlider->setTag(0);
	m_musicSlider->setValue(FMODAudioEngine::sharedEngine()->getBackgroundMusicVolume());

	CCLabelBMFont* sfxLabel = CCLabelBMFont::create("SFX", "bigFont.fnt");
	m_internalLayer->addChild(sfxLabel);
	sfxLabel->setPosition(musicLabel->getPosition() + ccp(0.0f, -40.0f));
	sfxLabel->setScale(0.6f);

	m_sfxSlider = Slider::create(this, menu_selector(OptionsLayer::sfxSliderChanged));
	m_sfxSlider->setBarVisibility(true);
	m_internalLayer->addChild(m_sfxSlider);
	m_sfxSlider->setPosition(sfxLabel->getPosition() + ccp(0.0f, -20.0f));
	m_sfxSlider->setTag(1);
	m_sfxSlider->setValue(FMODAudioEngine::sharedEngine()->getEffectsVolume());

	m_internalLayer->addChild(toggleMenu);
}

void OptionsLayer::exitLayer()
{
	GJDropDownLayer::exitLayer(NULL);
}

// 0x2a0cd0
void OptionsLayer::musicSliderChanged(CCObject* sender)
{
	float value = static_cast<SliderThumb*>(sender)->getValue();
	if (value < 0.03f)
		value = 0.0f;

	float oldVolume = FMODAudioEngine::sharedEngine()->getBackgroundMusicVolume();
	FMODAudioEngine::sharedEngine()->setBackgroundMusicVolume(value);

	// music was off: start the menu loop again
	if (oldVolume <= 0.0f && value > 0.0f)
		FMODAudioEngine::sharedEngine()->playBackgroundMusic("menuLoop.mp3", true, false);
}

// 0x2a0610
void OptionsLayer::sfxSliderChanged(CCObject* sender)
{
	float value = static_cast<SliderThumb*>(sender)->getValue();
	if (value < 0.03f)
		value = 0.0f;
	FMODAudioEngine::sharedEngine()->setEffectsVolume(value);
}

void OptionsLayer::onAccount(CCObject* sender)
{
	m_layerToOpen = 3;
	this->exitLayer();
}

void OptionsLayer::onOptions(CCObject* sender)
{
	MoreOptionsLayer::create()->show();
}

void OptionsLayer::onVideo(CCObject* sender)
{
	VideoOptionsLayer::create()->show();
}

// 2.011
void OptionsLayer::onSecretVault(CCObject* sender)
{
	if (GameStatsManager::sharedState()->getStat("12") > 9) {
		CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, SecretLayer::scene()));
		return;
	}

	std::string text = "zzz";
	switch ((unsigned int)(int)roundf(CCRANDOM_0_1() * 10.0f)) {
	case 0: text = "Go away!"; break;
	case 1: text = "No!"; break;
	case 2: text = "It's a secret..."; break;
	case 3: text = "Stop it!"; break;
	case 4: text = "Not allowed!"; break;
	case 5: text = "Why u click?"; break;
	case 6: text = "Nothing to see here..."; break;
	case 7: text = "Don't touch!"; break;
	case 8: text = "Just, stop."; break;
	case 9: text = "No one seems to be home."; break;
	case 10: text = "zzzZZZ..."; break;
	}
	FLAlertLayer::create(NULL, "The Guard", text, "OK", NULL)->show();
}

void OptionsLayer::onSupport(CCObject* sender)

{
	m_layerToOpen = 2;
	this->exitLayer();
}

void OptionsLayer::onSoundtracks(CCObject* sender)
{
	m_layerToOpen = 1;
	this->exitLayer();
}

void OptionsLayer::onHelp(CCObject* sender)
{
	TutorialLayer::create()->show();
}

void OptionsLayer::onRate(CCObject* sender)
{
	GM->rateGame();
}

void OptionsLayer::onProgressBar(CCObject* sender)
{
	GM->setShowProgressBar(!GM->getShowProgressBar());
}

// 0x2a0ab0: Everyplay is set up once, a second before the setting is flipped
void OptionsLayer::onRecordReplays(CCObject* sender)
{
	if (m_recordSetupPending)
		return;

	if (GM->getDidSetupEveryplay()) {
		this->tryEnableRecord();
		return;
	}

	EveryplayToolbox::firstSetup();
	GM->setDidSetupEveryplay(true);
	m_recordSetupPending = true;
	CCCallFunc* tryEnable = CCCallFunc::create(this, callfunc_selector(OptionsLayer::tryEnableRecord));
	this->runAction(CCSequence::create(CCDelayTime::create(1.0f), tryEnable, NULL));
}

// 0x2a0990
void OptionsLayer::tryEnableRecord()
{
	m_recordSetupPending = false;

	if (!EveryplayToolbox::isRecordingSupported()) {
		FLAlertLayer::create(NULL, "Unavailable", "Gameplay recording is not supported on this device.", "OK", NULL, 300.0f)->show();
		return;
	}

	GM->setRecordGameplay(!GM->getRecordGameplay());
	if (!GM->getRecordGameplay())
		EveryplayToolbox::stopRecording();
	m_recordToggle->toggle(!m_recordToggle->getIsActive());
}
