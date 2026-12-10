#include "FRequestProfilePage.h"
#include "GameLevelManager.h"
#include "GJAccountManager.h"
#include "GJUserScore.h"
#include "GJCommentListLayer.h"
#include "CustomListView.h"
#include "LoadingCircle.h"
#include "ButtonSprite.h"
#include "ProfilePage.h"
#include "GJHttpResult.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "RT_COCOS/CCMenuItemToggler.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x413e30)
FRequestProfilePage::FRequestProfilePage()
{
	m_sent = false;
	m_pageLabel = nullptr;
	m_errorLabel = nullptr;
	m_listLayer = nullptr;
	m_loadingCircle = nullptr;
	m_uploadPopup = nullptr;
	m_unk1f4 = nullptr;
	m_nextBtn = nullptr;
	m_prevBtn = nullptr;
	m_itemCount = 0;
	m_pageStartIdx = 0;
	m_pageEndIdx = 0;
	m_page = 0;
	m_allToggled = false;
}

FRequestProfilePage::~FRequestProfilePage()
{
	if (GameLevelManager::sharedState()->getFRequestDelegate() == this)
		GameLevelManager::sharedState()->setFRequestDelegate(nullptr);
	CC_SAFE_RELEASE(m_loadingCircle);
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
}

FRequestProfilePage* FRequestProfilePage::create(bool sent)
{
	FRequestProfilePage* pRet = new FRequestProfilePage();
	if (pRet && pRet->init(sent)) {
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

bool FRequestProfilePage::init(bool sent)
{
	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);
	if (!initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	setTouchEnabled(true);
	setKeypadEnabled(true);
	m_showInstant = true;
	m_sent = sent;

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0.0f, 0.0f, 80.0f, 80.0f));
	bg->setOpacity(255);
	bg->setContentSize(CCSize(440.0f, 290.0f));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	CCLabelBMFont* titleLabel = CCLabelBMFont::create(m_sent ? "Sent Requests" : "Friend Requests", "bigFont.fnt");
	m_internalLayer->addChild(titleLabel, 20);
	titleLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 145.0f - 17.0f));
	titleLabel->limitLabelWidth(185.0f, 0.8f, 0.0f);

	CCLabelBMFont* hintLabel = CCLabelBMFont::create("Tap on a user to view their profile", "chatFont.fnt");
	m_internalLayer->addChild(hintLabel, 10);
	hintLabel->setPosition(titleLabel->getPosition() + ccp(0.0f, -20.0f));
	hintLabel->setScale(0.6f);

	m_pageLabel = CCLabelBMFont::create(" ", "goldFont.fnt");
	m_internalLayer->addChild(m_pageLabel, 20);
	m_pageLabel->setAnchorPoint(ccp(1.0f, 0.5f));
	m_pageLabel->setPosition(ccp(winSize.width * 0.5f + 220.0f - 10.0f, winSize.height * 0.5f + 145.0f - 20.0f));

	m_controlTouchID = -1;

	CCMenuItemSpriteExtra* closeBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_backBtn_001.png"), nullptr, this, menu_selector(FRequestProfilePage::onClose));
	closeBtn->setSizeMult(2.0f);
	m_buttonMenu = CCMenu::create(closeBtn, nullptr);
	m_buttonMenu->setPosition(ccp(winSize.width * 0.5f - 220.0f + 10.0f, winSize.height * 0.5f + 145.0f - 10.0f));
	m_internalLayer->addChild(m_buttonMenu, 10);

	m_loadingCircle = LoadingCircle::create();
	m_loadingCircle->setTargetScene(m_internalLayer);
	m_loadingCircle->setDarkOverlay(false);
	m_loadingCircle->retain();
	m_loadingCircle->show();
	m_loadingCircle->setVisible(false);
	m_loadingCircle->getCircle()->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	if (!m_sent) {
		CCMenuItemSpriteExtra* sentBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("accountBtn_pending_001.png"), nullptr, this, menu_selector(FRequestProfilePage::onSentRequests));
		m_buttonMenu->addChild(sentBtn);
		sentBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f + 220.0f - 10.0f, winSize.height * 0.5f + 145.0f - 10.0f)));
	}

	if (!sent) {
		ButtonSprite* deleteSpr = ButtonSprite::create(CCSprite::createWithSpriteFrameName("edit_delBtn_001.png"), 34, 0, 36.0f, 1.0f, true, "GJ_button_04.png", false);
		deleteSpr->setScale(0.7f);
		CCMenuItemSpriteExtra* deleteBtn = CCMenuItemSpriteExtra::create(deleteSpr, nullptr, this, menu_selector(FRequestProfilePage::onDeleteSelected));
		m_buttonMenu->addChild(deleteBtn);
		CCPoint deletePos = ccp(winSize.width * 0.5f - 220.0f + 20.0f, winSize.height * 0.5f - 145.0f + 21.0f);
		deleteBtn->setPosition(m_buttonMenu->convertToNodeSpace(deletePos));

		CCSprite* checkOn = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
		CCSprite* checkOff = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");
		checkOn->setScale(0.7f);
		checkOff->setScale(0.7f);
		CCMenuItemToggler* toggleAllBtn = CCMenuItemToggler::create(checkOff, checkOn, this, menu_selector(FRequestProfilePage::onToggleAllObjects));
		m_buttonMenu->addChild(toggleAllBtn);
		toggleAllBtn->setPosition(deleteBtn->getPosition() + ccp(46.0f, 0.0f));
		toggleAllBtn->setSizeMult(1.1f);

		CCLabelBMFont* allLabel = CCLabelBMFont::create("All", "goldFont.fnt");
		m_internalLayer->addChild(allLabel, 10);
		allLabel->setPosition(deletePos + ccp(80.0f, 0.0f));
		allLabel->setScale(0.6f);
	}

	m_errorLabel = CCLabelBMFont::create("Something went wrong...", "goldFont.fnt");
	m_internalLayer->addChild(m_errorLabel, 10);
	m_errorLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));
	m_errorLabel->setScale(0.6f);
	m_errorLabel->setVisible(false);

	CCSprite* prevSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
	prevSpr->setScale(0.8f);
	m_prevBtn = CCMenuItemSpriteExtra::create(prevSpr, nullptr, this, menu_selector(FRequestProfilePage::onPrevPage));
	m_buttonMenu->addChild(m_prevBtn);
	m_prevBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f - 195.0f, winSize.height * 0.5f)));
	m_prevBtn->setSizeMult(2.0f);

	CCSprite* nextSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
	nextSpr->setFlipX(true);
	nextSpr->setScale(0.8f);
	m_nextBtn = CCMenuItemSpriteExtra::create(nextSpr, nullptr, this, menu_selector(FRequestProfilePage::onNextPage));
	m_buttonMenu->addChild(m_nextBtn);
	m_nextBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f + 195.0f, winSize.height * 0.5f)));
	m_nextBtn->setSizeMult(2.0f);

	m_prevBtn->setVisible(false);
	m_nextBtn->setVisible(false);

	GameLevelManager::sharedState()->setFRequestDelegate(this);

	m_updateBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_updateBtn_001.png"), nullptr, this, menu_selector(FRequestProfilePage::onUpdate));
	m_updateBtn->setSizeMult(1.5f);
	m_buttonMenu->addChild(m_updateBtn);
	m_updateBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f + 220.0f - 10.0f, winSize.height * 0.5f - 145.0f + 10.0f + 1.0f)));
	m_updateBtn->setVisible(false);

	loadPage(0);
	return true;
}

