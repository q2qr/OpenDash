#include "ProfilePage.h"
#include "GameLevelManager.h"
#include "GameManager.h"
#include "GJAccountManager.h"
#include "GJUserScore.h"
#include "GJComment.h"
#include "GJFriendRequest.h"
#include "GJCommentListLayer.h"
#include "CustomListView.h"
#include "LoadingCircle.h"
#include "ButtonSprite.h"
#include "SimplePlayer.h"
#include "GameToolbox.h"
#include "GJSearchObject.h"
#include "LevelBrowserLayer.h"
#include "ShareCommentLayer.h"
#include "FriendRequestPopup.h"
#include "FriendsProfilePage.h"
#include "MessagesProfilePage.h"
#include "FRequestProfilePage.h"
#include "GJWriteMessagePopup.h"
#include "GJAccountSettingsLayer.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x41b790)
ProfilePage::ProfilePage()
{
	m_score = nullptr;
	m_accountID = 0;
	m_ownProfile = false;
	m_errorLabel = nullptr;
	m_listLayer = nullptr;
	m_nextBtn = nullptr;
	m_prevBtn = nullptr;
	m_followBtn = nullptr;
	m_unk208 = false;
	m_pageObjects = nullptr;
	m_itemCount = 0;
	m_pageStartIdx = 0;
	m_pageEndIdx = 0;
	m_page = 0;
	m_loadingCircle = nullptr;
	m_uploadPopup = nullptr;
}

ProfilePage::~ProfilePage()
{
	if (m_uploadPopup)
		m_uploadPopup->setDelegate(nullptr);
	CC_SAFE_RELEASE(m_pageObjects);
	CC_SAFE_RELEASE(m_score);
	CC_SAFE_RELEASE(m_mainObjects);
	CC_SAFE_RELEASE(m_loadingCircle);

	GameLevelManager* glm = GameLevelManager::sharedState();
	if (glm->getCommentDelegate() == this)
		GameLevelManager::sharedState()->setCommentDelegate(nullptr);
	if (GameLevelManager::sharedState()->getCommentUpDelegate() == this)
		GameLevelManager::sharedState()->setCommentUpDelegate(nullptr);
	if (GameLevelManager::sharedState()->getUActionDelegate() == this)
		GameLevelManager::sharedState()->setUActionDelegate(nullptr);
	if (GameLevelManager::sharedState()->getUserDelegate() == this)
		GameLevelManager::sharedState()->setUserDelegate(nullptr);
	if (GameLevelManager::sharedState()->getLeaderboardDelegate() == this)
		GameLevelManager::sharedState()->setLeaderboardDelegate(nullptr);

	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
}

