#include "LeaderboardsLayer.h"
#include "AppDelegate.h"
#include "CreatorLayer.h"
#include "CustomListView.h"
#include "GJListLayer.h"
#include "GameLevelManager.h"
#include "GameManager.h"
#include "LoadingCircle.h"
#include "PlatformToolbox.h"
#include "GameToolbox.h"
#include "TextArea.h"
#include "FLAlertLayer.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "RT_COCOS/CCMenuItemToggler.h"
USING_NS_CC;

// inlined into create in the binary
LeaderboardsLayer::LeaderboardsLayer()
{
	m_list = NULL;
	m_scores = NULL;
	m_state = LeaderboardState::Default;
	m_topTab = NULL;
	m_globalTab = NULL;
	m_creatorsTab = NULL;
	m_friendsTab = NULL;
	m_infoButton = NULL;
	m_loadingCircle = NULL;
	m_noInternet = NULL;
	m_tabMenus = NULL;
}

LeaderboardsLayer::~LeaderboardsLayer()
{
	// the binary releases neither m_scores nor m_loadingCircle here
	if (GameLevelManager::sharedState()->getLeaderboardDelegate() == this)
		GameLevelManager::sharedState()->setLeaderboardDelegate(NULL);
}

LeaderboardsLayer* LeaderboardsLayer::create(LeaderboardState state)
{
	LeaderboardsLayer* pRet = new LeaderboardsLayer();
	if (pRet->init(state)) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

CCScene* LeaderboardsLayer::scene(LeaderboardState state)
{
	CCScene* scene = CCScene::create();
	AppDelegate::get()->setScenePointer(scene);
	scene->addChild(LeaderboardsLayer::create(state));
	return scene;
}

bool LeaderboardsLayer::init(LeaderboardState state)
{
	if (!CCLayer::init())
		return false;

	if (state == LeaderboardState::Default)
		state = LeaderboardState::Top;

	GameManager::sharedState()->setReturnToSearch(false);
	GameManager::sharedState()->setLastScene(LastGameScene::CreatorsScores);
	setKeypadEnabled(true);

	if (!GameManager::sharedState()->getPlayerScoreValid())
	{
		GameLevelManager::sharedState()->resetTimerForKey("leaderboard_top");
		GameLevelManager::sharedState()->resetTimerForKey("leaderboard_friends");
		GameLevelManager::sharedState()->resetTimerForKey("leaderboard_global");
	}

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCSprite* bg = CCSprite::create("GJ_gradientBG.png");
	bg->setAnchorPoint(ccp(0.0f, 0.0f));
	addChild(bg, -2);
	bg->setScaleX((winSize.width + 10.0f) / bg->getTextureRect().size.width);
	bg->setScaleY((winSize.height + 10.0f) / bg->getTextureRect().size.height);
	bg->setPosition(ccp(-5.0f, -5.0f));
	bg->setColor(ccc3(0, 102, 255));

	CCSprite* sideArtL = CCSprite::createWithSpriteFrameName("GJ_sideArt_001.png");
	sideArtL->setAnchorPoint(ccp(0.0f, 0.0f));
	sideArtL->setPosition(ccp(CCDirector::sharedDirector()->getScreenLeft() - 1.0f, CCDirector::sharedDirector()->getScreenBottom() - 1.0f));
	addChild(sideArtL, 1);

	CCSprite* sideArtR = CCSprite::createWithSpriteFrameName("GJ_sideArt_001.png");
	sideArtR->setAnchorPoint(ccp(1.0f, 0.0f));
	sideArtR->setPosition(ccp(CCDirector::sharedDirector()->getScreenRight() + 1.0f, CCDirector::sharedDirector()->getScreenBottom() - 1.0f));
	sideArtR->setFlipX(true);
	addChild(sideArtR, 1);

	m_loadingCircle = LoadingCircle::create();
	m_loadingCircle->setTargetScene(this);
	m_loadingCircle->setDarkOverlay(false);
	m_loadingCircle->retain();
	m_loadingCircle->show();
	m_loadingCircle->setVisible(false);

	m_noInternet = TextArea::create("No <cg>Internet</c> connection!", "bigFont.fnt", 1.0f, 600.0f, ccp(0.5f, 1.0f), 20.0f, false);
	m_noInternet->setLineSpace(30.0f);
	m_noInternet->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 10.0f));
	m_noInternet->setScale(0.6f);
	addChild(m_noInternet, 2);
	m_noInternet->setVisible(false);

	CCMenu* infoMenu = CCMenu::create();
	addChild(infoMenu);
	m_infoButton = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png"), NULL, this, menu_selector(LeaderboardsLayer::onInfo));
	m_infoButton->setSizeMult(2.0f);
	infoMenu->addChild(m_infoButton);
	infoMenu->setPosition(ccp(CCDirector::sharedDirector()->getScreenRight() - 20.0f, CCDirector::sharedDirector()->getScreenTop() - 20.0f));

	setupTabs();
	selectLeaderboard(state);

	CCMenuItemSpriteExtra* backBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png"), NULL, this, menu_selector(LeaderboardsLayer::onBack));
	backBtn->setSizeMult(2.0f);
	CCMenu* backMenu = CCMenu::create(backBtn, NULL);
	addChild(backMenu, 1);
	backMenu->setPosition(ccp(CCDirector::sharedDirector()->getScreenLeft() + 24.0f, CCDirector::sharedDirector()->getScreenTop() - 23.0f));

	if (PlatformToolbox::isControllerConnected())
		GameToolbox::addBackButton(this, backBtn);

	return true;
}

