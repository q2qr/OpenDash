#include "LevelBrowserLayer.h"
#include "AppDelegate.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "GameLevelManager.h"
#include "GameManager.h"
#include "PlatformToolbox.h"
#include "TextArea.h"
#include "LoadingCircle.h"
#include "CustomListView.h"
#include "GJListLayer.h"
#include "CreatorLayer.h"
#include "LevelSearchLayer.h"
#include "LeaderboardsLayer.h"
USING_NS_CC;

// inlined into create in the binary (0x1fb9d0)
LevelBrowserLayer::LevelBrowserLayer()
{
	m_noInternet = nullptr;
	m_list = nullptr;
	m_nextBtn = nullptr;
	m_prevBtn = nullptr;
	m_levels = nullptr;
	m_searchObject = nullptr;
	m_countText = nullptr;
	m_itemCount = 0;
	m_offset = 0;
	m_perPage = 0;
	m_circle = nullptr;
}

LevelBrowserLayer::~LevelBrowserLayer()
{
	CC_SAFE_RELEASE(m_levels);
	CC_SAFE_RELEASE(m_circle);
	CC_SAFE_RELEASE(m_searchObject);
	GameManager::sharedState()->setLastScene((LastGameScene)7);
	if (GameLevelManager::sharedState()->getDelegate() == this)
		GameLevelManager::sharedState()->setDelegate(nullptr);
}

CCScene* LevelBrowserLayer::scene(GJSearchObject* searchObject)
{
	CCScene* scene = CCScene::create();
	AppDelegate::get()->setScenePointer(scene);
	scene->addChild(LevelBrowserLayer::create(searchObject));
	return scene;
}

LevelBrowserLayer* LevelBrowserLayer::create(GJSearchObject* searchObject)
{
	LevelBrowserLayer* pRet = new LevelBrowserLayer();
	if (pRet->init(searchObject))
	{
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

bool LevelBrowserLayer::init(GJSearchObject* searchObject)
{
	if (!CCLayer::init())
		return false;

	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCSprite* bg = CCSprite::create("GJ_gradientBG.png");
	bg->setAnchorPoint(ccp(0, 0));
	addChild(bg, -2);
	bg->setScaleX((winSize.width + 10.0f) / bg->getTextureRect().size.width);
	bg->setScaleY((winSize.height + 10.0f) / bg->getTextureRect().size.height);
	bg->setPosition(ccp(-5, -5));
	bg->setColor(ccc3(0, 102, 255));

	CCSprite* sideArtL = CCSprite::createWithSpriteFrameName("GJ_sideArt_001.png");
	sideArtL->setAnchorPoint(ccp(0, 0));
	sideArtL->setPosition(ccp(CCDirector::sharedDirector()->getScreenLeft() - 1.0f, CCDirector::sharedDirector()->getScreenBottom() - 1.0f));
	addChild(sideArtL, 1);

	CCSprite* sideArtR = CCSprite::createWithSpriteFrameName("GJ_sideArt_001.png");
	sideArtR->setAnchorPoint(ccp(1.0f, 0));
	sideArtR->setPosition(ccp(CCDirector::sharedDirector()->getScreenRight() + 1.0f, CCDirector::sharedDirector()->getScreenBottom() - 1.0f));
	sideArtR->setFlipX(true);
	addChild(sideArtR, 1);

	CCMenuItemSpriteExtra* backBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png"), nullptr, this, menu_selector(LevelBrowserLayer::onBack));
	backBtn->setSizeMult(2.0f);
	CCMenu* backMenu = CCMenu::create(backBtn, nullptr);
	addChild(backMenu, 1);
	backMenu->setPosition(ccp(CCDirector::sharedDirector()->getScreenLeft() + 24.0f, CCDirector::sharedDirector()->getScreenTop() - 23.0f));

	CCMenu* pageMenu = CCMenu::create();
	addChild(pageMenu, 10);
	float pageY = winSize.height * 0.5f;

	m_prevBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png"), nullptr, this, menu_selector(LevelBrowserLayer::onPrevPage));
	pageMenu->addChild(m_prevBtn);
	m_prevBtn->setPosition(pageMenu->convertToNodeSpace(ccp(CCDirector::sharedDirector()->getScreenLeft() + 24.0f, pageY)));

	CCSprite* nextSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
	nextSpr->setFlipX(true);
	m_nextBtn = CCMenuItemSpriteExtra::create(nextSpr, nullptr, this, menu_selector(LevelBrowserLayer::onNextPage));
	pageMenu->addChild(m_nextBtn);
	m_nextBtn->setPosition(pageMenu->convertToNodeSpace(ccp(CCDirector::sharedDirector()->getScreenRight() - 24.0f, pageY)));

	m_prevBtn->setVisible(false);
	m_nextBtn->setVisible(false);

	m_circle = LoadingCircle::create();
	m_circle->setTargetScene(this);
	m_circle->setDarkOverlay(false);
	m_circle->retain();
	m_circle->show();
	m_circle->setVisible(false);

	m_countText = CCLabelBMFont::create(" ", "goldFont.fnt");
	addChild(m_countText);
	m_countText->setPosition(ccp(CCDirector::sharedDirector()->getScreenRight() - 7.0f, CCDirector::sharedDirector()->getScreenTop() - 4.0f));
	m_countText->setAnchorPoint(ccp(1.0f, 1.0f));
	m_countText->setScale(0.6f);

	m_noInternet = TextArea::create("No <cg>Internet</c> connection!", 600.0f, 0, ccp(0.5f, 1.0f), "bigFont.fnt");
	m_noInternet->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 10.0f));
	m_noInternet->setScale(0.6f);
	addChild(m_noInternet, 2);
	m_noInternet->setVisible(false);

	loadPage(searchObject);

	return true;
}