ProfilePage* ProfilePage::create(int accountID, bool ownProfile)
{
	ProfilePage* pRet = new ProfilePage();
	if (pRet && pRet->init(accountID, ownProfile)) {
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

bool ProfilePage::init(int accountID, bool ownProfile)
{
	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);
	if (!initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	setTouchEnabled(true);
	setKeypadEnabled(true);
	m_accountID = accountID;

	if (ownProfile && accountID == GJAccountManager::sharedState()->getAccountID()) {
		m_ownProfile = true;
		if (!GameManager::sharedState()->getPlayerScoreValid()) {
			GameLevelManager::sharedState()->resetStoredUserInfo(GJAccountManager::sharedState()->getAccountID());
			GameLevelManager::sharedState()->invalidateMessages(true, false);
			GameLevelManager::sharedState()->invalidateMessages(false, false);
			GameLevelManager::sharedState()->invalidateRequests(true, false);
			GameLevelManager::sharedState()->invalidateRequests(false, false);
			GameLevelManager::sharedState()->invalidateUserList(UserListType::Friends, false);
			GameLevelManager::sharedState()->invalidateUserList(UserListType::Blocked, false);
		}
	} else {
		m_ownProfile = false;
	}

	m_mainObjects = CCArray::create();
	m_mainObjects->retain();

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0.0f, 0.0f, 80.0f, 80.0f));
	bg->setOpacity(255);
	bg->setContentSize(CCSize(440.0f, 290.0f));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	if (accountID == GJAccountManager::sharedState()->getAccountID()) {
		std::string ownName = GJAccountManager::sharedState()->getAccountUserName();
		GameLevelManager::sharedState()->storeUserName(GameManager::sharedState()->getPlayerUserID(), GJAccountManager::sharedState()->getAccountID(), ownName);
	}

	int userID = GameLevelManager::sharedState()->userIDForAccountID(accountID);
	std::string userName = GameLevelManager::sharedState()->userNameForUserID(userID);
	CCLabelBMFont* nameLabel = CCLabelBMFont::create(userName.c_str(), "bigFont.fnt");
	m_internalLayer->addChild(nameLabel, 20);
	nameLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 145.0f - 20.0f));
	nameLabel->limitLabelWidth(185.0f, 0.9f, 0.0f);
	m_mainObjects->addObject(nameLabel);

	CCSprite* floorLine = CCSprite::createWithSpriteFrameName("floorLine_001.png");
	floorLine->setScaleX(0.8f);
	floorLine->setScaleY(1.0f);
	floorLine->setOpacity(100);
	m_internalLayer->addChild(floorLine, 0);
	floorLine->setPosition(nameLabel->getPosition() + ccp(0.0f, -21.0f));
	ccBlendFunc blend = { GL_SRC_ALPHA, GL_ONE };
	floorLine->setBlendFunc(blend);
	m_mainObjects->addObject(floorLine);

	CCPoint listPos = ccp(winSize.width * 0.5f, winSize.height * 0.5f + 40.0f);
	GJCommentListLayer* topList = GJCommentListLayer::create(nullptr, " ", ccc4(191, 114, 62, 255), 340.0f, 45.0f);
	m_internalLayer->addChild(topList, 1);
	topList->setPosition(listPos + ccp(-170.0f, -22.5f));
	m_mainObjects->addObject(topList);

	m_controlTouchID = -1;

	CCMenuItemSpriteExtra* closeBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png"), nullptr, this, menu_selector(ProfilePage::onClose));
	closeBtn->setSizeMult(2.0f);
	m_buttonMenu = CCMenu::create(closeBtn, nullptr);
	m_buttonMenu->setPosition(ccp(winSize.width * 0.5f - 220.0f + 10.0f, winSize.height * 0.5f + 145.0f - 10.0f));
	m_internalLayer->addChild(m_buttonMenu, 10);

	setupComments();

	m_pageObjects = CCArray::create();
	m_pageObjects->retain();

	m_errorLabel = CCLabelBMFont::create("Something went wrong...", "goldFont.fnt");
	m_internalLayer->addChild(m_errorLabel, 10);
	m_errorLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 53.0f));
	m_errorLabel->setScale(0.6f);
	m_errorLabel->setVisible(false);

	if (GJAccountManager::sharedState()->getAccountID() != m_accountID) {
		bool following = GameLevelManager::sharedState()->isFollowingUser(m_accountID);
		CCPoint followPos = ccp(winSize.width * 0.5f - 198.0f, winSize.height * 0.5f - 123.0f);
		CCSprite* heart = CCSprite::createWithSpriteFrameName(following ? "gj_heartOn_001.png" : "gj_heartOff_001.png");
		m_followBtn = CCMenuItemSpriteExtra::create(heart, nullptr, this, menu_selector(ProfilePage::onFollow));
		m_followBtn->setSizeMult(1.1f);
		m_buttonMenu->addChild(m_followBtn);
		m_followBtn->setPosition(m_buttonMenu->convertToNodeSpace(followPos));
		if (!following) {
			CCSprite* followTxt = CCSprite::createWithSpriteFrameName("GJ_followTxt_001.png");
			m_internalLayer->addChild(followTxt, 2);
			followTxt->setPosition(followPos + ccp(48.0f, -2.0f));
		}
	}

	m_loadingCircle = LoadingCircle::create();
	m_loadingCircle->setTargetScene(m_internalLayer);
	m_loadingCircle->setDarkOverlay(false);
	m_loadingCircle->retain();
	m_loadingCircle->show();
	m_loadingCircle->setVisible(false);
	m_loadingCircle->getCircle()->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 53.0f));

	m_updateBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_updateBtn_001.png"), nullptr, this, menu_selector(ProfilePage::onUpdate));
	m_updateBtn->setSizeMult(1.5f);
	m_buttonMenu->addChild(m_updateBtn);
	m_updateBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f - 220.0f + 10.0f, winSize.height * 0.5f - 145.0f + 10.0f + 1.0f)));
	m_updateBtn->setVisible(false);

	GameLevelManager::sharedState()->setUserDelegate(this);

	if (m_ownProfile && !GameManager::sharedState()->getPlayerScoreValid()) {
		setupCommentsBrowser(nullptr);
		GameLevelManager::sharedState()->setLeaderboardDelegate(this);
		m_loadingCircle->setVisible(true);
		m_updateBtn->setVisible(false);
		GameLevelManager::sharedState()->updateUserScore();
	} else {
		GJUserScore* score = GameLevelManager::sharedState()->userInfoForAccountID(m_accountID);
		if (!score) {
			m_loadingCircle->setVisible(true);
			m_updateBtn->setVisible(false);
			setupCommentsBrowser(nullptr);
			GameLevelManager::sharedState()->getGJUserInfo(m_accountID);
		} else if (score->getFriendStatus() == GJFriendStatus::Blocked) {
			setupCommentsBrowser(nullptr);
		} else {
			getUserInfoFinished(score);
		}
	}
	return true;
}

void ProfilePage::registerWithTouchDispatcher()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, -500, true);
}

void ProfilePage::keyBackClicked()
{
	onClose(nullptr);
}

void ProfilePage::onClose(CCObject* sender)
{
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

// FLAlertLayer::show with its own scale-in timing
void ProfilePage::show()
{
	if (m_showInstant) {
		FLAlertLayer::show();
		return;
	}

	GLubyte opacity = getOpacity();
	m_internalLayer->setScale(0.1f);
	m_internalLayer->runAction(CCEaseElasticOut::create(CCScaleTo::create(0.3f, 1.0f), 1.6f));

	CCScene* running = CCDirector::sharedDirector()->getRunningScene();
	CCNode* parent = m_targetScene;
	if (!parent) {
		if (running->getHighestChildZ() > 104)
			m_zOrderPriority = running->getHighestChildZ() + 1;
		else
			m_zOrderPriority = 105;
		parent = running;
	} else if (m_zOrderPriority == 0) {
		m_zOrderPriority = 105;
	}

	parent->addChild(this, m_zOrderPriority);
	setOpacity(0);
	runAction(CCFadeTo::create(0.14f, opacity));
	setVisible(true);
}

void ProfilePage::setupComments()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	float y = winSize.height * 0.5f - 53.0f;

	CCSprite* prevSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
	prevSpr->setScale(0.8f);
	m_prevBtn = CCMenuItemSpriteExtra::create(prevSpr, nullptr, this, menu_selector(ProfilePage::onPrevPage));
	m_buttonMenu->addChild(m_prevBtn);
	m_prevBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f - 195.0f, y)));
	m_prevBtn->setSizeMult(2.0f);

	CCSprite* nextSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
	nextSpr->setFlipX(true);
	nextSpr->setScale(0.8f);
	m_nextBtn = CCMenuItemSpriteExtra::create(nextSpr, nullptr, this, menu_selector(ProfilePage::onNextPage));
	m_buttonMenu->addChild(m_nextBtn);
	m_nextBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f + 195.0f, y)));
	m_nextBtn->setSizeMult(2.0f);

	m_prevBtn->setVisible(false);
	m_nextBtn->setVisible(false);
}

