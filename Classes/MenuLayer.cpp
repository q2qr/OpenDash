// Partially decompiled by ProjectReversio: https://github.com/ProjectReversio/GeometryDash/blob/master/GeometryDash/Classes/MenuLayer.cpp
#include "MenuLayer.h"

#include "AppDelegate.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "MenuGameLayer.h"

// main button layers
#include "LevelSelectLayer.h"
#include "GJGarageLayer.h"
#include "CreatorLayer.h"
#include "AchievementsLayer.h"
#include "StatsLayer.h"

#include "PlatformToolbox.h"
#include "GameManager.h"
#include "GameStatsManager.h"
#include "GameToolbox.h"
#include "GameLevelManager.h"
#include "OptionsLayer.h"
#include "GJMoreGamesLayer.h"
#include "VideoOptionsLayer.h"
#include "EveryplayToolbox.h"
#include "PromoInterstitial.h"
#include "GJAccountManager.h"
#include "ProfilePage.h"
USING_NS_CC;

CCScene* MenuLayer::scene(bool openOptions){
    CCScene *scene = CCScene::create();
    scene->setObjType(CCObjectType::MenuLayer); // 2.011
    AppDelegate::get()->setScenePointer(scene);

    MenuLayer* layer = MenuLayer::node();
    scene->addChild(layer);

    // reloadAllStep5 / LoadingLayer::loadingFinished pass true: reopen the options (video options) after a reload
    if (openOptions)
        layer->runAction(CCSequence::create(CCDelayTime::create(0.0f), CCCallFunc::create(layer, callfunc_selector(MenuLayer::onOptionsInstant)), NULL));
    return scene;
}


void MenuLayer::onMoreGames(CCObject* sender)
{
    PlatformToolbox::logEvent("MoreGames");
	GameManager::sharedState()->reportAchievementWithID("geometry.ach.moreGames", 100, false);
	GJMoreGamesLayer* moreGamesLayer = GJMoreGamesLayer::create();
	this->addChild(moreGamesLayer, 100);
	moreGamesLayer->showLayer(false);
}

void MenuLayer::onPlay(CCObject* sender)
{
    this->willClose();
	GameManager::sharedState()->setLastScene(LastGameScene::unk8);
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, LevelSelectLayer::scene(0)));
}

void MenuLayer::onGarage(CCObject* sender)
{
    this->willClose();
	GameManager::sharedState()->setClickedGarage(true);
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, GJGarageLayer::scene()));
}

void MenuLayer::onCreator(CCObject* sender)
{
    this->willClose();
	GameManager::sharedState()->setClickedEditor(true);
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, CreatorLayer::scene()));
}

void MenuLayer::onAchievements(CCObject* sender)
{
	AchievementsLayer* layer = AchievementsLayer::create();
	this->addChild(layer, 100);
	layer->showLayer(false);
}

void MenuLayer::openOptions(bool videoOptions)
{
	OptionsLayer* layer = OptionsLayer::create();
	this->addChild(layer, 100);
	layer->showLayer(videoOptions);
	if (videoOptions)
		layer->addChild(VideoOptionsLayer::create(), 100);
}

void MenuLayer::onOptionsInstant()
{
	openOptions(true);
}

void MenuLayer::onOptions(CCObject* sender)
{
	openOptions(false);
}

void MenuLayer::onStats(CCObject* sender)
{
	StatsLayer* layer = StatsLayer::create();
	this->addChild(layer, 100);
	layer->showLayer(false);
}

void MenuLayer::onRobTop(CCObject* sender)
{
	CCApplication::sharedApplication()->openURL("http://www.robtopgames.com");
}

void MenuLayer::onFacebook(CCObject* sender)
{
	GameManager::sharedState()->likeFacebook();
    
}

void MenuLayer::onYouTube(CCObject* sender)
{
	GameManager::sharedState()->subYouTube();
}

void MenuLayer::onTwitter(CCObject* sender)
{
	GameManager::sharedState()->followTwitter();
}

void MenuLayer::onTrailer(CCObject* sender)
{
    PlatformToolbox::logEvent("gjl_trailer");
    if (GameToolbox::doWeHaveInternet()) {
		CCApplication::sharedApplication()->openURL("https://www.youtube.com/watch?v=k90y6PIzIaE");
    }
}

