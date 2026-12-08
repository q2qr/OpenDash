#include "InfoLayer.h"
#include "GJGameLevel.h"
#include "GJSearchObject.h"
#include "GJCommentListLayer.h"
#include "CustomListView.h"
#include "GameLevelManager.h"
#include "GameManager.h"
#include "LevelBrowserLayer.h"
#include "LoadingCircle.h"
#include "PlatformToolbox.h"
#include "TextArea.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "ShareCommentLayer.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x1d4 / 0x1d8 aren't zeroed there)
InfoLayer::InfoLayer()
{
	m_level = nullptr;
	m_loadingCircle = nullptr;
	m_noCommentsLabel = nullptr;
	m_commentList = nullptr;
	m_nextPageBtn = nullptr;
	m_prevPageBtn = nullptr;
	m_commentModeBtn1 = nullptr;
	m_commentModeBtn2 = nullptr;
	m_itemCount = 0;
	m_offset = 0;
	m_perPage = 0;
	m_page = 0;
	m_waitingForUserScore = false;
}

InfoLayer::~InfoLayer()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio();
	CC_SAFE_RELEASE(m_level);
	if (GameLevelManager::sharedState()->getCommentDelegate() && GameLevelManager::sharedState()->getCommentDelegate() == this)
		GameLevelManager::sharedState()->setCommentDelegate(nullptr);
	if (GameLevelManager::sharedState()->getCommentUpDelegate() && GameLevelManager::sharedState()->getCommentUpDelegate() == this)
		GameLevelManager::sharedState()->setCommentUpDelegate(nullptr);
}

InfoLayer* InfoLayer::create(GJGameLevel* level)
{
	InfoLayer* pRet = new InfoLayer();
	if (pRet && pRet->init(level))
	{
		pRet->autorelease();
		return pRet;
	}
	else
	{
		delete pRet;
		pRet = NULL;
		return NULL;
	}
}