void LeaderboardsLayer::setupTabs()
{
	m_tabMenus = CCArray::create();
	m_tabMenus->retain();

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCMenu* topMenu = CCMenu::create();
	addChild(topMenu, 2);
	m_tabMenus->addObject(topMenu);
	CCSprite* topMenuOn = CCSprite::createWithSpriteFrameName("top_tab_on_001.png");
	m_topTab = CCMenuItemToggler::create(CCSprite::createWithSpriteFrameName("top_tab_off_001.png"), topMenuOn, this, menu_selector(LeaderboardsLayer::onTop));
	m_topTab->toggle(true);
	m_topTab->getNormalButton()->setShouldAnimate(false);
	m_topTab->getNormalButton()->setDarkenClick(true);
	m_topTab->getSelectedButton()->setShouldAnimate(false);
	m_topTab->setSizeMult(1.2f);
	topMenu->addChild(m_topTab);

	CCMenu* friendsMenu = CCMenu::create();
	addChild(friendsMenu, 2);
	m_tabMenus->addObject(friendsMenu);
	CCSprite* friendsMenuOn = CCSprite::createWithSpriteFrameName("friends_tab_on_001.png");
	m_friendsTab = CCMenuItemToggler::create(CCSprite::createWithSpriteFrameName("friends_tab_off_001.png"), friendsMenuOn, this, menu_selector(LeaderboardsLayer::onWeek));
	m_friendsTab->toggle(true);
	m_friendsTab->getNormalButton()->setShouldAnimate(false);
	m_friendsTab->getNormalButton()->setDarkenClick(true);
	m_friendsTab->getSelectedButton()->setShouldAnimate(false);
	m_friendsTab->setSizeMult(1.2f);
	friendsMenu->addChild(m_friendsTab);

	CCMenu* globalMenu = CCMenu::create();
	addChild(globalMenu, -1);
	m_tabMenus->addObject(globalMenu);
	CCSprite* globalMenuOn = CCSprite::createWithSpriteFrameName("global_tab_on_001.png");
	m_globalTab = CCMenuItemToggler::create(CCSprite::createWithSpriteFrameName("global_tab_off_001.png"), globalMenuOn, this, menu_selector(LeaderboardsLayer::onGlobal));
	m_globalTab->toggle(true);
	m_globalTab->getNormalButton()->setShouldAnimate(false);
	m_globalTab->getNormalButton()->setDarkenClick(true);
	m_globalTab->getSelectedButton()->setShouldAnimate(false);
	m_globalTab->setSizeMult(1.2f);
	globalMenu->addChild(m_globalTab);

	CCMenu* creatorsMenu = CCMenu::create();
	addChild(creatorsMenu, -1);
	m_tabMenus->addObject(creatorsMenu);
	CCSprite* creatorsMenuOn = CCSprite::createWithSpriteFrameName("creators_tab_on_001.png");
	m_creatorsTab = CCMenuItemToggler::create(CCSprite::createWithSpriteFrameName("creators_tab_off_001.png"), creatorsMenuOn, this, menu_selector(LeaderboardsLayer::onCreators));
	m_creatorsTab->toggle(true);
	m_creatorsTab->getNormalButton()->setShouldAnimate(false);
	m_creatorsTab->getNormalButton()->setDarkenClick(true);
	m_creatorsTab->getSelectedButton()->setShouldAnimate(false);
	m_creatorsTab->setSizeMult(1.2f);
	creatorsMenu->addChild(m_creatorsTab);

	float y = winSize.height * 0.5f + 110.0f + 13.0f + 10.0f;
	topMenu->setPosition(ccp(winSize.width * 0.5f - 142.5f, y));
	friendsMenu->setPosition(ccp(winSize.width * 0.5f - 47.5f, y));
	globalMenu->setPosition(ccp(winSize.width * 0.5f + 47.5f, y));
	creatorsMenu->setPosition(ccp(winSize.width * 0.5f + 142.5f, y));
}