void MenuLayer::onGameCenter(CCObject* sender)
{
	if (GameManager::sharedState()->getGameVariable("0034"))
	{
		GameManager::sharedState()->syncPlatformAchievements();
		PlatformToolbox::showAchievements();
	}
	else
	{
		showGCQuestion();
	}
}

void MenuLayer::onFullVersion(CCObject* sender)
{
	PlatformToolbox::logEvent("gjl_full");
	PromoInterstitial::create()->show();
}

void MenuLayer::showGCQuestion()
{
	FLAlertLayer* alert = FLAlertLayer::create(this, "Game Center",
		"Do you want to <cg>enable</c>\n<cy>Game Center</c>? You can change this anytime in the options menu."
		, "NO", "YES", 300.0f);
	alert->setTag(1);
	alert->setTargetScene(AppDelegate::get()->getScenePointer());
	alert->show();
}

void MenuLayer::onGooglePlayGames(CCObject* sender)
{
	if (!PlatformToolbox::isSignedInGooglePlay())
	{
		PlatformToolbox::signInGooglePlay();
		return;
	}
	GameManager::sharedState()->syncPlatformAchievements();
	PlatformToolbox::showAchievements();
}

void MenuLayer::willClose()
{
	if (GooglePlayManager::sharedState()->getDelegate() == this)
		GooglePlayManager::sharedState()->setDelegate(NULL);
	GameManager::sharedState()->setMainMenuActive(false);
}

MenuLayer::~MenuLayer()
{
	GameManager::sharedState()->setMenulayer(NULL); // 2.011
	willClose();
}

// 2.011 @0x2157b0
void MenuLayer::updateUserProfileButton()
{
	bool loggedIn = GJAccountManager::sharedState()->getAccountID() > 0;
	m_profileButton->setVisible(loggedIn);
	m_profileLabel->setVisible(loggedIn);
	if (m_viewProfileInfo)
		m_viewProfileInfo->setVisible(loggedIn);
	if (loggedIn) {
		m_profileLabel->setString(GJAccountManager::sharedState()->getAccountUserName().c_str());
		m_profileLabel->limitLabelWidth(70.0f, 0.7f, 0.0f);
	}
}

// 2.011 @0x215420
void MenuLayer::onMyProfile(CCObject* sender)
{
	if (GJAccountManager::sharedState()->getAccountID() <= 0)
		return;
	GameManager::sharedState()->setGameVariable("0048", true);
	ProfilePage::create(GJAccountManager::sharedState()->getAccountID(), true)->show();
}

// 2.011 @0x215500
void MenuLayer::onNewgrounds(CCObject* sender)
{
	FLAlertLayer* alert = FLAlertLayer::create(this, "Newgrounds", "Visit Newgrounds to find awesome music?", "Cancel", "Open", 300.0f);
	alert->setTag(3);
	alert->show();
}

