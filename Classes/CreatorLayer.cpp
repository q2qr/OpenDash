#include "CreatorLayer.h"
#include "AppDelegate.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "MenuLayer.h"
#include "PlatformToolbox.h"
#include "GameToolbox.h"
#include "GameLevelManager.h"
#include "GJSearchObject.h"
#include "LevelBrowserLayer.h"
#include "LevelSearchLayer.h"
#include "GameManager.h"
#include "LeaderboardsLayer.h"
USING_NS_CC;

CCScene* CreatorLayer::scene()
{
	CCScene* scene = CCScene::create();
	AppDelegate::get()->setScenePointer(scene);
	scene->addChild(CreatorLayer::create());
	return scene;
}

bool CreatorLayer::init()
{
	if (!CCLayer::init())
		return false;

	GameManager::sharedState()->setLastLevelID(-1);
	setKeypadEnabled(true);
	setKeyboardEnabled(true);

	CCDirector* director = CCDirector::sharedDirector();
	CCSize winSize = director->getWinSize();

	CCSprite* background = CCSprite::create("GJ_gradientBG.png");
	background->setAnchorPoint(ccp(0.0f, 0.0f));
	addChild(background, -2);
	background->setScaleX((winSize.width + 10.0f) / background->getTextureRect().size.width);
	background->setScaleY((winSize.height + 10.0f) / background->getTextureRect().size.height);
	background->setPosition(ccp(-5.0f, -5.0f));
	background->setColor(ccc3(0, 102, 255));

	CCMenu* menu = CCMenu::create();
	addChild(menu);

	CCMenuItemSpriteExtra* createBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_createBtn_001.png"), nullptr, this, menu_selector(CreatorLayer::onMyLevels));
	menu->addChild(createBtn);

	CCMenuItemSpriteExtra* savedBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_savedBtn_001.png"), nullptr, this, menu_selector(CreatorLayer::onSavedLevels));
	menu->addChild(savedBtn);

	CCMenuItemSpriteExtra* scoresBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_highscoreBtn_001.png"), nullptr, this, menu_selector(CreatorLayer::onLeaderboards));
	menu->addChild(scoresBtn);

	CCMenuItemSpriteExtra* featuredBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_featuredBtn_001.png"), nullptr, this, menu_selector(CreatorLayer::onFeaturedLevels));
	menu->addChild(featuredBtn);

	CCMenuItemSpriteExtra* mapPacksBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_mapPacksBtn_001.png"), nullptr, this, menu_selector(CreatorLayer::onMapPacks));
	menu->addChild(mapPacksBtn);

	CCMenuItemSpriteExtra* searchBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_searchBtn_001.png"), nullptr, this, menu_selector(CreatorLayer::onOnlineLevels));
	menu->addChild(searchBtn);

	CCPoint center = menu->convertToNodeSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f));
	createBtn->setPosition(center + ccp(-120.0f, 65.0f));
	savedBtn->setPosition(center + ccp(0.0f, 65.0f));
	scoresBtn->setPosition(center + ccp(120.0f, 65.0f));
	featuredBtn->setPosition(center + ccp(-120.0f, -65.0f));
	mapPacksBtn->setPosition(center + ccp(0.0f, -65.0f));
	searchBtn->setPosition(center + ccp(120.0f, -65.0f));

	CCSprite* sideArtBL = CCSprite::createWithSpriteFrameName("GJ_sideArt_001.png");
	sideArtBL->setAnchorPoint(ccp(0.0f, 0.0f));
	sideArtBL->setPosition(ccp(director->getScreenLeft() - 1.0f, director->getScreenBottom() - 1.0f));
	addChild(sideArtBL, 1);

	CCSprite* sideArtBR = CCSprite::createWithSpriteFrameName("GJ_sideArt_001.png");
	sideArtBR->setAnchorPoint(ccp(1.0f, 0.0f));
	sideArtBR->setPosition(ccp(director->getScreenRight() + 1.0f, director->getScreenBottom() - 1.0f));
	sideArtBR->setFlipX(true);
	addChild(sideArtBR, 1);

	CCSprite* sideArtTL = CCSprite::createWithSpriteFrameName("GJ_sideArt_001.png");
	sideArtTL->setAnchorPoint(ccp(0.0f, 1.0f));
	sideArtTL->setPosition(ccp(director->getScreenLeft() - 1.0f, director->getScreenTop() + 1.0f));
	sideArtTL->setFlipY(true);
	addChild(sideArtTL, -1);

	CCSprite* sideArtTR = CCSprite::createWithSpriteFrameName("GJ_sideArt_001.png");
	sideArtTR->setAnchorPoint(ccp(1.0f, 1.0f));
	sideArtTR->setPosition(ccp(director->getScreenRight() + 1.0f, director->getScreenTop() + 1.0f));
	sideArtTR->setFlipY(true);
	sideArtTR->setFlipX(true);
	addChild(sideArtTR, -1);

	CCMenuItemSpriteExtra* backBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png"), nullptr, this, menu_selector(CreatorLayer::onBack));
	backBtn->setSizeMult(2.0f);
	CCMenu* backMenu = CCMenu::create(backBtn, nullptr);
	addChild(backMenu, 1);
	backMenu->setPosition(ccp(director->getScreenLeft() + 24.0f, director->getScreenTop() - 23.0f));

	GameManager::sharedState()->setLastLevelID(0);

	if (PlatformToolbox::isControllerConnected())
		GameToolbox::addBackButton(this, backBtn);
	return true;
}

