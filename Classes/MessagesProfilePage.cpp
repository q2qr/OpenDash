#include "MessagesProfilePage.h"
#include "GameLevelManager.h"
#include "GJAccountManager.h"
#include "GJUserScore.h"
#include "GJUserMessage.h"
#include "GJCommentListLayer.h"
#include "CustomListView.h"
#include "LoadingCircle.h"
#include "ButtonSprite.h"
#include "ProfilePage.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "RT_COCOS/CCMenuItemToggler.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x411260)
MessagesProfilePage::MessagesProfilePage()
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

MessagesProfilePage::~MessagesProfilePage()
{
	if (GameLevelManager::sharedState()->getMListDelegate() == this)
		GameLevelManager::sharedState()->setMListDelegate(nullptr);
	if (GameLevelManager::sharedState()->getUActionDelegate() == this)
		GameLevelManager::sharedState()->setUActionDelegate(nullptr);
	CC_SAFE_RELEASE(m_loadingCircle);
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
}

MessagesProfilePage* MessagesProfilePage::create(bool sent)
{
	MessagesProfilePage* pRet = new MessagesProfilePage();
	if (pRet && pRet->init(sent)) {
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

bool MessagesProfilePage::init(bool sent)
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

	CCLabelBMFont* titleLabel = CCLabelBMFont::create(m_sent ? "Sent Messages" : "Messages", "bigFont.fnt");
	m_internalLayer->addChild(titleLabel, 20);
	titleLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 145.0f - 20.0f));
	titleLabel->limitLabelWidth(185.0f, 0.8f, 0.0f);

	m_pageLabel = CCLabelBMFont::create(" ", "goldFont.fnt");
	m_internalLayer->addChild(m_pageLabel, 20);
	m_pageLabel->setAnchorPoint(ccp(1.0f, 0.5f));
	m_pageLabel->setPosition(ccp(winSize.width * 0.5f + 220.0f - 10.0f, winSize.height * 0.5f + 145.0f - 20.0f));

	m_controlTouchID = -1;

	CCMenuItemSpriteExtra* closeBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_backBtn_001.png"), nullptr, this, menu_selector(MessagesProfilePage::onClose));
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
		CCMenuItemSpriteExtra* sentBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("accountBtn_messagessent_001.png"), nullptr, this, menu_selector(MessagesProfilePage::onSentMessages));
		m_buttonMenu->addChild(sentBtn);
		sentBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f + 220.0f - 10.0f, winSize.height * 0.5f + 145.0f - 10.0f)));
	}

	ButtonSprite* deleteSpr = ButtonSprite::create(CCSprite::createWithSpriteFrameName("edit_delBtn_001.png"), 34, 0, 36.0f, 1.0f, true, "GJ_button_04.png", false);
	deleteSpr->setScale(0.7f);
	CCMenuItemSpriteExtra* deleteBtn = CCMenuItemSpriteExtra::create(deleteSpr, nullptr, this, menu_selector(MessagesProfilePage::onDeleteSelected));
	m_buttonMenu->addChild(deleteBtn);
	CCPoint deletePos = ccp(winSize.width * 0.5f - 220.0f + 20.0f, winSize.height * 0.5f - 145.0f + 21.0f);
	deleteBtn->setPosition(m_buttonMenu->convertToNodeSpace(deletePos));

	CCSprite* checkOn = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
	CCSprite* checkOff = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");
	checkOn->setScale(0.7f);
	checkOff->setScale(0.7f);
	m_toggleAllBtn = CCMenuItemToggler::create(checkOff, checkOn, this, menu_selector(MessagesProfilePage::onToggleAllObjects));
	m_buttonMenu->addChild(m_toggleAllBtn);
	m_toggleAllBtn->setPosition(deleteBtn->getPosition() + ccp(46.0f, 0.0f));
	m_toggleAllBtn->setSizeMult(1.1f);

	CCLabelBMFont* allLabel = CCLabelBMFont::create("All", "goldFont.fnt");
	m_internalLayer->addChild(allLabel, 10);
	allLabel->setPosition(deletePos + ccp(80.0f, 0.0f));
	allLabel->setScale(0.6f);

	m_errorLabel = CCLabelBMFont::create("Something went wrong...", "goldFont.fnt");
	m_internalLayer->addChild(m_errorLabel, 10);
	m_errorLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));
	m_errorLabel->setScale(0.6f);
	m_errorLabel->setVisible(false);

	CCSprite* prevSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
	prevSpr->setScale(0.8f);
	m_prevBtn = CCMenuItemSpriteExtra::create(prevSpr, nullptr, this, menu_selector(MessagesProfilePage::onPrevPage));
	m_buttonMenu->addChild(m_prevBtn);
	m_prevBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f - 195.0f, winSize.height * 0.5f)));
	m_prevBtn->setSizeMult(2.0f);

	CCSprite* nextSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
	nextSpr->setFlipX(true);
	nextSpr->setScale(0.8f);
	m_nextBtn = CCMenuItemSpriteExtra::create(nextSpr, nullptr, this, menu_selector(MessagesProfilePage::onNextPage));
	m_buttonMenu->addChild(m_nextBtn);
	m_nextBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f + 195.0f, winSize.height * 0.5f)));
	m_nextBtn->setSizeMult(2.0f);

	m_prevBtn->setVisible(false);
	m_nextBtn->setVisible(false);

	m_updateBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_updateBtn_001.png"), nullptr, this, menu_selector(MessagesProfilePage::onUpdate));
	m_updateBtn->setSizeMult(1.5f);
	m_buttonMenu->addChild(m_updateBtn);
	m_updateBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f + 220.0f - 10.0f, winSize.height * 0.5f - 145.0f + 10.0f + 1.0f)));
	m_updateBtn->setVisible(false);

	loadPage(0);
	return true;
}