void LevelBrowserLayer::setSearchObject(GJSearchObject* searchObject)
{
	if (m_searchObject == searchObject)
		return;
	CC_SAFE_RETAIN(searchObject);
	CC_SAFE_RELEASE(m_searchObject);
	m_searchObject = searchObject;
}

bool LevelBrowserLayer::isCorrect(char const* key)
{
	if (!m_searchObject)
		return false;
	return std::string(key) == std::string(m_searchObject->getKey());
}

void LevelBrowserLayer::loadPage(GJSearchObject* searchObject)
{
	setSearchObject(searchObject);
	std::string key = m_searchObject->getKey();
	m_circle->setVisible(true);
	m_prevBtn->setVisible(m_searchObject->getPage() > 0);

	m_nextBtn->setVisible(GameLevelManager::sharedState()->getStoredOnlineLevels(m_searchObject->getNextPageKey()) != nullptr);

	CCArray* stored = GameLevelManager::sharedState()->getStoredOnlineLevels(key.c_str());
	if (stored)
	{
		setupPageInfo(GameLevelManager::sharedState()->getPageInfo(key.c_str()), key.c_str());
		loadLevelsFinished(stored, key.c_str());
	}
	else
	{
		setupLevelBrowser(nullptr);
		GameLevelManager::sharedState()->setDelegate(this);
		GameLevelManager::sharedState()->getOnlineLevels(searchObject);
		m_countText->setString(" ");
	}

	GameLevelManager::sharedState()->setLastSearchKey(key);
}

void LevelBrowserLayer::setupLevelBrowser(CCArray* levels)
{
	if (m_list)
	{
		m_list->removeMeAndCleanup();
		m_list = nullptr;
	}

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CustomListView* listView = nullptr;
	if (levels)
		listView = CustomListView::create(levels, 220.0f, 356.0f, 0, kBoomListTypeLevel);

	m_list = GJListLayer::create(listView, "Online Levels", ccc4(191, 114, 62, 255), 356.0f, 220.0f);
	addChild(m_list);
	m_list->setPosition(ccp((winSize.width - 356.0f) * 0.5f, (winSize.height - 220.0f) * 0.5f - 10.0f + 5.0f));
}

void LevelBrowserLayer::loadLevelsFinished(CCArray* levels, char const* key)
{
	if (!isCorrect(key))
		return;
	CC_SAFE_RELEASE(m_levels);
	m_levels = levels;
	levels->retain();
	setupLevelBrowser(m_levels);
	m_circle->setVisible(false);
	m_noInternet->setVisible(false);
}

void LevelBrowserLayer::loadLevelsFailed(char const* key)
{
	if (!isCorrect(key))
		return;
	m_circle->setVisible(false);
	CCLog("Load levels failed!");
	if (!PlatformToolbox::isNetworkAvailable())
		m_noInternet->setVisible(true);
}

void LevelBrowserLayer::setupPageInfo(std::string pageInfo, char const* key)
{
	if (!isCorrect(key))
		return;

	CCArray* parts = splitToCCArray(pageInfo, ":");
	if (parts->count() <= 2)
		return;

	m_itemCount = static_cast<CCString*>(parts->objectAtIndex(0))->intValue();
	m_offset = static_cast<CCString*>(parts->objectAtIndex(1))->intValue();
	m_perPage = static_cast<CCString*>(parts->objectAtIndex(2))->intValue();

	m_prevBtn->setVisible(m_offset != 0);
	m_nextBtn->setVisible(m_offset + m_perPage < m_itemCount);
	updateLevelsLabel();
}

void LevelBrowserLayer::updateLevelsLabel()
{
	int last = m_offset + m_perPage;
	if (last > m_itemCount)
		last = m_itemCount;
	m_countText->setString(CCString::createWithFormat("%i to %i of %i", m_offset + 1, last, m_itemCount)->getCString());
}

void LevelBrowserLayer::onBack(CCObject*)
{
	setKeypadEnabled(false);

	GameManager* gm = GameManager::sharedState();
	if (gm->getLastScene() == LastGameScene::SearchScene)
	{
		CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, CreatorLayer::scene()));
	}
	else if (GameManager::sharedState()->getLastScene() == LastGameScene::CreatorsScores
		|| GameManager::sharedState()->getLastScene2() == LastGameScene::CreatorsScores)
	{
		CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, LeaderboardsLayer::scene(LeaderboardState::Creator)));
		GameManager::sharedState()->setLastScene2(LastGameScene::unk0);
	}
	else
	{
		CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, LevelSearchLayer::scene()));
	}
}

void LevelBrowserLayer::keyBackClicked()
{
	onBack(nullptr);
}

void LevelBrowserLayer::onNextPage(CCObject*)
{
	loadPage(m_searchObject->getNextPageObject());
}

void LevelBrowserLayer::onPrevPage(CCObject*)
{
	loadPage(m_searchObject->getPrevPageObject());
}