bool InfoLayer::init(GJGameLevel* level)
{
	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio();

	if (!initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	m_level = level;
	level->retain();
	GameLevelManager::sharedState()->setCommentUpDelegate(this);

	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setOpacity(255);
	bg->setContentSize(CCSize(440, 290));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	CCLabelBMFont* nameLabel = CCLabelBMFont::create(m_level->getLevelName().c_str(), "bigFont.fnt");
	m_internalLayer->addChild(nameLabel, 20);
	nameLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 145.0f - 20.0f));
	if (nameLabel->getContentSize().width > 300.0f)
		nameLabel->setScale(300.0f / nameLabel->getContentSize().width);

	int accountID = GameLevelManager::sharedState()->accountIDForID(m_level->getUserID());
	CCLabelBMFont* userLabel = CCLabelBMFont::create(CCString::createWithFormat("By %s", level->getUserName().c_str())->getCString(), "goldFont.fnt");
	m_internalLayer->addChild(userLabel, 20);
	userLabel->setPosition(ccp(winSize.width * 0.5f, nameLabel->getPosition().y - 26.0f));
	if (accountID) {
		if (userLabel->getContentSize().width > 300.0f)
			userLabel->setScale(300.0f / userLabel->getContentSize().width);
		userLabel->setScale(MIN(userLabel->getScale(), 0.8f));
	}
	else {
		userLabel->setColor(ccc3(90, 255, 255));
	}

	CCPoint descPos = ccp(winSize.width * 0.5f, winSize.height * 0.5f + 52.0f);
	CCScale9Sprite* descBg = CCScale9Sprite::create("square02b_001.png", CCRect(0, 0, 80, 80));
	descBg->setContentSize(CCSize(340, 55));
	m_internalLayer->addChild(descBg, -1);
	descBg->setPosition(descPos);
	descBg->setColor(ccc3(130, 64, 33));

	std::string desc = "(No description provided)";
	if (m_level->getLevelDesc() != std::string(""))
		desc.assign(level->getLevelDesc().c_str());

	// strip the 0xA0 bytes out of the description
	std::string from = "\xa0";
	std::string to = "";
	size_t pos = 0;
	while ((pos = desc.find(from.c_str(), pos, from.size())) != std::string::npos) {
		desc.replace(pos, from.size(), to.c_str(), to.size());
		pos += to.size();
	}

	float descScale = 0.7f;
	int descLength = (int)desc.size();
	if (desc.size() <= 120) {
		if (descLength > 69)
			descScale = descScale + (120 - descLength) / 50.0f * 0.3f;
		else
			descScale = 1.0f;
	}

	TextArea* descText = TextArea::create(desc.c_str(), 310.0f / descScale, 0, ccp(0.5f, 0.5f), "chatFont.fnt");
	m_internalLayer->addChild(descText);
	descText->setPosition(descPos + ccp(0.0f, 1.0f));
	descText->setScale(descScale);

	m_controlTouchID = -1;
	setupLevelInfo();

	CCMenuItemSpriteExtra* closeBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png"), nullptr, this, menu_selector(InfoLayer::onClose));
	closeBtn->setSizeMult(2.0f);
	m_buttonMenu = CCMenu::create(closeBtn, nullptr);
	m_buttonMenu->setPosition(ccp(winSize.width * 0.5f - 220.0f + 10.0f, winSize.height * 0.5f + 145.0f - 10.0f));
	m_internalLayer->addChild(m_buttonMenu, 10);

	ButtonSprite* moreSpr = ButtonSprite::create("More", 220, 0, 0.6f, false, "bigFont.fnt", "GJ_button_01.png", 25.0f);
	CCMenuItemSpriteExtra* moreBtn = CCMenuItemSpriteExtra::create(moreSpr, nullptr, this, menu_selector(InfoLayer::onMore));
	m_buttonMenu->addChild(moreBtn);
	moreBtn->setSizeMult(2.0f);
	float userWidth = userLabel->getContentSize().width;
	moreBtn->setPosition(m_buttonMenu->convertToNodeSpace(userLabel->getPosition() + ccp(userWidth * 0.5f * userLabel->getScaleX() + 36.0f, -2.0f)));
	moreBtn->setScale(0.8f);
	moreBtn->setOriginalScale(0.8f);

	if (m_level->getOriginalLevel() != 0) {
		ButtonSprite* originalSpr = ButtonSprite::create("Original", 220, 0, 0.45f, false, "bigFont.fnt", "GJ_button_01.png", 25.0f);
		CCMenuItemSpriteExtra* originalBtn = CCMenuItemSpriteExtra::create(originalSpr, nullptr, this, menu_selector(InfoLayer::onOriginal));
		m_buttonMenu->addChild(originalBtn);
		moreBtn->setSizeMult(1.2f);
		originalBtn->setSizeMult(1.2f);
		userLabel->setPosition(userLabel->getPosition() + ccp(-70.0f, 0.0f));
		moreBtn->setPosition(moreBtn->getPosition() + ccp(-70.0f, 0.0f));
		originalBtn->setPosition(moreBtn->getPosition() + ccp(70.0f, 0.0f));
		originalBtn->setScale(0.8f);
		originalBtn->setOriginalScale(0.8f);
	}

	CCMenuItemSpriteExtra* commentBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_chatBtn_001.png"), nullptr, this, menu_selector(InfoLayer::onComment));
	commentBtn->setSizeMult(1.5f);
	m_buttonMenu->addChild(commentBtn);
	commentBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f + 220.0f - 10.0f, winSize.height * 0.5f - 145.0f + 10.0f)));

	m_reportBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_reportBtn_001.png"), nullptr, this, menu_selector(InfoLayer::confirmReport));
	m_reportBtn->setSizeMult(1.5f);
	m_buttonMenu->addChild(m_reportBtn);
	m_reportBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f - 220.0f + 10.0f, winSize.height * 0.5f - 145.0f + 10.0f)));

	bool reported = GameLevelManager::sharedState()->hasReportedLevel(m_level->getLevelID());
	static_cast<CCSprite*>(m_reportBtn->getNormalImage())->setColor(reported ? ccc3(166, 166, 166) : ccc3(255, 255, 255));
	m_reportBtn->setEnabled(!reported);

	m_loadingCircle = LoadingCircle::create();
	m_loadingCircle->setTargetScene(m_internalLayer);
	m_loadingCircle->setDarkOverlay(false);
	m_loadingCircle->retain();
	m_loadingCircle->show();
	m_loadingCircle->setVisible(false);
	m_loadingCircle->getCircle()->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 53.0f));

	CCMenu* pageMenu = CCMenu::create();
	m_internalLayer->addChild(pageMenu, 10);

	CCSprite* prevSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
	prevSpr->setScale(0.8f);
	m_prevPageBtn = CCMenuItemSpriteExtra::create(prevSpr, nullptr, this, menu_selector(InfoLayer::onPrevPage));
	pageMenu->addChild(m_prevPageBtn);
	m_prevPageBtn->setPosition(pageMenu->convertToNodeSpace(ccp(winSize.width * 0.5f - 195.0f, winSize.height * 0.5f - 53.0f)));
	m_prevPageBtn->setSizeMult(2.0f);

	CCSprite* nextSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
	nextSpr->setFlipX(true);
	nextSpr->setScale(0.8f);
	m_nextPageBtn = CCMenuItemSpriteExtra::create(nextSpr, nullptr, this, menu_selector(InfoLayer::onNextPage));
	pageMenu->addChild(m_nextPageBtn);
	m_nextPageBtn->setPosition(pageMenu->convertToNodeSpace(ccp(winSize.width * 0.5f + 195.0f, winSize.height * 0.5f - 53.0f)));
	m_nextPageBtn->setSizeMult(2.0f);

	m_prevPageBtn->setVisible(false);
	m_nextPageBtn->setVisible(false);

	ButtonSprite* loadSpr = ButtonSprite::create("Load Comments", 220, 0, 0.6f, false, "bigFont.fnt", "GJ_button_01.png", 25.0f);
	m_getCommentsBtn = CCMenuItemSpriteExtra::create(loadSpr, nullptr, this, menu_selector(InfoLayer::onGetComments));
	m_buttonMenu->addChild(m_getCommentsBtn);
	m_getCommentsBtn->setSizeMult(2.0f);
	m_getCommentsBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 53.0f)));

	m_noCommentsLabel = CCLabelBMFont::create(PlatformToolbox::isNetworkAvailable() ? "No comments" : "No Internet connection!", "goldFont.fnt");
	m_internalLayer->addChild(m_noCommentsLabel, 10);
	m_noCommentsLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 53.0f));
	m_noCommentsLabel->setScale(0.8f);
	m_noCommentsLabel->setVisible(false);

	if (!PlatformToolbox::isNetworkAvailable()) {
		m_noCommentsLabel->setVisible(true);
		m_getCommentsBtn->setVisible(false);
	}

	const char* key = GameLevelManager::sharedState()->getCommentKey(m_level->getLevelID(), 0);
	if (GameLevelManager::sharedState()->getStoredLevelComments(key))
		loadPage(0);
	else
		setupCommentsBrowser(nullptr);

	CCMenuItemSpriteExtra* infoBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png"), nullptr, this, menu_selector(InfoLayer::onLevelInfo));
	infoBtn->setSizeMult(2.0f);
	m_buttonMenu->addChild(infoBtn);
	infoBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f + 220.0f - 17.0f, winSize.height * 0.5f + 145.0f - 17.0f)));

	return true;
}