void MessagesProfilePage::registerWithTouchDispatcher()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, -500, true);
}

void MessagesProfilePage::keyBackClicked()
{
	onClose(nullptr);
}

void MessagesProfilePage::onClose(CCObject* sender)
{
	untoggleAll();
	if (m_sent) {
		MessagesProfilePage::create(false)->show();
	} else {
		ProfilePage* page = ProfilePage::create(GJAccountManager::sharedState()->getAccountID(), true);
		page->setShowInstant(true);
		page->show();
	}
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

void MessagesProfilePage::onSentMessages(CCObject* sender)
{
	MessagesProfilePage::create(true)->show();
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

void MessagesProfilePage::onClosePopup(UploadActionPopup* popup)
{
	popup->closePopup();
	if (m_uploadPopup == popup)
		m_uploadPopup = nullptr;
}

void MessagesProfilePage::onUpdate(CCObject* sender)
{
	int timeLeft = GameLevelManager::sharedState()->getTimeLeft("upd_messages", 5.0f);
	if ((unsigned int)(timeLeft - 1) <= 4)
		return;

	GameLevelManager::sharedState()->makeTimeStamp("upd_messages");
	GameLevelManager::sharedState()->invalidateMessages(m_sent, true);
}

void MessagesProfilePage::onToggleAllObjects(CCObject* sender)
{
	m_allToggled = !m_allToggled;
	CCArray* messages = GameLevelManager::sharedState()->getStoredOnlineLevels(m_key.c_str());
	if (!messages || messages->count() == 0)
		return;

	CCObject* obj;
	CCARRAY_FOREACH(messages, obj) {
		static_cast<GJUserMessage*>(obj)->setIsToggled(m_allToggled);
	}
	// TODO(CustomListView::reloadAll): needed here
	static_cast<CustomListView*>(m_listLayer->getListView())->reloadAll();
}

void MessagesProfilePage::untoggleAll()
{
	CCArray* messages = GameLevelManager::sharedState()->getStoredOnlineLevels(m_key.c_str());
	if (!messages)
		return;

	CCObject* obj;
	CCARRAY_FOREACH(messages, obj) {
		static_cast<GJUserMessage*>(obj)->setIsToggled(false);
	}
}

void MessagesProfilePage::uploadActionFinished(int id, int type)
{
	if (!m_uploadPopup)
		return;

	std::string text = "Unknown action finished";
	if (type == (int)GJHttpType::DeleteUserMessages)
		text = "Messages removed";
	m_uploadPopup->showSuccessMessage(text);
}

void MessagesProfilePage::uploadActionFailed(int id, int type)
{
	if (m_uploadPopup)
		m_uploadPopup->showFailMessage("Failed. Please try again later.");
}

void MessagesProfilePage::onDeleteSelected(CCObject* sender)
{
	CCArray* messages = GameLevelManager::sharedState()->getStoredOnlineLevels(m_key.c_str());
	if (messages) {
		CCObject* obj;
		CCARRAY_FOREACH(messages, obj) {
			if (static_cast<GJUserMessage*>(obj)->getIsToggled()) {
				FLAlertLayer* alert = FLAlertLayer::create(this, "Delete", "Are you sure you want to <cr>delete</c> the selected <cg>messages</c>?", "Back", "Delete", 380.0f, false, 0.0f);
				alert->getBtn2()->updateBGImage("GJ_button_06.png");
				alert->setTag(1);
				alert->show();
				return;
			}
		}
	}
	FLAlertLayer::create(nullptr, "Nothing here...", "No messages selected.", "OK", nullptr)->show();
}

void MessagesProfilePage::deleteSelected()
{
	CCArray* messages = GameLevelManager::sharedState()->getStoredOnlineLevels(m_key.c_str());
	if (!messages)
		return;

	CCArray* selected = CCArray::create();
	int unreadCount = 0;
	CCObject* obj;
	CCARRAY_FOREACH(messages, obj) {
		GJUserMessage* message = static_cast<GJUserMessage*>(obj);
		if (!message->getIsToggled())
			continue;
		selected->addObject(message);
		if (!message->getIsRead()) {
			message->setIsRead(true);
			unreadCount++;
		}
	}
	if (selected->count() == 0)
		return;

	GameLevelManager::sharedState()->setMListDelegate(this);
	GameLevelManager::sharedState()->setUActionDelegate(this);
	if (GameLevelManager::sharedState()->deleteUserMessages(nullptr, selected, m_sent)) {
		m_uploadPopup = UploadActionPopup::create(this, "Deleting Messages...");
		m_uploadPopup->show();
	}

	if (unreadCount) {
		GJUserScore* score = GameLevelManager::sharedState()->userInfoForAccountID(GJAccountManager::sharedState()->getAccountID());
		if (score) {
			int newMessages = score->getNewMessages() - unreadCount;
			if (newMessages < 0)
				newMessages = 0;
			score->setNewMessages(newMessages);
		}
	}

	m_allToggled = false;
	m_toggleAllBtn->toggle(false);
}

void MessagesProfilePage::FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked)
{
	if (button2Clicked && layer->getTag() == 1)
		deleteSelected();
}

bool MessagesProfilePage::isCorrect(char const* key)
{
	return std::string(key) == m_key;
}

void MessagesProfilePage::loadMessagesFinished(CCArray* messages, char const* key)
{
	if (!isCorrect(key))
		return;

	setupCommentsBrowser(messages);
	m_loadingCircle->setVisible(false);
	m_errorLabel->setVisible(false);
	m_updateBtn->setVisible(true);

	if (m_sent || !messages || messages->count() == 0)
		return;

	int unreadCount = 0;
	CCObject* obj;
	CCARRAY_FOREACH(messages, obj) {
		if (!static_cast<GJUserMessage*>(obj)->getIsRead())
			unreadCount++;
	}

	GJUserScore* score = GameLevelManager::sharedState()->userInfoForAccountID(GJAccountManager::sharedState()->getAccountID());
	if (score && score->getNewMessages() < unreadCount)
		score->setNewMessages(unreadCount);
}

void MessagesProfilePage::loadMessagesFailed(char const* key, GJErrorCode error)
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

void MessagesProfilePage::setupCommentsBrowser(CCArray* items)
{
	if (m_listLayer) {
		m_listLayer->removeMeAndCleanup();
		m_listLayer = nullptr;
	}

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CustomListView* listView = nullptr;
	if (items)
		listView = CustomListView::create(items, 196.0f, 340.0f, 0, (BoomListType)17); // TODO: name BoomListType 17 (2.011: GJMessageCell)

	m_listLayer = GJCommentListLayer::create(listView, "Messages", ccc4(191, 114, 62, 255), 340.0f, 196.0f);
	m_internalLayer->addChild(m_listLayer);
	m_listLayer->setPosition(ccp((winSize.width - 340.0f) * 0.5f, (winSize.height - 196.0f) * 0.5f - 10.0f + 5.0f));

	if (m_listLayer->getListView())
		m_buttonMenu->setTouchPriority(m_listLayer->getListView()->getTouchPriority() - 2);
}

void MessagesProfilePage::loadPage(int page)
{
	std::string key = GameLevelManager::sharedState()->getMessagesKey(m_sent, page);
	if (m_key.size() != 0 && m_key != key)
		untoggleAll();
	m_key = key;

	m_loadingCircle->setVisible(true);
	m_updateBtn->setVisible(false);
	m_errorLabel->setVisible(false);
	m_prevBtn->setVisible(page > 0);
	m_nextBtn->setVisible(GameLevelManager::sharedState()->getStoredOnlineLevels(m_key.c_str()) != nullptr);

	GameLevelManager::sharedState()->setMListDelegate(this);
	CCArray* stored = GameLevelManager::sharedState()->getStoredOnlineLevels(m_key.c_str());
	if (stored) {
		setupPageInfo(GameLevelManager::sharedState()->getPageInfo(m_key.c_str()), m_key.c_str());
		loadMessagesFinished(stored, m_key.c_str());
	} else {
		setupCommentsBrowser(nullptr);
		GameLevelManager::sharedState()->getUserMessages(m_sent, page, m_itemCount);
	}
	m_page = page;
}

void MessagesProfilePage::onNextPage(CCObject* sender)
{
	loadPage(m_page + 1);
}

void MessagesProfilePage::onPrevPage(CCObject* sender)
{
	loadPage(m_page - 1);
}

void MessagesProfilePage::forceReloadMessages(bool sent)
{
	if (m_sent == sent)
		loadPage(0);
}

void MessagesProfilePage::setupPageInfo(std::string pageInfo, char const* key)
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

void MessagesProfilePage::updatePageArrows()
{
	m_prevBtn->setVisible(m_pageStartIdx != 0);
	m_nextBtn->setVisible(m_pageStartIdx + m_pageEndIdx < m_itemCount);
}

void MessagesProfilePage::updateLevelsLabel()
{
	int end = m_pageStartIdx + m_pageEndIdx;
	if (end > m_itemCount)
		end = m_itemCount;
	m_pageLabel->setString(CCString::createWithFormat("%i to %i of %i", m_pageStartIdx + 1, end, m_itemCount)->getCString());
}