void ProfilePage::setupCommentsBrowser(CCArray* comments)
{
	if (m_listLayer) {
		m_listLayer->removeMeAndCleanup();
		m_listLayer = nullptr;
	}

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CustomListView* listView = nullptr;
	if (comments)
		listView = CustomListView::create(comments, 100.0f, 340.0f, 0, (BoomListType)14); // TODO: name BoomListType 14 (2.011: account comments, CommentCell)

	m_listLayer = GJCommentListLayer::create(listView, "Comments", ccc4(191, 114, 62, 255), 340.0f, 100.0f);
	m_internalLayer->addChild(m_listLayer);
	m_listLayer->setPosition(ccp((winSize.width - 340.0f) * 0.5f, (winSize.height - 100.0f) * 0.5f - 53.0f));
}

void ProfilePage::loadPage(int page)
{
	m_commentKey = GameLevelManager::sharedState()->getAccountCommentKey(m_accountID, page);

	m_loadingCircle->setVisible(true);
	m_updateBtn->setVisible(false);
	m_prevBtn->setVisible(page > 0);
	m_nextBtn->setVisible(GameLevelManager::sharedState()->getStoredOnlineLevels(m_commentKey.c_str()) != nullptr);

	CCArray* stored = GameLevelManager::sharedState()->getStoredOnlineLevels(m_commentKey.c_str());
	if (stored) {
		setupPageInfo(GameLevelManager::sharedState()->getPageInfo(m_commentKey.c_str()), m_commentKey.c_str());
		loadCommentsFinished(stored, m_commentKey.c_str());
		m_page = page;
	} else {
		setupCommentsBrowser(nullptr);
		GameLevelManager::sharedState()->setCommentDelegate(this);
		GameLevelManager::sharedState()->getAccountComments(m_accountID, page, m_itemCount);
		m_page = page;
	}
}

void ProfilePage::onNextPage(CCObject* sender)
{
	loadPage(m_page + 1);
}

void ProfilePage::onPrevPage(CCObject* sender)
{
	loadPage(m_page - 1);
}

void ProfilePage::updatePageArrows()
{
	m_prevBtn->setVisible(m_pageStartIdx != 0);
	m_nextBtn->setVisible(m_pageStartIdx + m_pageEndIdx < m_itemCount);
}

bool ProfilePage::isCorrect(char const* key)
{
	return std::string(key) == m_commentKey;
}

void ProfilePage::loadCommentsFinished(CCArray* comments, char const* key)
{
	if (!isCorrect(key))
		return;
	setupCommentsBrowser(comments);
	m_loadingCircle->setVisible(false);
	m_updateBtn->setVisible(m_ownProfile);
	m_errorLabel->setVisible(false);
}

void ProfilePage::loadCommentsFailed(char const* key)
{
	if (!isCorrect(key))
		return;
	m_loadingCircle->setVisible(false);
	m_updateBtn->setVisible(m_ownProfile);
	m_errorLabel->setVisible(true);
}

// page info is "total:offset:pageSize"
void ProfilePage::setupPageInfo(std::string pageInfo, char const* key)
{
	if (!isCorrect(key))
		return;

	std::string info = pageInfo;
	CCArray* values = CCArray::create();
	size_t start = 0;
	size_t end = info.find(":", 0, 1);
	while (true) {
		std::string value = info.substr(start, end - start);
		if (value.size() != 0 || info.size() != start)
			values->addObject(CCString::create(value));
		if (end == std::string::npos)
			break;
		start = end + 1;
		end = info.find(":", start, 1);
	}

	if (values->count() <= 2)
		return;
	m_itemCount = static_cast<CCString*>(values->objectAtIndex(0))->intValue();
	m_pageStartIdx = static_cast<CCString*>(values->objectAtIndex(1))->intValue();
	m_pageEndIdx = static_cast<CCString*>(values->objectAtIndex(2))->intValue();
	updatePageArrows();
}

void ProfilePage::toggleMainPageVisibility(bool visible)
{
	CCObject* obj;
	CCARRAY_FOREACH(m_mainObjects, obj) {
		static_cast<CCNode*>(obj)->setVisible(visible);
	}
	CCARRAY_FOREACH(m_pageObjects, obj) {
		static_cast<CCNode*>(obj)->setVisible(visible);
	}
	if (m_listLayer)
		m_listLayer->setVisible(visible);

	if (visible) {
		updatePageArrows();
	} else {
		m_nextBtn->setVisible(false);
		m_prevBtn->setVisible(false);
	}
}

void ProfilePage::updateLevelsLabel()
{
}

void ProfilePage::showNoAccountError()
{
	FLAlertLayer::create(nullptr, "No Account", "Create an <cg<account</c> to send messages, add friends and more", "OK", nullptr, 340.0f)->show();
}

void ProfilePage::getUserInfoFinished(GJUserScore* score)
{
	if (score->getAccountID() != m_accountID)
		return;
	loadPageFromUserInfo(score);
	if (score->getFriendStatus() == GJFriendStatus::Blocked)
		m_loadingCircle->setVisible(false);
	else
		loadPage(0);
	m_updateBtn->setVisible(m_ownProfile);
	m_errorLabel->setVisible(false);
}

void ProfilePage::getUserInfoFailed(int accountID)
{
	if (m_accountID != accountID)
		return;
	m_loadingCircle->setVisible(false);
	m_updateBtn->setVisible(m_ownProfile);
	m_errorLabel->setVisible(true);
}

void ProfilePage::userInfoChanged(GJUserScore* score)
{
	if (score->getAccountID() != m_accountID)
		return;
	loadPageFromUserInfo(score);
	if (score->getFriendStatus() == GJFriendStatus::Blocked) {
		setupCommentsBrowser(nullptr);
		m_nextBtn->setVisible(false);
		m_prevBtn->setVisible(false);
	}
}