void InfoLayer::setupLevelInfo()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCLabelBMFont* versionLabel = CCLabelBMFont::create(CCString::createWithFormat("Version: %i", m_level->getLevelVersion())->getCString(), "goldFont.fnt");
	m_internalLayer->addChild(versionLabel, 2);

	const char* idText = "ID: na";
	if (m_level->getLevelID())
		idText = CCString::createWithFormat("ID: %i", m_level->getLevelID())->getCString();
	CCLabelBMFont* idLabel = CCLabelBMFont::create(idText, "goldFont.fnt");
	m_internalLayer->addChild(idLabel, 2);

	CCPoint bottomPos = ccp(winSize.width * 0.5f, winSize.height * 0.5f - 145.0f + 14.0f);
	versionLabel->setPosition(bottomPos + ccp(-50.0f, 0.0f));
	idLabel->setPosition(bottomPos + ccp(50.0f, 0.0f));
	versionLabel->setScale(0.6f);
	idLabel->setScale(0.6f);
}

CCMenuItemSpriteExtra* InfoLayer::getSpriteButton(char const* frameName, SEL_MenuHandler selector, CCMenu* menu, float scale)
{
	// the binary calls the 7 argument ButtonSprite::create(CCSprite*, int, int, float, float, bool, char const*)
	ButtonSprite* spr = ButtonSprite::create(CCSprite::createWithSpriteFrameName(frameName), 32, 0, 32.0f, 1.0f, true, "GJ_button_01.png");
	CCMenuItemSpriteExtra* btn = CCMenuItemSpriteExtra::create(spr, nullptr, this, selector);
	btn->setScale(scale);
	btn->setOriginalScale(scale);
	if (menu)
		menu->addChild(btn);
	return btn;
}