void FRequestProfilePage::registerWithTouchDispatcher()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, -500, true);
}

void FRequestProfilePage::keyBackClicked()
{
	onClose(nullptr);
}

void FRequestProfilePage::onClose(CCObject* sender)
{
	untoggleAll();
	if (m_sent) {
		FRequestProfilePage::create(false)->show();
	} else {
		ProfilePage* page = ProfilePage::create(GJAccountManager::sharedState()->getAccountID(), true);
		page->setShowInstant(true);
		page->show();
	}
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

void FRequestProfilePage::onSentRequests(CCObject* sender)
{
	untoggleAll();
	FRequestProfilePage::create(true)->show();
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

void FRequestProfilePage::onClosePopup(UploadActionPopup* popup)
{
	popup->closePopup();
	if (m_uploadPopup == popup)
		m_uploadPopup = nullptr;
}

void FRequestProfilePage::onUpdate(CCObject* sender)
{
	int timeLeft = GameLevelManager::sharedState()->getTimeLeft("upd_requests", 5.0f);
	if ((unsigned int)(timeLeft - 1) <= 4)
		return;

	GameLevelManager::sharedState()->makeTimeStamp("upd_requests");
	GameLevelManager::sharedState()->invalidateRequests(m_sent, true);
}

void FRequestProfilePage::onToggleAllObjects(CCObject* sender)
{
	m_allToggled = !m_allToggled;
	CCArray* requests = GameLevelManager::sharedState()->getStoredOnlineLevels(m_key.c_str());
	if (!requests || requests->count() == 0)
		return;

	CCObject* obj;
	CCARRAY_FOREACH(requests, obj) {
		static_cast<GJUserScore*>(obj)->setIsToggled(m_allToggled);
	}
	// TODO(CustomListView::reloadAll): needed here
	static_cast<CustomListView*>(m_listLayer->getListView())->reloadAll();
}

void FRequestProfilePage::untoggleAll()
{
	CCArray* requests = GameLevelManager::sharedState()->getStoredOnlineLevels(m_key.c_str());
	if (!requests)
		return;

	CCObject* obj;
	CCARRAY_FOREACH(requests, obj) {
		static_cast<GJUserScore*>(obj)->setIsToggled(false);
	}
}

void FRequestProfilePage::uploadActionFinished(int id, int type)
{
	if (!m_uploadPopup)
		return;

	std::string text = "Unknown action finished";
	if (type == (int)GJHttpType::DeleteFriendRequest)
		text = "Requests removed";
	m_uploadPopup->showSuccessMessage(text);
}

void FRequestProfilePage::uploadActionFailed(int id, int type)
{
	if (m_uploadPopup)
		m_uploadPopup->showFailMessage("Failed. Please try again later.");
}

void FRequestProfilePage::onDeleteSelected(CCObject* sender)
{
	CCArray* requests = GameLevelManager::sharedState()->getStoredOnlineLevels(m_key.c_str());
	if (requests) {
		CCObject* obj;
		CCARRAY_FOREACH(requests, obj) {
			if (static_cast<GJUserScore*>(obj)->getIsToggled()) {
				FLAlertLayer* alert = FLAlertLayer::create(this, "Delete", "Are you sure you want to <cr>delete</c> the selected <cg>requests</c>?", "Back", "Delete", 380.0f, false, 0.0f);
				alert->getBtn2()->updateBGImage("GJ_button_06.png");
				alert->setTag(3);
				alert->show();
				return;
			}
		}
	}
	FLAlertLayer::create(nullptr, "Nothing here...", "No requests selected.", "OK", nullptr)->show();
}

void FRequestProfilePage::deleteSelected()
{
	CCArray* requests = GameLevelManager::sharedState()->getStoredOnlineLevels(m_key.c_str());
	if (!requests)
		return;

	CCArray* selected = CCArray::create();
	int newCount = 0;
	CCObject* obj;
	CCARRAY_FOREACH(requests, obj) {
		GJUserScore* score = static_cast<GJUserScore*>(obj);
		if (!score->getIsToggled())
			continue;
		selected->addObject(score);
		if (score->getIsNewRelation()) {
			score->setIsNewRelation(false);
			newCount++;
		}
	}
	if (selected->count() == 0)
		return;

	GameLevelManager::sharedState()->setFRequestDelegate(this);
	GameLevelManager::sharedState()->setUActionDelegate(this);
	if (GameLevelManager::sharedState()->deleteFriendRequests(0, selected, false)) {
		m_uploadPopup = UploadActionPopup::create(this, "Deleting Requests...");
		m_uploadPopup->show();
	}

	if (newCount) {
		GJUserScore* score = GameLevelManager::sharedState()->userInfoForAccountID(GJAccountManager::sharedState()->getAccountID());
		if (score) {
			int newRequests = score->getNewRequests() - newCount;
			if (newRequests < 0)
				newRequests = 0;
			score->setNewRequests(newRequests);
		}
	}
}

void FRequestProfilePage::FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked)
{
	if (button2Clicked && layer->getTag() == 3)
		deleteSelected();
}

bool FRequestProfilePage::isCorrect(char const* key)
{
	return std::string(key) == m_key;
}

void FRequestProfilePage::loadFRequestsFinished(CCArray* requests, char const* key)
{
	if (!isCorrect(key))
		return;

	setupCommentsBrowser(requests);
	m_loadingCircle->setVisible(false);
	m_updateBtn->setVisible(true);
	m_errorLabel->setVisible(false);
}

void FRequestProfilePage::loadFRequestsFailed(char const* key, GJErrorCode error)
{
	if (!isCorrect(key))
		return;

	m_loadingCircle->setVisible(false);
	m_updateBtn->setVisible(true);
	if (error == GJErrorCode::NotFound)
		m_errorLabel->setString("Nothing found");
	else
		m_errorLabel->setString("Something went wrong");
	m_errorLabel->setVisible(true);
}

void FRequestProfilePage::setupCommentsBrowser(CCArray* items)
{
	if (m_listLayer) {
		m_listLayer->removeMeAndCleanup();
		m_listLayer = nullptr;
	}

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CustomListView* listView = nullptr;
	if (items)
		listView = CustomListView::create(items, 196.0f, 340.0f, 0, (BoomListType)(m_sent ? 2 : 16)); // TODO: name BoomListType 2 and 16 (2.011: GJUserCell, GJRequestCell)

	m_listLayer = GJCommentListLayer::create(listView, "Friend Requests", ccc4(191, 114, 62, 255), 340.0f, 196.0f);
	m_internalLayer->addChild(m_listLayer);
	m_listLayer->setPosition(ccp((winSize.width - 340.0f) * 0.5f, (winSize.height - 196.0f) * 0.5f - 10.0f + 5.0f));

	if (m_listLayer->getListView())
		m_buttonMenu->setTouchPriority(m_listLayer->getListView()->getTouchPriority() - 2);
}

void FRequestProfilePage::loadPage(int page)
{
	std::string key = GameLevelManager::sharedState()->getFriendRequestKey(m_sent, page);
	if (m_key.size() != 0 && m_key != key)
		untoggleAll();
	m_key = key;

	m_loadingCircle->setVisible(true);
	m_updateBtn->setVisible(false);
	m_errorLabel->setVisible(false);
	m_prevBtn->setVisible(page > 0);
	m_nextBtn->setVisible(GameLevelManager::sharedState()->getStoredOnlineLevels(m_key.c_str()) != nullptr);

	CCArray* stored = GameLevelManager::sharedState()->getStoredOnlineLevels(m_key.c_str());
	if (stored) {
		setupPageInfo(GameLevelManager::sharedState()->getPageInfo(m_key.c_str()), m_key.c_str());
		loadFRequestsFinished(stored, m_key.c_str());
	} else {
		setupCommentsBrowser(nullptr);
		GameLevelManager::sharedState()->getFriendRequests(m_sent, page, m_itemCount);
	}
	m_page = page;
}

void FRequestProfilePage::onNextPage(CCObject* sender)
{
	loadPage(m_page + 1);
}

void FRequestProfilePage::onPrevPage(CCObject* sender)
{
	loadPage(m_page - 1);
}

void FRequestProfilePage::forceReloadRequests(bool sent)
{
	if (m_sent == sent)
		loadPage(0);
}

void FRequestProfilePage::setupPageInfo(std::string pageInfo, char const* key)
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
	updateLevelsLabel();
	updatePageArrows();
}

void FRequestProfilePage::updatePageArrows()
{
	m_prevBtn->setVisible(m_pageStartIdx != 0);
	m_nextBtn->setVisible(m_pageStartIdx + m_pageEndIdx < m_itemCount);
}

void FRequestProfilePage::updateLevelsLabel()
{
	// empty in 2.011
}