void LeaderboardsLayer::setupLevelBrowser(CCArray* scores)
{
	if (m_list)
	{
		m_list->removeMeAndCleanup();
		m_list = NULL;
	}

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CustomListView* listView = NULL;
	if (scores)
		listView = CustomListView::create(scores, 220.0f, 356.0f, 0, kBoomListTypeScore);

	m_list = GJListLayer::create(listView, NULL, ccc4(191, 114, 62, 255), 356.0f, 220.0f);
	addChild(m_list);
	m_list->setPosition(ccp((winSize.width - 356.0f) * 0.5f, (winSize.height - 220.0f) * 0.5f - 10.0f + 5.0f));
	refreshTabs();
}

// 0x3b3d70: re-registers the tab menus one priority above the current target priority
void LeaderboardsLayer::refreshTabs()
{
	for (unsigned int i = 0; i < m_tabMenus->count(); i++) {
		CCMenu* menu = static_cast<CCMenu*>(m_tabMenus->objectAtIndex(i));
		menu->setTouchEnabled(false);
		menu->setTouchPriority(CCDirector::sharedDirector()->getTouchDispatcher()->getTargetPrio() - 1);
		menu->setTouchEnabled(true);
	}
}

void LeaderboardsLayer::toggleTabButtons()
{
	m_topTab->toggle(m_state == LeaderboardState::Top);
	m_friendsTab->toggle(m_state == LeaderboardState::Friends);
	m_globalTab->toggle(m_state == LeaderboardState::Global);
	m_creatorsTab->toggle(m_state == LeaderboardState::Creator);

	m_topTab->setEnabled(m_state != LeaderboardState::Top);
	m_friendsTab->setEnabled(m_state != LeaderboardState::Friends);
	m_globalTab->setEnabled(m_state != LeaderboardState::Global);
	m_creatorsTab->setEnabled(m_state != LeaderboardState::Creator);

	m_topTab->getParent()->getParent()->reorderChild(m_topTab->getParent(), m_state == LeaderboardState::Top ? 2 : -1);
	m_friendsTab->getParent()->getParent()->reorderChild(m_friendsTab->getParent(), m_state == LeaderboardState::Friends ? 2 : -1);
	m_globalTab->getParent()->getParent()->reorderChild(m_globalTab->getParent(), m_state == LeaderboardState::Global ? 2 : -1);
	m_creatorsTab->getParent()->getParent()->reorderChild(m_creatorsTab->getParent(), m_state == LeaderboardState::Creator ? 2 : -1);

	m_infoButton->setVisible(m_state == LeaderboardState::Creator);
	refreshTabs();
}