void InfoLayer::onClose(CCObject* sender)
{
	setKeypadEnabled(false);
	CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(false);
	removeFromParentAndCleanup(true);
}

void InfoLayer::keyBackClicked()
{
	onClose(nullptr);
}

void InfoLayer::show()
{
	GLubyte opacity = getOpacity();

	m_internalLayer->setScale(0.1f);
	m_internalLayer->runAction(CCEaseElasticOut::create(CCScaleTo::create(0.3f, 1.0f), 1.6f));

	CCNode* parent = m_targetScene;
	if (!parent)
		parent = CCDirector::sharedDirector()->getRunningScene();

	if (m_zOrderPriority == 0)
		m_zOrderPriority = 105;

	parent->addChild(this, m_zOrderPriority);
	setOpacity(0);
	runAction(CCFadeTo::create(0.14f, opacity));
	setVisible(true);
}

void InfoLayer::registerWithTouchDispatcher()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, -2147483645, true);
}

void InfoLayer::onMore(CCObject* sender)
{
	// SearchType 5 (the level's author's levels) has no name in GJSearchObject.h
	GJSearchObject* search = GJSearchObject::create((SearchType)5, CCString::createWithFormat("%i", m_level->getUserID())->getCString());
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, LevelBrowserLayer::scene(search)));
	m_buttonMenu->setEnabled(false);
}

void InfoLayer::onComment(CCObject* sender)
{
	if (!GameManager::sharedState()->getGameVariable("0012")) {
		GameManager::sharedState()->setGameVariable("0012", true);
		FLAlertLayer* rules = FLAlertLayer::create(this, "Commenting Rules", "Please follow the <cg>rules</c> when posting comments. Failure to comply with these rules may result in a <cr>ban</c> from commenting.", "Next", nullptr, 300.0f);
		rules->setTag(3);
		rules->show();
		return;
	}

	const char* key = GameLevelManager::sharedState()->getPostCommentKey(m_level->getLevelID());
	int timeLeft = GameLevelManager::sharedState()->getTimeLeft(key, 30.0f);
	if (timeLeft > 0) {
		FLAlertLayer::create(nullptr, "Too fast", CCString::createWithFormat("Please wait %i seconds before posting a new comment!", timeLeft)->getCString(), "OK", nullptr, 300.0f)->show();
		return;
	}
	ShareCommentLayer::create(m_level)->show(); // 0x22fc39
}