void ProfilePage::updateUserScoreFinished()
{
	GJUserScore* score = GameLevelManager::sharedState()->userInfoForAccountID(m_accountID);
	if (score) {
		getUserInfoFinished(score);
		return;
	}
	m_loadingCircle->setVisible(true);
	m_updateBtn->setVisible(false);
	setupCommentsBrowser(nullptr);
	GameLevelManager::sharedState()->getGJUserInfo(m_accountID);
}

void ProfilePage::updateUserScoreFailed()
{
	m_loadingCircle->setVisible(false);
	m_updateBtn->setVisible(m_ownProfile);
	m_errorLabel->setVisible(true);
}

void ProfilePage::commentUploadFinished(int accountID)
{
	if (GJAccountManager::sharedState()->getAccountID() != accountID)
		return;
	m_itemCount = 0;
	loadPage(0);
}

void ProfilePage::commentUploadFailed(int accountID)
{
	if (GJAccountManager::sharedState()->getAccountID() != accountID)
		return;
	FLAlertLayer::create(nullptr, "Failed", "Comment upload failed. Please try again later.", "OK", nullptr)->show();
}

void ProfilePage::commentDeleteFailed(int accountID, int commentID)
{
	if (GJAccountManager::sharedState()->getAccountID() != accountID)
		return;
	FLAlertLayer::create(nullptr, "Failed", "Comment delete failed. Please try again later.", "OK", nullptr)->show();

	CCArray* comments = GameLevelManager::sharedState()->getStoredOnlineLevels(m_commentKey.c_str());
	if (!comments)
		return;
	for (unsigned int i = 0; i < comments->count(); i++) {
		GJComment* comment = static_cast<GJComment*>(comments->objectAtIndex(i));
		if (comment->getCommentID() == commentID) {
			comment->setDeleted(false);
			loadPage(m_page);
			return;
		}
	}
}

void ProfilePage::onComment(CCObject* sender)
{
	int timeLeft = GameLevelManager::sharedState()->getTimeLeft("acc_comment", 30.0f);
	if ((unsigned int)(timeLeft - 1) <= 29) {
		FLAlertLayer::create(nullptr, "Too fast", CCString::createWithFormat("Please wait %i seconds before posting a new update!", timeLeft)->getCString(), "OK", nullptr, 300.0f)->show();
		return;
	}
	ShareCommentLayer::create("Post Update", 140, CommentType::Account, 0)->show();
}

void ProfilePage::onFollow(CCObject* sender)
{
	GameManager::sharedState()->reportAchievementWithID("geometry.ach.followCreator", 100, false);

	char const* frame;
	if (GameLevelManager::sharedState()->isFollowingUser(m_accountID)) {
		GameLevelManager::sharedState()->unfollowUser(m_accountID);
		frame = "gj_heartOff_001.png";
	} else {
		int followed = GameLevelManager::sharedState()->getFollowedUsersDict()->count();
		float percent = floorf((float)(followed + 1) / 10.0f * 100.0f);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.followCreator02", (int)percent, false);
		if (followed > 99) {
			FLAlertLayer::create(nullptr, "Max Followed", CCString::createWithFormat("You can only follow <cy>%i</c> users at the same time.", 100)->getCString(), "OK", nullptr)->show();
			return;
		}
		GameLevelManager::sharedState()->followUser(m_accountID);
		frame = "gj_heartOn_001.png";
	}
	static_cast<CCSprite*>(m_followBtn->getNormalImage())->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(frame));
}

void ProfilePage::onFriend(CCObject* sender)
{
	if (GJAccountManager::sharedState()->getAccountID() <= 0) {
		showNoAccountError();
		return;
	}

	GJFriendStatus status = m_score->getFriendStatus();
	if (status == GJFriendStatus::None) {
		ShareCommentLayer::create("Friend request", 140, (CommentType)2, m_accountID)->show(); // TODO: name CommentType 2 (friend request text)
	} else if (status == GJFriendStatus::OutgoingRequest) {
		FLAlertLayer* alert = FLAlertLayer::create(this, "Cancel friend request", "Are you sure you want to remove this friend request?", "Back", "Remove", 380.0f, false, 0.0f);
		alert->setTag(1);
		alert->getBtn2()->updateBGImage("GJ_button_06.png");
		alert->show();
	} else if (status == GJFriendStatus::IncomingRequest) {
		GJFriendRequest* request = GameLevelManager::sharedState()->friendRequestFromAccountID(m_score->getAccountID());
		m_score->setIsNewRelation(false);
		FriendRequestPopup::create(request)->show();
	} else if (status == GJFriendStatus::Friend) {
		FLAlertLayer* alert = FLAlertLayer::create(this, "Unfriend", "Are you sure you want to remove this friend?", "Back", "Unfriend", 380.0f, false, 0.0f);
		alert->setTag(2);
		alert->getBtn2()->updateBGImage("GJ_button_06.png");
		alert->show();
	}
}

void ProfilePage::onBlockUser(CCObject* sender)
{
	if (GJAccountManager::sharedState()->getAccountID() <= 0) {
		showNoAccountError();
		return;
	}
	std::string name = m_score->getUserName();
	FLAlertLayer* alert = FLAlertLayer::create(this, "Confirm Block",
		CCString::createWithFormat("Are you sure you want to block <cg>%s</c>?\n<cg>%s</c> will no longer be able to:\n- <cy>View your profile</c>\n- <cl>Send messages</c>\n- <cp>Send friend requests</c>\n- <cr>Messages from this user will be removed</c>", name.c_str(), name.c_str())->getCString(),
		"Back", "Block", 380.0f, false, 0.0f);
	alert->getBtn2()->updateBGImage("GJ_button_06.png");
	alert->setTag(3);
	alert->show();
}

void ProfilePage::blockUser()
{
	if (GameLevelManager::sharedState()->blockUser(m_score->getAccountID())) {
		m_uploadPopup = UploadActionPopup::create(this, "Blocking user...");
		m_uploadPopup->show();
	}
}

