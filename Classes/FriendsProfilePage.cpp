#include "FriendsProfilePage.h"
#include "GameLevelManager.h"
#include "GameManager.h"
#include "GJAccountManager.h"
#include "GJUserScore.h"
#include "GJCommentListLayer.h"
#include "CustomListView.h"
#include "LoadingCircle.h"
#include "ProfilePage.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x415920)
FriendsProfilePage::FriendsProfilePage()
{
	m_type = UserListType::Friends;
	m_errorLabel = nullptr;
	m_countLabel = nullptr;
	m_listLayer = nullptr;
	m_loadingCircle = nullptr;
	m_unk1ec = nullptr;
	m_users = nullptr;
}

FriendsProfilePage::~FriendsProfilePage()
{
	if (GameLevelManager::sharedState()->getULDelegate() == this)
		GameLevelManager::sharedState()->setULDelegate(nullptr);
	CC_SAFE_RELEASE(m_loadingCircle);
	CC_SAFE_RELEASE(m_users);
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
}

FriendsProfilePage* FriendsProfilePage::create(UserListType type)
{
	FriendsProfilePage* pRet = new FriendsProfilePage();
	if (pRet && pRet->init(type)) {
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

bool FriendsProfilePage::init(UserListType type)
{
	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);
	if (!initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	m_type = type;
	setTouchEnabled(true);
	setKeypadEnabled(true);
	m_showInstant = true;

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0.0f, 0.0f, 80.0f, 80.0f));
	bg->setOpacity(255);
	bg->setContentSize(CCSize(440.0f, 290.0f));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	const char* title = "Friends";
	float titleOffset = -17.0f;
	if (m_type == UserListType::Blocked) {
		title = "Blocked";
		titleOffset = -20.0f;
	}
	CCLabelBMFont* titleLabel = CCLabelBMFont::create(title, "bigFont.fnt");
	m_internalLayer->addChild(titleLabel, 20);
	titleLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 145.0f + titleOffset));
	titleLabel->limitLabelWidth(185.0f, 0.8f, 0.0f);

	if (m_type != UserListType::Blocked) {
		CCLabelBMFont* hintLabel = CCLabelBMFont::create("Tap on a user to view their profile", "chatFont.fnt");
		m_internalLayer->addChild(hintLabel, 10);
		hintLabel->setPosition(titleLabel->getPosition() + ccp(0.0f, -21.0f));
		hintLabel->setScale(0.6f);
	}

	m_countLabel = CCLabelBMFont::create(" ", "goldFont.fnt");
	m_internalLayer->addChild(m_countLabel, 10);
	m_countLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 145.0f + 25.0f));
	m_countLabel->setScale(0.7f);

	m_controlTouchID = -1;

	CCMenuItemSpriteExtra* closeBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_backBtn_001.png"), nullptr, this, menu_selector(FriendsProfilePage::onClose));
	closeBtn->setSizeMult(2.0f);
	m_buttonMenu = CCMenu::create(closeBtn, nullptr);
	m_buttonMenu->setPosition(ccp(winSize.width * 0.5f - 220.0f + 10.0f, winSize.height * 0.5f + 145.0f - 10.0f));
	m_internalLayer->addChild(m_buttonMenu, 10);

	if (m_type == UserListType::Friends) {
		CCMenuItemSpriteExtra* blockedBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("accountBtn_blocked_001.png"), nullptr, this, menu_selector(FriendsProfilePage::onBlocked));
		m_buttonMenu->addChild(blockedBtn);
		blockedBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f + 220.0f - 10.0f, winSize.height * 0.5f + 145.0f - 10.0f)));
	}

	m_errorLabel = CCLabelBMFont::create("Something went wrong...", "goldFont.fnt");
	m_internalLayer->addChild(m_errorLabel, 10);
	m_errorLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));
	m_errorLabel->setScale(0.6f);
	m_errorLabel->setVisible(false);

	m_loadingCircle = LoadingCircle::create();
	m_loadingCircle->setTargetScene(m_internalLayer);
	m_loadingCircle->setDarkOverlay(false);
	m_loadingCircle->retain();
	m_loadingCircle->show();
	m_loadingCircle->setVisible(false);
	m_loadingCircle->getCircle()->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	m_refreshBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_updateBtn_001.png"), nullptr, this, menu_selector(FriendsProfilePage::onUpdate));
	m_refreshBtn->setSizeMult(1.5f);
	m_buttonMenu->addChild(m_refreshBtn);
	m_refreshBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f + 220.0f - 10.0f, winSize.height * 0.5f - 145.0f + 10.0f + 1.0f)));
	m_refreshBtn->setVisible(false);

	GameLevelManager::sharedState()->setULDelegate(this);
	CCArray* users = GameLevelManager::sharedState()->getStoredUserList(m_type);
	if (users) {
		getUserListFinished(users, m_type);
	} else {
		m_loadingCircle->setVisible(true);
		setupUsersBrowser(nullptr, m_type);
		GameLevelManager::sharedState()->getUserList(m_type);
	}
	return true;
}

