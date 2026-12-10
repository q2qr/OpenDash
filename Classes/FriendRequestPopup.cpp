#include "FriendRequestPopup.h"
#include "GJFriendRequest.h"
#include "GameLevelManager.h"
#include "GJHttpResult.h"
#include "LoadingCircle.h"
#include "TextArea.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x3f6650)
FriendRequestPopup::FriendRequestPopup()
{
	m_actionDone = false;
	m_request = nullptr;
	m_loadingCircle = nullptr;
	m_closeBtn = nullptr;
	m_uploadPopup = nullptr;
}

FriendRequestPopup::~FriendRequestPopup()
{
	if (GameLevelManager::sharedState()->getUActionDelegate() == this)
		GameLevelManager::sharedState()->setUActionDelegate(nullptr);
	CC_SAFE_RELEASE(m_request);
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
}

FriendRequestPopup* FriendRequestPopup::create(GJFriendRequest* request)
{
	FriendRequestPopup* pRet = new FriendRequestPopup();
	if (pRet && pRet->init(request)) {
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

bool FriendRequestPopup::init(GJFriendRequest* request)
{
	if (!request)
		return false;
	if (!initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);
	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square02.png", CCRect(0.0f, 0.0f, 80.0f, 80.0f));
	bg->setOpacity(255);
	bg->setContentSize(CCSize(340.0f, 190.0f));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);
	m_controlTouchID = -1;

	CCLabelBMFont* titleLabel = CCLabelBMFont::create("Friend Request", "bigFont.fnt");
	titleLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 95.0f - 16.0f));
	m_internalLayer->addChild(titleLabel);
	titleLabel->setScale(0.6f);

	std::string userName = GameLevelManager::sharedState()->userNameForUserID(GameLevelManager::sharedState()->userIDForAccountID(request->getFromAccountID()));
	std::string fromText = std::string("From: ") + userName;
	CCLabelBMFont* fromLabel = CCLabelBMFont::create(fromText.c_str(), "goldFont.fnt");
	fromLabel->setPosition(titleLabel->getPosition() + ccp(0.0f, -20.0f));
	m_internalLayer->addChild(fromLabel);
	fromLabel->setScale(0.6f);

	m_loadingCircle = LoadingCircle::create();
	m_loadingCircle->setTargetScene(m_internalLayer);
	m_loadingCircle->setDarkOverlay(false);
	m_loadingCircle->setScale(0.8f);
	m_loadingCircle->show();
	m_loadingCircle->getCircle()->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 4.0f));
	m_loadingCircle->setVisible(false);

	CCSprite* closeSpr = CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png");
	closeSpr->setScale(0.8f);
	m_closeBtn = CCMenuItemSpriteExtra::create(closeSpr, nullptr, this, menu_selector(FriendRequestPopup::onClose));
	m_closeBtn->setSizeMult(2.0f);
	m_buttonMenu->addChild(m_closeBtn);
	m_closeBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f - 170.0f + 5.0f, winSize.height * 0.5f + 95.0f - 5.0f)));

	CCPoint messagePos = ccp(winSize.width * 0.5f, winSize.height * 0.5f - 4.0f);
	CCRect messageRect = CCRect(0.0f, 0.0f, 80.0f, 80.0f);
	CCScale9Sprite* messageBg = CCScale9Sprite::create("square02b_001.png", messageRect);
	messageBg->setContentSize(CCSize(290.0f, 80.0f));
	m_internalLayer->addChild(messageBg, -1);
	messageBg->setPosition(messagePos);
	messageBg->setColor(ccc3(130, 64, 33));
	messageBg->setColor(ccc3(0, 0, 0));
	messageBg->setOpacity(75);

	loadFromGJFriendRequest(request);
	return true;
}