void ProfilePage::FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked)
{
	if (!button2Clicked)
		return;

	if (layer->getTag() == 1) {
		GameLevelManager::sharedState()->setUActionDelegate(this);
		if (GameLevelManager::sharedState()->deleteSentFriendRequest(m_accountID)) {
			m_uploadPopup = UploadActionPopup::create(this, "Removing Friend Request...");
			m_uploadPopup->show();
		}
	} else if (layer->getTag() == 2) {
		GameLevelManager::sharedState()->setUActionDelegate(this);
		if (GameLevelManager::sharedState()->removeFriend(m_accountID)) {
			m_uploadPopup = UploadActionPopup::create(this, "Removing Friend...");
			m_uploadPopup->show();
		}
	} else if (layer->getTag() == 3) {
		GameLevelManager::sharedState()->setUActionDelegate(this);
		blockUser();
	}
}

void ProfilePage::onClosePopup(UploadActionPopup* popup)
{
	popup->closePopup();
	if (m_uploadPopup == popup)
		m_uploadPopup = nullptr;
}

void ProfilePage::uploadActionFinished(int id, int type)
{
	if (m_accountID != id || !m_uploadPopup)
		return;
	std::string message = "Unknown action finished";
	if (type == (int)GJHttpType::DeleteFriendRequest)
		message = "Request removed";
	else if (type == (int)GJHttpType::RemoveFriend)
		message = "Friend removed";
	else if (type == (int)GJHttpType::BlockUser)
		message = "User blocked";
	m_uploadPopup->showSuccessMessage(message);
}

void ProfilePage::uploadActionFailed(int id, int type)
{
	if (m_accountID != id || !m_uploadPopup)
		return;
	m_uploadPopup->showFailMessage("Failed. Please try again later.");
}

void ProfilePage::onFriends(CCObject* sender)
{
	FriendsProfilePage::create(UserListType::Friends)->show();
	onClose(nullptr);
}

void ProfilePage::onMessages(CCObject* sender)
{
	MessagesProfilePage::create(false)->show();
	onClose(nullptr);
}

void ProfilePage::onRequests(CCObject* sender)
{
	FRequestProfilePage::create(false)->show();
	onClose(nullptr);
}

void ProfilePage::onSettings(CCObject* sender)
{
	GJAccountSettingsLayer::create(m_accountID)->show();
}

void ProfilePage::onSendMessage(CCObject* sender)
{
	if (GJAccountManager::sharedState()->getAccountID() <= 0) {
		showNoAccountError();
		return;
	}
	GJWriteMessagePopup::create(m_accountID, 0)->show();
}

void ProfilePage::onMyLevels(CCObject* sender)
{
	if (m_ownProfile) {
		CCDirector::sharedDirector()->pushScene(CCTransitionFade::create(0.5f, LevelBrowserLayer::scene(GJSearchObject::create((SearchType)98)))); // TODO: name SearchType 98 (own online levels)
		return;
	}
	if (CCDirector::sharedDirector()->getIsTransitioning())
		return;
	if (CCDirector::sharedDirector()->getRunningScene()->getObjType() != CCObjectType::MenuLayer) {
		if (CCDirector::sharedDirector()->getSceneReference())
			CCDirector::sharedDirector()->popToSceneInStack(CCDirector::sharedDirector()->getSceneReference());
		else
			CCDirector::sharedDirector()->setSceneReference(CCDirector::sharedDirector()->getRunningScene());
	}
	int userID = GameLevelManager::sharedState()->userIDForAccountID(m_accountID);
	// SearchType 5 has no name in GJSearchObject.h yet (geode: UsersLevels)
	GJSearchObject* search = GJSearchObject::create((SearchType)5, CCString::createWithFormat("%i", userID)->getCString());
	CCDirector::sharedDirector()->pushScene(CCTransitionFade::create(0.5f, LevelBrowserLayer::scene(search)));
}

void ProfilePage::onUpdate(CCObject* sender)
{
	int timeLeft = GameLevelManager::sharedState()->getTimeLeft("upd_profile", 5.0f);
	if ((unsigned int)(timeLeft - 1) <= 4)
		return;

	GameLevelManager::sharedState()->makeTimeStamp("upd_profile");
	GameLevelManager::sharedState()->resetStoredUserInfo(GJAccountManager::sharedState()->getAccountID());
	GameLevelManager::sharedState()->resetAccountComments(GJAccountManager::sharedState()->getAccountID());
	GameLevelManager::sharedState()->invalidateMessages(true, false);
	GameLevelManager::sharedState()->invalidateMessages(false, false);
	GameLevelManager::sharedState()->invalidateRequests(true, false);
	GameLevelManager::sharedState()->invalidateRequests(false, false);
	GameLevelManager::sharedState()->invalidateUserList(UserListType::Friends, false);
	GameLevelManager::sharedState()->invalidateUserList(UserListType::Blocked, false);

	if (m_score) {
		CCSize winSize = CCDirector::sharedDirector()->getWinSize();
		m_loadingCircle->getCircle()->setPosition(ccp(winSize.width * 0.5f - 220.0f + 10.0f, winSize.height * 0.5f - 145.0f + 10.0f + 1.0f));
		m_loadingCircle->getCircle()->setScale(0.8f);
	}

	m_errorLabel->setVisible(false);
	m_loadingCircle->setVisible(true);
	m_updateBtn->setVisible(false);
	GameLevelManager::sharedState()->getGJUserInfo(m_accountID);
}

void ProfilePage::onYouTube(CCObject* sender)
{
	if (!m_score || m_score->getYtUsername().size() == 0)
		return;
	std::string url = "https://www.youtube.com/channel/";
	url.append(m_score->getYtUsername().c_str());
	CCApplication::sharedApplication()->openURL(url.c_str());
}