bool MenuLayer::init() {
    if (!CCLayer::init())
        return false;

	CCDirector::sharedDirector()->getTouchDispatcher()->setTargetPrio(-500);

	GameManager::sharedState()->fadeInMusic("menuLoop.mp3");
	GameManager::sharedState()->setMainMenuActive(true);
	GameManager::sharedState()->setLastScene(LastGameScene::unk0);
	this->setKeypadEnabled(true);
	this->setKeyboardEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

    MenuGameLayer* MGL = MenuGameLayer::create();
    this->addChild(MGL);

    // creates the logo
    CCSprite* logo = CCSprite::createWithSpriteFrameName("GJ_logo_001.png");
    this->addChild(logo, 2);
	logo->setPosition(CCPoint(winSize.width * 0.5f, CCDirector::sharedDirector()->getScreenTop() - 50.0f));

    CCMenu* mainMenu = CCMenu::create();

    // creates the play buttton
    CCSprite* playButton = CCSprite::createWithSpriteFrameName("GJ_playBtn_001.png");
    CCMenuItemSpriteExtra* playExtra = CCMenuItemSpriteExtra::create(playButton, NULL, this, menu_selector(MenuLayer::onPlay));
    mainMenu->addChild(playExtra);
    this->addChild(mainMenu);
    mainMenu->setPosition(CCPoint(winSize.width * 0.5f, (winSize.height * 0.5f) + 10.0f));

    // creates the garage button
    CCSprite* garageButton = CCSprite::createWithSpriteFrameName("GJ_garageBtn_001.png");
    CCMenuItemSpriteExtra* garageExtra = CCMenuItemSpriteExtra::create(garageButton, NULL, this, menu_selector(MenuLayer::onGarage));
    mainMenu->addChild(garageExtra);
    garageExtra->setPosition(playExtra->getPosition() + CCPoint(-110.0f, 0.0f));

	if (!GameManager::sharedState()->getClickedGarage())
    {
        CCSprite* chrSel = CCSprite::createWithSpriteFrameName("GJ_chrSel_001.png");
        this->addChild(chrSel);
        chrSel->setPosition(mainMenu->convertToWorldSpace(garageExtra->getPosition()) + CCPoint(-50.0f, -50.0f));
    }

    // creates the creator button
    CCSprite* creatorButton = CCSprite::createWithSpriteFrameName("GJ_creatorBtn_001.png");
    CCMenuItemSpriteExtra* creatorExtra = CCMenuItemSpriteExtra::create(creatorButton, NULL, this, menu_selector(MenuLayer::onCreator));
    mainMenu->addChild(creatorExtra);
    creatorExtra->setPosition(playExtra->getPosition() + CCPoint(110.0f, 0.0f));

	if (!GameManager::sharedState()->getClickedEditor())
    {
        CCSprite* lvlEdit = CCSprite::createWithSpriteFrameName("GJ_lvlEdit_001.png");
        this->addChild(lvlEdit);
        lvlEdit->setPosition(mainMenu->convertToWorldSpace(creatorExtra->getPosition()) + CCPoint(50.0f, -50.0f));
    }

	float buttonMenuY = CCDirector::sharedDirector()->getScreenBottom() + 45.0f;

    CCMenu* bottomMenu = CCMenu::create();
    this->addChild(bottomMenu);

	// 2.011: the bottom buttons shrink when the Everyplay button is added too
	bool everyplay = EveryplayToolbox::isEveryplaySupported();
	float bottomScale = 1.0f;
	float bottomPadding = 5.0f;
	if (everyplay) {
		bottomScale = 0.82f;
		bottomPadding = 3.0f;
	}

	// the binary always adds the Google Play button here (no platform check)
	GooglePlayManager::sharedState()->setDelegate(this);
	m_platformSpr = CCSprite::createWithSpriteFrameName("GJ_gpBtn_001.png");
	m_platformSpr->setScale(bottomScale);
	CCMenuItemSpriteExtra* gplusExtra = CCMenuItemSpriteExtra::create(m_platformSpr, NULL, this, menu_selector(MenuLayer::onGooglePlayGames));
	bottomMenu->addChild(gplusExtra);
	this->googlePlaySignedIn();

    CCSprite* achievementsButton = CCSprite::createWithSpriteFrameName("GJ_achBtn_001.png");
    achievementsButton->setScale(bottomScale);
    CCMenuItemSpriteExtra* achievementsExtra = CCMenuItemSpriteExtra::create(achievementsButton, NULL, this, menu_selector(MenuLayer::onAchievements));
    bottomMenu->addChild(achievementsExtra);

    CCSprite* optionsButton = CCSprite::createWithSpriteFrameName("GJ_optionsBtn_001.png");
    optionsButton->setScale(bottomScale);
    CCMenuItemSpriteExtra* optionsExtra = CCMenuItemSpriteExtra::create(optionsButton, NULL, this, menu_selector(MenuLayer::onOptions));
    bottomMenu->addChild(optionsExtra);

    CCSprite* statsButton = CCSprite::createWithSpriteFrameName("GJ_statsBtn_001.png");
    statsButton->setScale(bottomScale);
    CCMenuItemSpriteExtra* statsExtra = CCMenuItemSpriteExtra::create(statsButton, NULL, this, menu_selector(MenuLayer::onStats));
    bottomMenu->addChild(statsExtra);

	if (everyplay) {
		CCSprite* everyplayButton = CCSprite::createWithSpriteFrameName("GJ_everyplayBtn_001.png");
		everyplayButton->setScale(bottomScale);
		bottomMenu->addChild(CCMenuItemSpriteExtra::create(everyplayButton, NULL, this, menu_selector(MenuLayer::onEveryplay)));
	}

	// 2.011
	CCSprite* ngButton = CCSprite::createWithSpriteFrameName("GJ_ngBtn_001.png");
	ngButton->setScale(bottomScale);
	bottomMenu->addChild(CCMenuItemSpriteExtra::create(ngButton, NULL, this, menu_selector(MenuLayer::onNewgrounds)));

	bottomMenu->setPosition(ccp(winSize.width * 0.5f, buttonMenuY));
    bottomMenu->alignItemsHorizontallyWithPadding(bottomPadding);

	float robtopLogoPos = CCDirector::sharedDirector()->getScreenBottom() + 30.0f;

    CCSprite* robtopLogo = CCSprite::createWithSpriteFrameName("robtoplogo_small.png");
    robtopLogo->setScale(0.8f);
    CCMenuItemSpriteExtra* robtopExtra = CCMenuItemSpriteExtra::create(robtopLogo, NULL, this, menu_selector(MenuLayer::onRobTop));
    robtopExtra->setSizeMult(1.5f);

    CCMenu* socialsMenu = CCMenu::create(robtopExtra, NULL);
    this->addChild(socialsMenu, 2);
	socialsMenu->setPosition(CCPoint(CCDirector::sharedDirector()->getScreenLeft() + 50.0f, robtopLogoPos - 6.0f));

    CCSprite* facebookIcon = CCSprite::createWithSpriteFrameName("gj_fbIcon_001.png");
    facebookIcon->setScale(0.8f);
    CCMenuItemSpriteExtra* facebookExtra = CCMenuItemSpriteExtra::create(facebookIcon, NULL, this, menu_selector(MenuLayer::onFacebook));
    facebookExtra->setSizeMult(1.5f);
    socialsMenu->addChild(facebookExtra);

    CCSprite* twitterIcon = CCSprite::createWithSpriteFrameName("gj_twIcon_001.png");
    twitterIcon->setScale(0.8f);
    CCMenuItemSpriteExtra* twitterExtra = CCMenuItemSpriteExtra::create(twitterIcon, NULL, this, menu_selector(MenuLayer::onTwitter));
    twitterExtra->setSizeMult(1.5f);
    socialsMenu->addChild(twitterExtra);

    CCSprite* youtubeIcon = CCSprite::createWithSpriteFrameName("gj_ytIcon_001.png");
    youtubeIcon->setScale(0.8f);
    CCMenuItemSpriteExtra* youtubeExtra = CCMenuItemSpriteExtra::create(youtubeIcon, NULL, this, menu_selector(MenuLayer::onYouTube));
    youtubeExtra->setSizeMult(1.5f);
    socialsMenu->addChild(youtubeExtra);

	facebookExtra->setPosition(socialsMenu->convertToNodeSpace(ccp(CCDirector::sharedDirector()->getScreenLeft() + 22.0f, robtopLogoPos + 25.0f)));
    twitterExtra->setPosition(facebookExtra->getPosition() + ccp(30.0f, 0.0f));
    youtubeExtra->setPosition(twitterExtra->getPosition() + ccp(30.0f, 0.0f));

    CCSprite* moreGamesButton = CCSprite::createWithSpriteFrameName("GJ_moreGamesBtn_001.png");
    moreGamesButton->setScale(0.9f); // 2.011
	CCMenuItemSpriteExtra* moreGamesExtra = CCMenuItemSpriteExtra::create(moreGamesButton, NULL, this, menu_selector(MenuLayer::onMoreGames));

    CCMenu* extraMenu = CCMenu::create(moreGamesExtra, NULL);
    this->addChild(extraMenu, 2);

	extraMenu->setPosition(ccp(CCDirector::sharedDirector()->getScreenRight() - 43.0f, buttonMenuY));

	GameManager::sharedState()->setFirstSetup(false);

	if (PlatformToolbox::isControllerConnected()) {
		CCPoint pos;

		CCSprite* startBtn = CCSprite::createWithSpriteFrameName("controllerBtn_Start_001.png");
		this->addChild(startBtn);
		pos = this->convertToNodeSpace(mainMenu->convertToWorldSpace(playExtra->getPosition()));
		startBtn->setPosition(pos + ccp(0.0f, -66.0f));

		CCSprite* yBtn = CCSprite::createWithSpriteFrameName("controllerBtn_Y_001.png");
		this->addChild(yBtn);
		pos = this->convertToNodeSpace(creatorExtra->getParent()->convertToWorldSpace(creatorExtra->getPosition()));
		yBtn->setPosition(pos + ccp(0.0f, -45.0f));
		yBtn->setScale(0.8f);

		CCSprite* xBtn = CCSprite::createWithSpriteFrameName("controllerBtn_X_001.png");
		this->addChild(xBtn);
		pos = this->convertToNodeSpace(garageExtra->getParent()->convertToWorldSpace(garageExtra->getPosition()));
		xBtn->setPosition(pos + ccp(0.0f, -45.0f));
		xBtn->setScale(0.8f);

		CCSprite* downBtn = CCSprite::createWithSpriteFrameName("controllerBtn_DPad_Down_001.png");
		this->addChild(downBtn);
		pos = this->convertToNodeSpace(optionsExtra->getParent()->convertToWorldSpace(optionsExtra->getPosition()));
		downBtn->setPosition(pos + ccp(0.0f, -34.0f));
		downBtn->setScale(0.5f);

		if (!GameManager::sharedState()->getGameVariable("0028")) {
			// 2.011: moved up when the profile button is shown
			float profileOffset = GJAccountManager::sharedState()->getAccountID() > 0 ? 15.0f : 0.0f;
			CCSprite* thumbBtn = CCSprite::createWithSpriteFrameName("controllerBtn_LThumb_001.png");
			this->addChild(thumbBtn);
			thumbBtn->setPosition(ccp(CCDirector::sharedDirector()->getScreenLeft() + 25.0f, winSize.height * 0.5f + 15.0f + 10.0f + profileOffset));

			CCSprite* aBtn = CCSprite::createWithSpriteFrameName("controllerBtn_A_001.png");
			this->addChild(aBtn);
			aBtn->setPosition(thumbBtn->getPosition() + ccp(0.0f, -30.0f));

			CCLabelBMFont* mouseLabel = CCLabelBMFont::create("Mouse", "goldFont.fnt");
			mouseLabel->setScale(0.5f);
			this->addChild(mouseLabel);
			mouseLabel->setAnchorPoint(ccp(0.0f, 0.6f));
			mouseLabel->setPosition(thumbBtn->getPosition() + ccp(16.0f, 1.0f));

			CCLabelBMFont* clickLabel = CCLabelBMFont::create("Click", "goldFont.fnt");
			clickLabel->setScale(0.5f);
			this->addChild(clickLabel);
			clickLabel->setAnchorPoint(ccp(0.0f, 0.6f));
			clickLabel->setPosition(aBtn->getPosition() + ccp(16.0f, 1.0f));
		}
	}

	// 2.011: account profile button
	CCPoint profilePos = ccp(45.0f, 105.0f);
	m_profileButton = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_profileButton_001.png"), NULL, this, menu_selector(MenuLayer::onMyProfile));
	mainMenu->addChild(m_profileButton, 2);
	m_profileButton->setPosition(mainMenu->convertToNodeSpace(profilePos));

	m_profileLabel = CCLabelBMFont::create(" ", "goldFont.fnt");
	this->addChild(m_profileLabel, 2);
	m_profileLabel->setPosition(profilePos + ccp(2.0f, 36.0f));
	m_profileLabel->limitLabelWidth(70.0f, 0.7f, 0.0f);

	if (!GameManager::sharedState()->getGameVariable("0048") && GameManager::sharedState()->getClickedGarage()) {
		m_viewProfileInfo = CCSprite::createWithSpriteFrameName("GJ_viewProfileTxt_001.png");
		this->addChild(m_viewProfileInfo, 2);
		m_viewProfileInfo->setPosition(profilePos + ccp(76.0f, -1.0f));
	}

	this->updateUserProfileButton();
	GameManager::sharedState()->setMenulayer(this);
    return true;
}