void FriendRequestPopup::loadFromGJFriendRequest(GJFriendRequest* request)
{
	if (!request || m_request)
		return;

	m_request = request;
	request->retain();
	GameLevelManager::sharedState()->setUActionDelegate(this);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	std::string message = "No message";
	if (m_request->getComment().size() != 0)
		message = m_request->getComment();

	std::string from = "\xa0";
	std::string to = "";
	size_t pos = 0;
	while ((pos = message.find(from.c_str(), pos, from.size())) != std::string::npos) {
		message.replace(pos, from.size(), to.c_str(), to.size());
		pos += to.size();
	}

	float scale = 0.7f;
	if (message.size() <= 140) {
		if ((int)message.size() > 70)
			scale = (float)(140 - (int)message.size()) / 140.0f * 0.3f + scale;
		else
			scale = 1.0f;
	}

	CCPoint messagePos = ccp(winSize.width * 0.5f, winSize.height * 0.5f - 4.0f);
	TextArea* messageArea = TextArea::create(message, "chatFont.fnt", 1.0f, 210.0f / scale, ccp(0.5f, 0.5f), 20.0f, true);
	m_internalLayer->addChild(messageArea);
	messageArea->setPosition(messagePos + ccp(0.0f, 1.0f));
	messageArea->setScale(scale);

	if (m_request->getDate().size() != 0) {
		CCLabelBMFont* dateLabel = CCLabelBMFont::create(CCString::createWithFormat("%s ago", m_request->getDate().c_str())->getCString(), "chatFont.fnt");
		m_internalLayer->addChild(dateLabel, 1);
		dateLabel->setAnchorPoint(ccp(1.0f, 0.5f));
		dateLabel->setScale(0.6f);
		dateLabel->setColor(ccc3(0, 0, 0));
		dateLabel->setOpacity(225);
		dateLabel->setPosition(ccp(winSize.width * 0.5f + 170.0f - 8.0f, winSize.height * 0.5f + 95.0f - 12.0f));
	}

	CCPoint buttonPos = ccp(winSize.width * 0.5f, winSize.height * 0.5f - 95.0f + 22.0f);

	CCMenuItemSpriteExtra* acceptBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Accept", 65, 0, 0.55f, true, "bigFont.fnt", "GJ_button_01.png", 26.0f), nullptr, this, menu_selector(FriendRequestPopup::onAccept));
	m_buttonMenu->addChild(acceptBtn);
	acceptBtn->setPosition(m_buttonMenu->convertToNodeSpace(buttonPos + ccp(-120.0f, 0.0f)));

	CCMenuItemSpriteExtra* removeBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Remove", 65, 0, 0.55f, true, "bigFont.fnt", "GJ_button_04.png", 26.0f), nullptr, this, menu_selector(FriendRequestPopup::onRemove));
	m_buttonMenu->addChild(removeBtn);
	removeBtn->setPosition(m_buttonMenu->convertToNodeSpace(buttonPos));

	CCMenuItemSpriteExtra* blockBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Block", 65, 0, 0.55f, true, "bigFont.fnt", "GJ_button_06.png", 26.0f), nullptr, this, menu_selector(FriendRequestPopup::onBlock));
	m_buttonMenu->addChild(blockBtn);
	blockBtn->setPosition(m_buttonMenu->convertToNodeSpace(buttonPos + ccp(120.0f, 0.0f)));
}

void FriendRequestPopup::keyBackClicked()
{
	onClose(nullptr);
}

void FriendRequestPopup::onClose(CCObject* sender)
{
	if (m_request && !m_request->getIsRead()) {
		GameLevelManager::sharedState()->readFriendRequest(m_request->getRequestID());
		m_request->setIsRead(true);
	}
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

void FriendRequestPopup::onAccept(CCObject* sender)
{
	if (!GameLevelManager::sharedState()->acceptFriendRequest(m_request->getFromAccountID(), m_request->getRequestID()))
		return;

	m_uploadPopup = UploadActionPopup::create(this, "Accepting Friend Request...");
	m_uploadPopup->show();
}

void FriendRequestPopup::onRemove(CCObject* sender)
{
	if (!GameLevelManager::sharedState()->deleteFriendRequests(m_request->getFromAccountID(), nullptr, false))
		return;

	m_uploadPopup = UploadActionPopup::create(this, "Removing Friend Request...");
	m_uploadPopup->show();
}

void FriendRequestPopup::onBlock(CCObject* sender)
{
	std::string userName = GameLevelManager::sharedState()->userNameForUserID(GameLevelManager::sharedState()->userIDForAccountID(m_request->getFromAccountID()));
	std::string text = CCString::createWithFormat("Are you sure you want to block <cg>%s</c>?\n<cg>%s</c> will no longer be able to:\n- <cy>View your profile</c>\n- <cl>Send messages</c>\n- <cp>Send friend requests</c>\n- <cr>Messages from this user will be removed</c>", userName.c_str(), userName.c_str())->getCString();
	FLAlertLayer* alert = FLAlertLayer::create(this, "Confirm Block", text, "Back", "Block", 380.0f, false, 0.0f);
	alert->getBtn2()->updateBGImage("GJ_button_06.png");
	alert->setTag(1);
	alert->show();
}

void FriendRequestPopup::FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked)
{
	if (button2Clicked && layer->getTag() == 1)
		blockUser();
}

void FriendRequestPopup::blockUser()
{
	if (!GameLevelManager::sharedState()->blockUser(m_request->getFromAccountID()))
		return;

	m_uploadPopup = UploadActionPopup::create(this, "Blocking user...");
	m_uploadPopup->show();
}

void FriendRequestPopup::onClosePopup(UploadActionPopup* popup)
{
	popup->closePopup();
	if (m_uploadPopup != popup)
		return;

	m_uploadPopup = nullptr;
	if (m_actionDone)
		onClose(nullptr);
}

void FriendRequestPopup::uploadActionFinished(int id, int type)
{
	if (!m_request)
		return;
	if (m_request->getRequestID() != id && m_request->getFromAccountID() != id)
		return;

	m_actionDone = true;
	if (!m_uploadPopup)
		return;

	std::string text = "Unknown action";
	if (type == (int)GJHttpType::DeleteFriendRequest)
		text = "Request removed";
	else if (type == (int)GJHttpType::AcceptFriendRequest)
		text = "Friend added!";
	else if (type == (int)GJHttpType::BlockUser)
		text = "User blocked!";
	m_uploadPopup->showSuccessMessage(text);
}

void FriendRequestPopup::uploadActionFailed(int id, int type)
{
	if (!m_request)
		return;
	if (m_request->getRequestID() != id && m_request->getFromAccountID() != id)
		return;
	if (!m_uploadPopup)
		return;

	m_uploadPopup->showFailMessage("Failed. Please try again later.");
}