void FriendsProfilePage::registerWithTouchDispatcher()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, -500, true);
}

void FriendsProfilePage::keyBackClicked()
{
	onClose(nullptr);
}

void FriendsProfilePage::onClose(CCObject* sender)
{
	if (m_type == UserListType::Friends) {
		ProfilePage* page = ProfilePage::create(GJAccountManager::sharedState()->getAccountID(), true);
		page->setShowInstant(true);
		page->show();
	} else {
		FriendsProfilePage::create(UserListType::Friends)->show();
	}
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

void FriendsProfilePage::onBlocked(CCObject* sender)
{
	FriendsProfilePage::create(UserListType::Blocked)->show();
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

void FriendsProfilePage::onUpdate(CCObject* sender)
{
	if ((unsigned int)(GameLevelManager::sharedState()->getTimeLeft("upd_friends", 5.0f) - 1) <= 4)
		return;

	GameLevelManager::sharedState()->makeTimeStamp("upd_friends");
	GameLevelManager::sharedState()->invalidateUserList(m_type, true);
}

void FriendsProfilePage::setupUsersBrowser(CCArray* users, UserListType type)
{
	if (m_listLayer) {
		m_listLayer->removeMeAndCleanup();
		m_listLayer = nullptr;
	}

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CustomListView* listView = nullptr;
	if (users)
		listView = CustomListView::create(users, 196.0f, 340.0f, 0, (BoomListType)(type == UserListType::Friends ? 2 : 15)); // TODO: name BoomListType 2 and 15 (2.011: both GJUserCell)
	m_listLayer = GJCommentListLayer::create(listView, nullptr, ccc4(191, 114, 62, 255), 340.0f, 196.0f);
	m_internalLayer->addChild(m_listLayer);
	m_listLayer->setPosition(ccp((winSize.width - 340.0f) * 0.5f, (winSize.height - 196.0f) * 0.5f - 10.0f + 5.0f));

	if (type != UserListType::Friends || !users) {
		m_countLabel->setString(" ");
		return;
	}

	if (users->count() == 0)
		m_countLabel->setString(" ");
	else
		m_countLabel->setString(CCString::createWithFormat("Total friends: %i", users->count())->getCString());

	if (users->count() == 0)
		return;

	GameManager::sharedState()->reportAchievementWithID("geometry.ach.friends01", 100, false);
	if (users->count() > 9)
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.friends02", 100, false);
}

void FriendsProfilePage::getUserListFinished(CCArray* users, UserListType type)
{
	if (m_type != type)
		return;

	CC_SAFE_RELEASE(m_users);
	m_users = users;
	users->retain();
	setupUsersBrowser(m_users, type);
	m_loadingCircle->setVisible(false);
	m_refreshBtn->setVisible(true);
	m_errorLabel->setVisible(false);

	if (m_type != UserListType::Friends)
		return;

	CCObject* obj;
	CCARRAY_FOREACH(m_users, obj) {
		static_cast<GJUserScore*>(obj)->setIsNewRelation(false);
	}

	GJUserScore* score = GameLevelManager::sharedState()->userInfoForAccountID(GJAccountManager::sharedState()->getAccountID());
	if (score)
		score->setNewFriends(0);
}

void FriendsProfilePage::getUserListFailed(UserListType type, GJErrorCode error)
{
	if (m_type != type)
		return;

	m_loadingCircle->setVisible(false);
	m_refreshBtn->setVisible(true);
	if (error == GJErrorCode::NotFound)
		m_errorLabel->setString("Nothing found");
	else
		m_errorLabel->setString("Something went wrong");
	m_errorLabel->setVisible(true);
}

void FriendsProfilePage::userListChanged(CCArray* users, UserListType type)
{
	getUserListFinished(users, type);
}

void FriendsProfilePage::forceReloadList(UserListType type)
{
	if (m_type != type)
		return;

	m_loadingCircle->setVisible(true);
	m_refreshBtn->setVisible(false);
	m_errorLabel->setVisible(false);
	setupUsersBrowser(nullptr, m_type);
	GameLevelManager::sharedState()->getUserList(m_type);
}