void CreatorLayer::keyBackClicked()
{
	onBack(nullptr);
}

void CreatorLayer::onBack(CCObject* sender)
{
	// 2.011: keypad is only disabled when the transition starts
	if (CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, MenuLayer::scene(false))))
		setKeypadEnabled(false);
}

// 2.011: pushScene, keypad stays enabled
void CreatorLayer::onMyLevels(CCObject* sender)
{
	CCScene* scene = LevelBrowserLayer::scene(GJSearchObject::create(SearchType::MyLevels));
	CCDirector::sharedDirector()->pushScene(CCTransitionFade::create(0.5f, scene));
}

// 2.011: pushScene, keypad stays enabled
void CreatorLayer::onSavedLevels(CCObject* sender)
{
	CCScene* scene = LevelBrowserLayer::scene(GJSearchObject::create(SearchType::SavedLevels));
	CCDirector::sharedDirector()->pushScene(CCTransitionFade::create(0.5f, scene));
}

// 2.011: pushScene, keypad stays enabled
void CreatorLayer::onLeaderboards(CCObject* sender)
{
	CCScene* scene = LeaderboardsLayer::scene((LeaderboardState)GameLevelManager::sharedState()->getLastLeaderboard());
	CCDirector::sharedDirector()->pushScene(CCTransitionFade::create(0.5f, scene));
}

// 2.011: pushScene, keypad stays enabled
void CreatorLayer::onFeaturedLevels(CCObject* sender)
{
	CCScene* scene = LevelBrowserLayer::scene(GJSearchObject::create(SearchType::Featured));
	CCDirector::sharedDirector()->pushScene(CCTransitionFade::create(0.5f, scene));
	GameManager::sharedState()->setLastScene(LastGameScene::SearchScene);
}

// 2.011: pushScene, keypad stays enabled
void CreatorLayer::onMapPacks(CCObject* sender)
{
	CCScene* scene = LevelBrowserLayer::scene(GJSearchObject::create(SearchType::MapPack));
	CCDirector::sharedDirector()->pushScene(CCTransitionFade::create(0.5f, scene));
	GameManager::sharedState()->setLastScene(LastGameScene::SearchScene);
}

// 2.011: pushScene, keypad stays enabled
void CreatorLayer::onOnlineLevels(CCObject* sender)
{
	CCDirector::sharedDirector()->pushScene(CCTransitionFade::create(0.5f, LevelSearchLayer::scene()));
}