void MenuLayer::endGame()
{
	CCDirector::sharedDirector()->end();
}

void MenuLayer::syncPlatformAchievements(float dt) {
	CCNode::unschedule(schedule_selector(MenuLayer::syncPlatformAchievements));
	GameManager::sharedState()->syncPlatformAchievements();
}

void MenuLayer::tryShowAd(float dt)
{
	if (EveryplayToolbox::isRecording())
		return;
	if (GameManager::sharedState()->showInterstitial())
		CCNode::unschedule(schedule_selector(MenuLayer::tryShowAd));
}

void MenuLayer::googlePlaySignedIn()
{
	if (!m_platformSpr)
		return;

	if (!PlatformToolbox::isSignedInGooglePlay()) {
		m_platformSpr->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("GJ_gpBtn_001.png"));
	}
	else {
		m_platformSpr->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("GJ_gpgBtn_001.png"));
		CCDirector::sharedDirector()->getScheduler()->scheduleSelector(schedule_selector(MenuLayer::syncPlatformAchievements), this, 0.0f, kCCRepeatForever, 0.0f, false);
	}
}

void MenuLayer::FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked)
{
	if (!button2Clicked)
		return;

	switch (layer->getTag()) {
	case 0:
		AppDelegate::get()->trySaveGame();
		AppDelegate::get()->showLoadingCircle(false, true, true);
		CCDirector::sharedDirector()->getActionManager()->addAction(
			CCSequence::create(CCDelayTime::create(0.5f), CCCallFunc::create(this, callfunc_selector(MenuLayer::endGame)), nullptr),
			this, false);
		break;
	case 1:
		GameManager::sharedState()->setGameVariable("0034", true);
		PlatformToolbox::activateGameCenter();
		if (PlatformToolbox::isLocalPlayerAuthenticated())
			onGameCenter(nullptr);
		break;
	case 2: {
		std::string url = CCString::createWithFormat("http://www.robtopgames.com/download/gj%i", 0)->getCString();
		CCApplication::sharedApplication()->openURL(url.c_str());
		break;
	}
	case 3: // 2.011
		CCApplication::sharedApplication()->openURL("http://www.newgrounds.com/audio");
		break;
	}
}