void ProfilePage::loadPageFromUserInfo(GJUserScore* score)
{
	if (m_score) {
		m_score->release();
		m_score = nullptr;
	}

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCObject* obj;
	CCARRAY_FOREACH(m_pageObjects, obj) {
		static_cast<CCNode*>(obj)->removeFromParent();
	}
	m_pageObjects->removeAllObjects();

	if (!score)
		return;
	m_score = score;
	m_score->retain();

	if (m_score->getFriendStatus() == GJFriendStatus::Blocked)
		return;

	// stats row: icons first, labels right-aligned in front of them
	bool hasLevels = m_score->getLevels() > 0;
	float gap = hasLevels ? 78.0f : 80.0f;
	float startX = winSize.width * 0.5f - (hasLevels ? 125.0f : 100.0f);
	float statsY = winSize.height * 0.5f + 85.0f;

	CCSprite* starsIcon = CCSprite::createWithSpriteFrameName("GJ_starsIcon_001.png");
	m_internalLayer->addChild(starsIcon, 2);
	starsIcon->setPosition(ccp(startX, statsY));
	starsIcon->setScale(1.0f);
	m_pageObjects->addObject(starsIcon);

	CCSprite* coinsIcon = CCSprite::createWithSpriteFrameName("GJ_coinsIcon_001.png");
	m_internalLayer->addChild(coinsIcon, 2);
	coinsIcon->setPosition(starsIcon->getPosition() + ccp(gap, 0.0f));
	coinsIcon->setScale(1.0f);
	m_pageObjects->addObject(coinsIcon);

	CCSprite* userCoinsIcon = CCSprite::createWithSpriteFrameName("GJ_coinsIcon2_001.png");
	m_internalLayer->addChild(userCoinsIcon, 2);
	userCoinsIcon->setPosition(coinsIcon->getPosition() + ccp(gap, 0.0f));
	userCoinsIcon->setScale(1.0f);
	m_pageObjects->addObject(userCoinsIcon);

	CCSprite* demonsIcon = CCSprite::createWithSpriteFrameName("GJ_demonIcon_001.png");
	m_internalLayer->addChild(demonsIcon, 2);
	demonsIcon->setPosition(userCoinsIcon->getPosition() + ccp(gap, 0.0f));
	demonsIcon->setScale(1.0f);
	m_pageObjects->addObject(demonsIcon);

	CCSprite* levelsIcon = nullptr;
	float labelWidth = 60.0f;
	if (hasLevels) {
		levelsIcon = CCSprite::createWithSpriteFrameName("GJ_hammerIcon_001.png");
		m_internalLayer->addChild(levelsIcon, 2);
		levelsIcon->setPosition(demonsIcon->getPosition() + ccp(gap, 0.0f));
		levelsIcon->setScale(1.0f);
		m_pageObjects->addObject(levelsIcon);
		labelWidth = 50.0f;
	}

	CCLabelBMFont* starsLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", m_score->getStars())->getCString(), "bigFont.fnt");
	m_internalLayer->addChild(starsLabel, 2);
	starsLabel->setAnchorPoint(ccp(1.0f, 0.5f));
	starsLabel->setPosition(starsIcon->getPosition() + ccp(-16.0f, 0.0f));
	starsLabel->setScale(0.6f);
	starsLabel->limitLabelWidth(labelWidth, 0.6f, 0.0f);
	m_pageObjects->addObject(starsLabel);

	CCLabelBMFont* coinsLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", m_score->getCoins())->getCString(), "bigFont.fnt");
	m_internalLayer->addChild(coinsLabel, 2);
	coinsLabel->setAnchorPoint(ccp(1.0f, 0.5f));
	coinsLabel->setPosition(coinsIcon->getPosition() + ccp(-16.0f, 0.0f));
	coinsLabel->setScale(0.6f);
	coinsLabel->limitLabelWidth(labelWidth, 0.6f, 0.0f);
	m_pageObjects->addObject(coinsLabel);

	CCLabelBMFont* userCoinsLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", m_score->getUserCoins())->getCString(), "bigFont.fnt");
	m_internalLayer->addChild(userCoinsLabel, 2);
	userCoinsLabel->setAnchorPoint(ccp(1.0f, 0.5f));
	userCoinsLabel->setPosition(userCoinsIcon->getPosition() + ccp(-16.0f, 0.0f));
	userCoinsLabel->setScale(0.6f);
	userCoinsLabel->limitLabelWidth(labelWidth, 0.6f, 0.0f);
	m_pageObjects->addObject(userCoinsLabel);

	CCLabelBMFont* demonsLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", m_score->getDemons())->getCString(), "bigFont.fnt");
	m_internalLayer->addChild(demonsLabel, 2);
	demonsLabel->setAnchorPoint(ccp(1.0f, 0.5f));
	demonsLabel->setPosition(demonsIcon->getPosition() + ccp(-16.0f, 0.0f));
	demonsLabel->setScale(0.6f);
	demonsLabel->limitLabelWidth(labelWidth, 0.6f, 0.0f);
	m_pageObjects->addObject(demonsLabel);

	if (hasLevels) {
		CCLabelBMFont* levelsLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", m_score->getLevels())->getCString(), "bigFont.fnt");
		m_internalLayer->addChild(levelsLabel, 2);
		levelsLabel->setAnchorPoint(ccp(1.0f, 0.5f));
		levelsLabel->setPosition(levelsIcon->getPosition() + ccp(-16.0f, 0.0f));
		levelsLabel->setScale(0.6f);
		levelsLabel->limitLabelWidth(labelWidth, 0.6f, 0.0f);
		m_pageObjects->addObject(levelsLabel);
	}

	// icon row: cube, ship, ball, ufo, wave, robot
	CCPoint iconsPos = ccp(winSize.width * 0.5f, winSize.height * 0.5f + 40.0f);
	bool glow = m_score->getGlow();
	ccColor3B color1 = GameManager::sharedState()->colorForIdx(m_score->getColor1());
	ccColor3B color2 = GameManager::sharedState()->colorForIdx(m_score->getColor2());
	for (int i = 0; i < 6; i++) {
		int iconID;
		IconType iconType;
		switch (i) {
		case 1: iconID = m_score->getShip(); iconType = IconType::Ship; break;
		case 2: iconID = m_score->getBall(); iconType = IconType::Ball; break;
		case 3: iconID = m_score->getBird(); iconType = IconType::UFO; break;
		case 4: iconID = m_score->getDart(); iconType = IconType::Dart; break;
		case 5: iconID = m_score->getRobot(); iconType = IconType::Robot; break;
		default: iconID = m_score->getAccIcon(); iconType = IconType::Cube; break;
		}
		SimplePlayer* player = SimplePlayer::create(iconID);
		m_internalLayer->addChild(player, 10);
		player->setPosition(iconsPos + ccp((float)i * 56.0f - 140.0f, 0.0f));
		player->setColor(color1);
		player->setSecondColor(color2);
		player->setUseGlow(glow);
		player->updatePlayerFrame(iconID, iconType);
		player->updateColors();
		m_pageObjects->addObject(player);
	}

	if (m_score->getYtUsername().size() != 0) {
		CCPoint ytPos = ccp(winSize.width * 0.5f + 220.0f - 22.0f, winSize.height * 0.5f + 145.0f - 22.0f);
		CCMenuItemSpriteExtra* ytBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("gj_ytIcon_001.png"), nullptr, this, menu_selector(ProfilePage::onYouTube));
		m_buttonMenu->addChild(ytBtn);
		ytBtn->setPosition(m_buttonMenu->convertToNodeSpace(m_internalLayer->convertToWorldSpace(ytPos)));
		m_pageObjects->addObject(ytBtn);

		CCSprite* ytTxt = CCSprite::createWithSpriteFrameName("GJ_youtubeTxt_001.png");
		m_internalLayer->addChild(ytTxt, 2);
		ytTxt->setPosition(ytPos + ccp(-60.0f, 0.0f));
		m_pageObjects->addObject(ytTxt);
	}

	if (m_score->getGlobalRank() > 0) {
		int rank = m_score->getGlobalRank();
		char const* rankFrame;
		if (rank == 1)
			rankFrame = "rankIcon_1_001.png";
		else if (rank <= 10)
			rankFrame = "rankIcon_top10_001.png";
		else if (rank <= 50)
			rankFrame = "rankIcon_top50_001.png";
		else if (rank <= 100)
			rankFrame = "rankIcon_top100_001.png";
		else if (rank <= 200)
			rankFrame = "rankIcon_top200_001.png";
		else if (rank <= 500)
			rankFrame = "rankIcon_top500_001.png";
		else if (rank <= 1000)
			rankFrame = "rankIcon_top1000_001.png";
		else
			rankFrame = "rankIcon_all_001.png";

		CCPoint rankPos = ccp(winSize.width * 0.5f - 164.0f, winSize.height * 0.5f + 123.0f);
		CCSprite* rankIcon = CCSprite::createWithSpriteFrameName(rankFrame);
		m_internalLayer->addChild(rankIcon, 10);
		rankIcon->setPosition(rankPos);
		m_pageObjects->addObject(rankIcon);

		CCSprite* rankTxt = CCSprite::createWithSpriteFrameName("gj_globalRankTxt_001.png");
		m_internalLayer->addChild(rankTxt, 10);
		rankTxt->setPosition(rankPos + ccp(40.0f, 6.0f));
		m_pageObjects->addObject(rankTxt);

		CCLabelBMFont* rankLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", rank)->getCString(), "chatFont.fnt");
		m_internalLayer->addChild(rankLabel, 10);
		rankLabel->setPosition(rankPos + ccp(40.0f, -6.0f));
		rankLabel->setScale(0.6f);
		m_pageObjects->addObject(rankLabel);
	}

	if (m_ownProfile) {
		GameLevelManager::sharedState()->setCommentUpDelegate(this);

		CCArray* buttons = CCArray::create();

		CCSprite* messagesSpr = CCSprite::createWithSpriteFrameName("accountBtn_messages_001.png");
		CCMenuItemSpriteExtra* messagesBtn = CCMenuItemSpriteExtra::create(messagesSpr, nullptr, this, menu_selector(ProfilePage::onMessages));
		messagesBtn->setSizeMult(1.1f);
		m_buttonMenu->addChild(messagesBtn);
		buttons->addObject(messagesBtn);
		m_pageObjects->addObject(messagesBtn);

		CCSprite* friendsSpr = CCSprite::createWithSpriteFrameName("accountBtn_friends_001.png");
		CCMenuItemSpriteExtra* friendsBtn = CCMenuItemSpriteExtra::create(friendsSpr, nullptr, this, menu_selector(ProfilePage::onFriends));
		friendsBtn->setSizeMult(1.1f);
		m_buttonMenu->addChild(friendsBtn);
		buttons->addObject(friendsBtn);
		m_pageObjects->addObject(friendsBtn);

		CCSprite* requestsSpr = CCSprite::createWithSpriteFrameName("accountBtn_requests_001.png");
		CCMenuItemSpriteExtra* requestsBtn = CCMenuItemSpriteExtra::create(requestsSpr, nullptr, this, menu_selector(ProfilePage::onRequests));
		requestsBtn->setSizeMult(1.1f);
		m_buttonMenu->addChild(requestsBtn);
		buttons->addObject(requestsBtn);
		m_pageObjects->addObject(requestsBtn);

		CCMenuItemSpriteExtra* settingsBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("accountBtn_settings_001.png"), nullptr, this, menu_selector(ProfilePage::onSettings));
		settingsBtn->setSizeMult(1.1f);
		m_buttonMenu->addChild(settingsBtn);
		buttons->addObject(settingsBtn);
		m_pageObjects->addObject(settingsBtn);

		GameToolbox::alignItemsHorisontally(buttons, 30.0f, m_buttonMenu->convertToNodeSpace(m_internalLayer->convertToWorldSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 145.0f + 10.0f))));

		// red count bubbles: new messages, new friends, new requests
		for (int i = 0; i < 3; i++) {
			int count;
			CCSprite* target;
			if (i == 1) {
				count = m_score->getNewFriends();
				target = friendsSpr;
			} else if (i == 2) {
				count = m_score->getNewRequests();
				target = requestsSpr;
			} else {
				count = m_score->getNewMessages();
				target = messagesSpr;
			}
			if (count <= 0)
				continue;

			float labelOffset = 0.0f;
			if (count == 1)
				labelOffset = -0.5f;

			CCSprite* bubble = CCSprite::createWithSpriteFrameName("d_ball_01_001.png");
			bubble->setColor(ccc3(255, 0, 0));
			bubble->setScale(0.6f);
			CCLabelBMFont* countLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", count)->getCString(), "bigFont.fnt");
			countLabel->limitLabelWidth(28.0f, 0.8f, 0.0f);
			bubble->addChild(countLabel);
			countLabel->setPosition(bubble->convertToNodeSpace(CCPointZero) + ccp(labelOffset, 1.0f));
			target->addChild(bubble, 1);
			bubble->setPosition(ccp(38.0f, 38.0f));
		}

		CCMenuItemSpriteExtra* chatBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_chatBtn_001.png"), nullptr, this, menu_selector(ProfilePage::onComment));
		chatBtn->setSizeMult(1.5f);
		m_buttonMenu->addChild(chatBtn);
		chatBtn->setPosition(m_buttonMenu->convertToNodeSpace(m_internalLayer->convertToWorldSpace(ccp(winSize.width * 0.5f + 220.0f - 10.0f, winSize.height * 0.5f - 145.0f + 10.0f + 1.0f))));
		m_pageObjects->addObject(chatBtn);
		return;
	}

	if (GJAccountManager::sharedState()->getAccountID() == m_accountID)
		return;
	if (m_score->getFriendStatus() == GJFriendStatus::Blocked)
		return;

	CCArray* buttons = CCArray::create();

	// message setting: 0 all, 1 friends only, 2 none
	int messageSetting = m_score->getMessageSetting();
	if (messageSetting != 2 && (messageSetting != 1 || m_score->getFriendStatus() == GJFriendStatus::Friend)) {
		CCSprite* messageSpr = CCSprite::createWithSpriteFrameName("accountBtn_messages_001.png");
		messageSpr->setScale(0.75f);
		CCMenuItemSpriteExtra* messageBtn = CCMenuItemSpriteExtra::create(messageSpr, nullptr, this, menu_selector(ProfilePage::onSendMessage));
		messageBtn->setSizeMult(1.2f);
		m_buttonMenu->addChild(messageBtn);
		buttons->addObject(messageBtn);
		m_pageObjects->addObject(messageBtn);
	}

	// friend request setting 1: only when already related
	if (m_score->getFriendReqSetting() != 1 || m_score->getFriendStatus() != GJFriendStatus::None) {
		GJFriendStatus status = m_score->getFriendStatus();
		char const* friendFrame;
		if (status == GJFriendStatus::IncomingRequest)
			friendFrame = "accountBtn_pendingRequest_001.png";
		else if (status == GJFriendStatus::OutgoingRequest)
			friendFrame = "accountBtn_pending_001.png";
		else if (status == GJFriendStatus::Friend)
			friendFrame = "accountBtn_removeFriend_001.png";
		else
			friendFrame = "accountBtn_requests_001.png";
		CCSprite* friendSpr = CCSprite::createWithSpriteFrameName(friendFrame);
		friendSpr->setScale(0.75f);
		CCMenuItemSpriteExtra* friendBtn = CCMenuItemSpriteExtra::create(friendSpr, nullptr, this, menu_selector(ProfilePage::onFriend));
		friendBtn->setSizeMult(1.2f);
		m_buttonMenu->addChild(friendBtn);
		buttons->addObject(friendBtn);
		m_pageObjects->addObject(friendBtn);
	}

	CCSprite* blockSpr = CCSprite::createWithSpriteFrameName("accountBtn_blocked_001.png");
	blockSpr->setScale(0.75f);
	CCMenuItemSpriteExtra* blockBtn = CCMenuItemSpriteExtra::create(blockSpr, nullptr, this, menu_selector(ProfilePage::onBlockUser));
	blockBtn->setSizeMult(1.2f);
	m_buttonMenu->addChild(blockBtn);
	buttons->addObject(blockBtn);
	m_pageObjects->addObject(blockBtn);

	GameToolbox::alignItemsHorisontally(buttons, 12.0f, m_buttonMenu->convertToNodeSpace(m_internalLayer->convertToWorldSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 123.0f))));

	CCPoint levelsPos = ccp(winSize.width * 0.5f + 220.0f - 22.0f, winSize.height * 0.5f - 145.0f + 22.0f);
	CCSprite* myLevelsSpr = CCSprite::createWithSpriteFrameName("accountBtn_myLevels_001.png");
	myLevelsSpr->setScale(0.75f);
	CCMenuItemSpriteExtra* myLevelsBtn = CCMenuItemSpriteExtra::create(myLevelsSpr, nullptr, this, menu_selector(ProfilePage::onMyLevels));
	myLevelsBtn->setSizeMult(1.2f);
	m_buttonMenu->addChild(myLevelsBtn);
	buttons->addObject(myLevelsBtn);
	m_pageObjects->addObject(myLevelsBtn);
	myLevelsBtn->setPosition(m_buttonMenu->convertToNodeSpace(m_internalLayer->convertToWorldSpace(levelsPos)));

	CCSprite* myLevelsTxt = CCSprite::createWithSpriteFrameName("GJ_myLevelsTxt_001.png");
	m_internalLayer->addChild(myLevelsTxt, 2);
	myLevelsTxt->setPosition(levelsPos + ccp(-60.0f, 0.0f));
	m_pageObjects->addObject(myLevelsTxt);
}