void LeaderboardsLayer::selectLeaderboard(LeaderboardState state)
{
	if (m_state == state)
		return;

	m_state = state;
	GameLevelManager::sharedState()->setLastLeaderboard((int)m_state);
	toggleTabButtons();
	m_loadingCircle->setVisible(true);
	m_noInternet->setVisible(false);

	if (!GameManager::sharedState()->getPlayerScoreValid())
	{
		setupLevelBrowser(NULL);
		GameLevelManager::sharedState()->setLeaderboardDelegate(this);
		GameLevelManager::sharedState()->updateUserScore();
		return;
	}

	const char* key;
	if (state == LeaderboardState::Creator)
		key = "leaderboard_creator";
	else if (state == LeaderboardState::Friends)
		key = "leaderboard_friends";
	else if (state == LeaderboardState::Global)
		key = "leaderboard_global";
	else
		key = "leaderboard_top";

	CCArray* stored = GameLevelManager::sharedState()->getStoredOnlineLevels(key);
	if (stored)
	{
		loadLeaderboardFinished(stored, key);
	}
	else
	{
		setupLevelBrowser(NULL);
		GameLevelManager::sharedState()->setLeaderboardDelegate(this);
		GameLevelManager::sharedState()->getLeaderboardScores(key);
	}
}

bool LeaderboardsLayer::isCorrect(char const* key)
{
	if (m_state == LeaderboardState::Top && std::string("leaderboard_top") == std::string(key))
		return true;
	if (m_state == LeaderboardState::Friends && std::string("leaderboard_friends") == std::string(key))
		return true;
	if (m_state == LeaderboardState::Global && std::string("leaderboard_global") == std::string(key))
		return true;
	if (m_state == LeaderboardState::Creator && std::string("leaderboard_creator") == std::string(key))
		return true;
	return false;
}

void LeaderboardsLayer::loadLeaderboardFinished(CCArray* scores, char const* key)
{
	if (!isCorrect(key))
		return;

	if (m_scores)
		m_scores->release();
	m_scores = scores;
	m_scores->retain();
	setupLevelBrowser(m_scores);
	m_loadingCircle->setVisible(false);
	m_noInternet->setVisible(false);
}

void LeaderboardsLayer::loadLeaderboardFailed(char const* key)
{
	if (!isCorrect(key))
		return;

	m_loadingCircle->setVisible(false);
	if (!PlatformToolbox::isNetworkAvailable()) {
		m_noInternet->setString("No <cg>Internet</c> connection!");
		m_noInternet->setVisible(true);
	} else if (std::string(key) == std::string("leaderboard_friends")) {
		m_noInternet->setString("Create an <cg>account</c> to\ncompare scores\nwith <cl>friends</c>!");
		m_noInternet->setVisible(true);
	}
}

void LeaderboardsLayer::updateUserScoreFinished()
{
	if (m_state == LeaderboardState::Creator)
		return;

	LeaderboardState state = m_state;
	m_state = LeaderboardState::Default;
	selectLeaderboard(state);
}

void LeaderboardsLayer::updateUserScoreFailed()
{
	m_loadingCircle->setVisible(false);
	if (!PlatformToolbox::isNetworkAvailable())
		m_noInternet->setVisible(true);
}

void LeaderboardsLayer::onTop(CCObject* sender)
{
	if (m_state != LeaderboardState::Top)
		selectLeaderboard(LeaderboardState::Top);
}

void LeaderboardsLayer::onWeek(CCObject* sender)
{
	if (m_state != LeaderboardState::Friends)
		selectLeaderboard(LeaderboardState::Friends);
}

void LeaderboardsLayer::onGlobal(CCObject* sender)
{
	if (m_state != LeaderboardState::Global)
		selectLeaderboard(LeaderboardState::Global);
}

void LeaderboardsLayer::onCreators(CCObject* sender)
{
	if (m_state != LeaderboardState::Creator)
		selectLeaderboard(LeaderboardState::Creator);
}

void LeaderboardsLayer::onInfo(CCObject* sender)
{
	FLAlertLayer::create(NULL, "Info",
		"The <cg>Creators leaderboard</c> is calculated by counting the number of a creators levels that have been given a <cy>star</c> value plus one for every level that has been <cl>featured</c>.",
		"OK", NULL, 300.0f)->show();
}

void LeaderboardsLayer::onBack(CCObject* sender)
{
	setKeypadEnabled(false);
	GameManager::sharedState()->safePopScene();
}

void LeaderboardsLayer::keyBackClicked()
{
	onBack(NULL);
}