void MenuLayer::keyDown(enumKeyCodes key)
{
	// controller buttons 0x3eb-0x3ed / 0x3f4 match the controllerBtn_Y / X / Start / DPad_Down hints init() shows
	switch (key) {
	case 0xd: // Enter
	case 0x20: // Space
	case 0x3ed:
		onPlay(NULL);
		break;
	case 0x3eb:
		onCreator(NULL);
		break;
	case 0x3ec:
		onGarage(NULL);
		break;
	case 0x3f4:
		onOptions(NULL);
		break;
	default:
		CCLayer::keyDown(key);
		break;
	}
}

void MenuLayer::onQuit(CCObject* sender)
{
	FLAlertLayer* alert = FLAlertLayer::create(this, "Quit Game", "Are you sure you want to <cr>Quit</c>?", "Cancel", "Yes", 300.0f);
	alert->setTag(0);
	alert->show();
}

void MenuLayer::keyBackClicked()
{
	onQuit(NULL);
}

void MenuLayer::showPirateMessage()
{
	FLAlertLayer* alert = FLAlertLayer::create(this, "Pirate detected!",
		"<cy>Online features</c> have been <cr>disabled</c>. Please consider purchasing the <cg>full version</c> as it really help us to continue developing <cl>Geometry Dash</c>!"
		, "OK :(", "Get Full", 300.0f);
	alert->setTag(2);
	alert->setTargetScene(AppDelegate::get()->getScenePointer());
	alert->show();
}

void MenuLayer::onEveryplay(CCObject* sender)
{
	EveryplayToolbox::showEveryplay();
}