void InfoLayer::onLevelInfo(CCObject* sender)
{
	const char* uploadDate = m_level->getUploadDate().c_str();
	const char* updateDate = m_level->getUpdateDate().c_str();
	if (std::string(uploadDate) == std::string(""))
		uploadDate = "NA";
	if (std::string(updateDate) == std::string(""))
		updateDate = "NA";
	std::string text = CCString::createWithFormat("Uploaded: <cy>%s</c>\nUpdated: <cy>%s</c>", uploadDate, updateDate)->getCString();
	if (m_level->getOriginalLevel())
		text = CCString::createWithFormat("%s\nOriginal: <cy>%i</c>", text.c_str(), m_level->getOriginalLevel())->getCString();
	FLAlertLayer::create(nullptr, "Level Info", text.c_str(), "OK", nullptr, 300.0f)->show();
}

void InfoLayer::confirmReport(CCObject* sender)
{
	if (GameLevelManager::sharedState()->hasReportedLevel(m_level->getLevelID()))
		return;
	FLAlertLayer* alert = FLAlertLayer::create(this, "Report Level",
		"Do you want to <cr>report</c> this level for <cy>Hacking</c>/<cy>Cheating</c>/<cy>Exploit</c>/<cy>Abuse</c>?",
		"NO", "YES", 300.0f);
	alert->setTag(2);
	alert->show();
}

void InfoLayer::FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked)
{
	switch (layer->getTag()) {
	case 2:
		if (!button2Clicked)
			return;
		GameLevelManager::sharedState()->reportLevel(m_level->getLevelID());
		static_cast<CCSprite*>(m_reportBtn->getNormalImage())->setColor(ccc3(166, 166, 166));
		m_reportBtn->setEnabled(false);
		break;
	case 3: {
		FLAlertLayer* rules = FLAlertLayer::create(this, "Commenting Rules", "<cy>Flaming:</c> Do not write hostile or insulting messages aimed at other users.\n<cg>Spamming:</c> Do not spam requests from others to play your levels.\n<cl>Profanity:</c> No swearing or crude language.", "OK", nullptr, 330.0f);
		rules->setTag(4);
		rules->show();
		break;
	}
	case 4:
		this->onComment(nullptr);
		break;
	}
}

void InfoLayer::onOriginal(CCObject* sender)
{
	GJSearchObject* search = GJSearchObject::create((SearchType)0, CCString::createWithFormat("%i", m_level->getOriginalLevel())->getCString());
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, LevelBrowserLayer::scene(search)));
	m_buttonMenu->setEnabled(false);
}

bool InfoLayer::isCorrect(char const* key)
{
	return std::string(key) == std::string(m_commentKey);
}

void InfoLayer::setupPageInfo(std::string pageInfo, char const* key)
{
	if (!isCorrect(key))
		return;

	// the binary inlines the same split loop as splitToCCArray
	CCArray* parts = splitToCCArray(pageInfo.c_str(), ":");
	if (parts->count() <= 2)
		return;

	m_itemCount = static_cast<CCString*>(parts->objectAtIndex(0))->intValue();
	m_offset = static_cast<CCString*>(parts->objectAtIndex(1))->intValue();
	m_perPage = static_cast<CCString*>(parts->objectAtIndex(2))->intValue();

	m_prevPageBtn->setVisible(m_offset != 0);
	m_nextPageBtn->setVisible(m_offset + m_perPage < m_itemCount);
}

void InfoLayer::loadCommentsFinished(CCArray* comments, char const* key)
{
	if (!isCorrect(key))
		return;
	setupCommentsBrowser(comments);
	m_loadingCircle->setVisible(false);
	m_noCommentsLabel->setVisible(false);
}

void InfoLayer::loadCommentsFailed(char const* key)
{
	if (!isCorrect(key))
		return;
	m_loadingCircle->setVisible(false);
	m_noCommentsLabel->setVisible(true);
}

void InfoLayer::updateLevelsLabel()
{
}

void InfoLayer::setupCommentsBrowser(CCArray* comments)
{
	if (m_commentList) {
		m_commentList->removeMeAndCleanup();
		m_commentList = nullptr;
	}

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CustomListView* listView = nullptr;
	if (comments)
		listView = CustomListView::create(comments, 140.0f, 340.0f, 0, kBoomListTypeComment);

	m_commentList = GJCommentListLayer::create(listView, "Comments", ccc4(191, 114, 62, 255), 340.0f, 140.0f);
	m_internalLayer->addChild(m_commentList);
	m_commentList->setPosition(ccp((winSize.width - 340.0f) * 0.5f, (winSize.height - 140.0f) * 0.5f - 53.0f));
}

void InfoLayer::loadPage(int page)
{
	m_getCommentsBtn->setVisible(false);

	const char* key = GameLevelManager::sharedState()->getCommentKey(m_level->getLevelID(), page);
	m_commentKey.assign(key, strlen(key));

	m_loadingCircle->setVisible(true);
	m_noCommentsLabel->setVisible(false);
	m_prevPageBtn->setVisible(page > 0);
	m_nextPageBtn->setVisible(GameLevelManager::sharedState()->getStoredLevelComments(m_commentKey.c_str()) != nullptr);

	CCArray* stored = GameLevelManager::sharedState()->getStoredOnlineLevels(m_commentKey.c_str());
	if (stored) {
		setupPageInfo(GameLevelManager::sharedState()->getPageInfo(m_commentKey.c_str()), m_commentKey.c_str());
		loadCommentsFinished(stored, m_commentKey.c_str());
	} else {
		setupCommentsBrowser(nullptr);
		GameLevelManager::sharedState()->setCommentDelegate(this);
		if (GameManager::sharedState()->getPlayerUserID()) {
			GameLevelManager::sharedState()->getLevelComments(m_level->getLevelID(), page, m_itemCount);
		} else {
			m_waitingForUserScore = true;
			GameLevelManager::sharedState()->updateUserScore();
		}
	}

	m_page = page;
}

void InfoLayer::updateUserScoreFinished()
{
	if (!m_waitingForUserScore)
		return;
	m_waitingForUserScore = false;
	GameLevelManager::sharedState()->getLevelComments(m_level->getLevelID(), m_page, m_itemCount);
}

void InfoLayer::updateCommentModeButtons()
{
	bool recent = GameManager::sharedState()->getCommentSortRecent();
	ButtonSprite* spr1 = static_cast<ButtonSprite*>(m_commentModeBtn1->getNormalImage());
	if (!recent) {
		spr1->updateBGImage("GJ_button_02.png");
		static_cast<ButtonSprite*>(m_commentModeBtn2->getNormalImage())->updateBGImage("GJ_button_01.png");
	} else {
		spr1->updateBGImage("GJ_button_01.png");
		static_cast<ButtonSprite*>(m_commentModeBtn2->getNormalImage())->updateBGImage("GJ_button_02.png");
	}
	m_commentModeBtn1->setEnabled(recent);
	m_commentModeBtn2->setEnabled(!recent);
}

void InfoLayer::toggleCommentMode(CCNode* sender)
{
	GameManager::sharedState()->setCommentSortRecent(sender->getTag() != 0);
	updateCommentModeButtons();
	loadPage(0);
}

void InfoLayer::commentUploadFinished(int levelID)
{
	if (m_level->getLevelID() == levelID)
		loadPage(0);
}

void InfoLayer::commentUploadFailed(int levelID)
{
	// the binary only calls m_level->getLevelID() and discards the result
	m_level->getLevelID();
}

void InfoLayer::onPrevPage(CCObject* sender)
{
	loadPage(m_page - 1);
}

void InfoLayer::onNextPage(CCObject* sender)
{
	loadPage(m_page + 1);
}

void InfoLayer::onGetComments(CCObject* sender)
{
	loadPage(0);
}
