#include "GJMessagePopup.h"
#include "GJUserMessage.h"
#include "GJWriteMessagePopup.h"
#include "GameLevelManager.h"
#include "LoadingCircle.h"
#include "ButtonSprite.h"
#include "TextArea.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x3f7ce0)
GJMessagePopup::GJMessagePopup()
{
	m_actionDone = false;
	m_message = nullptr;
	m_loadingCircle = nullptr;
	m_closeBtn = nullptr;
	m_uploadPopup = nullptr;
}

GJMessagePopup::~GJMessagePopup()
{
	if (GameLevelManager::sharedState()->getUActionDelegate() == this)
		GameLevelManager::sharedState()->setUActionDelegate(nullptr);
	if (GameLevelManager::sharedState()->getDLMessageDelegate() == this)
		GameLevelManager::sharedState()->setDLMessageDelegate(nullptr);
	CC_SAFE_RELEASE(m_message);
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
}

GJMessagePopup* GJMessagePopup::create(GJUserMessage* message)
{
	GJMessagePopup* pRet = new GJMessagePopup();
	if (pRet && pRet->init(message)) {
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

bool GJMessagePopup::init(GJUserMessage* message)
{
	if (!message)
		return false;
	if (!initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);
	m_message = message;
	message->retain();

	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square02.png", CCRect(0.0f, 0.0f, 80.0f, 80.0f));
	bg->setOpacity(255);
	bg->setContentSize(CCSize(420.0f, 240.0f));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);
	m_controlTouchID = -1;

	CCLabelBMFont* subjectLabel = CCLabelBMFont::create(m_message->getSubject().c_str(), "bigFont.fnt");
	subjectLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 120.0f - 16.0f));
	m_internalLayer->addChild(subjectLabel);
	subjectLabel->setScale(0.6f);

	std::string nameText = m_message->getIsSender() ? "To: " : "From: ";
	nameText += m_message->getUserName();
	CCLabelBMFont* nameLabel = CCLabelBMFont::create(nameText.c_str(), "goldFont.fnt");
	nameLabel->setPosition(subjectLabel->getPosition() + ccp(0.0f, -20.0f));
	m_internalLayer->addChild(nameLabel);
	nameLabel->setScale(0.6f);

	m_loadingCircle = LoadingCircle::create();
	m_loadingCircle->setTargetScene(m_internalLayer);
	m_loadingCircle->setDarkOverlay(false);
	m_loadingCircle->setScale(0.8f);
	m_loadingCircle->show();
	m_loadingCircle->getCircle()->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 4.0f));
	m_loadingCircle->setVisible(false);

	m_errorLabel = CCLabelBMFont::create("Something went wrong...", "goldFont.fnt");
	m_internalLayer->addChild(m_errorLabel, 10);
	m_errorLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));
	m_errorLabel->setScale(0.6f);
	m_errorLabel->setVisible(false);

	CCSprite* closeSpr = CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png");
	closeSpr->setScale(0.8f);
	m_closeBtn = CCMenuItemSpriteExtra::create(closeSpr, nullptr, this, menu_selector(GJMessagePopup::onClose));
	m_closeBtn->setSizeMult(2.0f);
	m_buttonMenu->addChild(m_closeBtn);
	m_closeBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f - 210.0f + 5.0f, winSize.height * 0.5f + 120.0f - 5.0f)));

	CCPoint center = ccp(winSize.width * 0.5f, winSize.height * 0.5f);
	CCScale9Sprite* textBg = CCScale9Sprite::create("square02b_001.png", CCRect(0.0f, 0.0f, 80.0f, 80.0f));
	textBg->setContentSize(CCSize(370.0f, 130.0f));
	m_internalLayer->addChild(textBg, -1);
	textBg->setPosition(center);
	textBg->setColor(ccc3(130, 64, 33));
	textBg->setColor(ccc3(0, 0, 0));
	textBg->setOpacity(75);

	if (m_message->getDate().size() != 0) {
		CCLabelBMFont* dateLabel = CCLabelBMFont::create(CCString::createWithFormat("%s ago", m_message->getDate().c_str())->getCString(), "chatFont.fnt");
		m_internalLayer->addChild(dateLabel, 1);
		dateLabel->setAnchorPoint(ccp(1.0f, 0.5f));
		dateLabel->setScale(0.6f);
		dateLabel->setColor(ccc3(0, 0, 0));
		dateLabel->setOpacity(225);
		dateLabel->setPosition(ccp(winSize.width * 0.5f + 210.0f - 8.0f, winSize.height * 0.5f + 120.0f - 12.0f));
	}

	if (m_message->getBody().size() == 0) {
		m_loadingCircle->setVisible(true);
		GameLevelManager::sharedState()->setDLMessageDelegate(this);
		GameLevelManager::sharedState()->downloadUserMessage(m_message->getMessageID(), m_message->getIsSender());
	} else {
		loadFromGJMessage(m_message);
	}
	return true;
}

void GJMessagePopup::loadFromGJMessage(GJUserMessage* message)
{
	if (!message)
		return;

	message->retain();
	CC_SAFE_RELEASE(m_message);
	m_message = message;
	GameLevelManager::sharedState()->setUActionDelegate(this);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	std::string body = "No message";
	if (m_message->getBody().size() != 0)
		body = m_message->getBody();

	CCPoint textPos = ccp(winSize.width * 0.5f, winSize.height * 0.5f - 4.0f);
	TextArea* textArea = TextArea::create(body, "chatFont.fnt", 1.0f, 290.0f, ccp(0.0f, 0.5f), 20.0f, true);
	m_internalLayer->addChild(textArea, 6);
	textArea->setPosition(textPos + ccp(0.0f, 2.0f));
	textArea->setAnchorPoint(ccp(0.0f, 0.5f));
	textArea->setPosition(textPos + ccp((370.0f - textArea->getSizeWidth()) * 0.5f - 185.0f, 4.0f));
	textArea->setScale(1.0f);

	CCPoint btnPos = ccp(winSize.width * 0.5f, winSize.height * 0.5f - 120.0f + 22.0f);
	if (!m_message->getIsSender()) {
		CCMenuItemSpriteExtra* replyBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Reply", 65, 0, 0.55f, true, "bigFont.fnt", "GJ_button_01.png", 26.0f), nullptr, this, menu_selector(GJMessagePopup::onReply));
		m_buttonMenu->addChild(replyBtn);
		replyBtn->setPosition(m_buttonMenu->convertToNodeSpace(btnPos + ccp(-140.0f, 0.0f)));

		CCMenuItemSpriteExtra* blockBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Block", 65, 0, 0.55f, true, "bigFont.fnt", "GJ_button_06.png", 26.0f), nullptr, this, menu_selector(GJMessagePopup::onBlock));
		m_buttonMenu->addChild(blockBtn);
		blockBtn->setPosition(m_buttonMenu->convertToNodeSpace(btnPos + ccp(140.0f, 0.0f)));
	}

	CCMenuItemSpriteExtra* removeBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Remove", 65, 0, 0.55f, true, "bigFont.fnt", "GJ_button_04.png", 26.0f), nullptr, this, menu_selector(GJMessagePopup::onRemove));
	m_buttonMenu->addChild(removeBtn);
	removeBtn->setPosition(m_buttonMenu->convertToNodeSpace(btnPos));
}

void GJMessagePopup::downloadMessageFinished(GJUserMessage* message)
{
	if (!message || m_message->getMessageID() != message->getMessageID())
		return;

	loadFromGJMessage(message);
	m_loadingCircle->setVisible(false);
	m_errorLabel->setVisible(false);
}

void GJMessagePopup::downloadMessageFailed(int messageID)
{
	if (m_message->getMessageID() != messageID)
		return;

	m_loadingCircle->setVisible(false);
	m_errorLabel->setVisible(true);
}

void GJMessagePopup::onReply(CCObject* sender)
{
	if (!GameLevelManager::sharedState()->getStoredUserMessageReply(m_message->getMessageID())) {
		GJUserMessage* reply = GJUserMessage::create();
		std::string subject = m_message->getSubject();
		if (subject.find("Re: ", 0, 4) == std::string::npos)
			subject = std::string("Re: ") + subject;
		reply->setSubject(subject);
		GameLevelManager::sharedState()->storeUserMessageReply(m_message->getMessageID(), reply);
	}

	GJWriteMessagePopup* popup = GJWriteMessagePopup::create(m_message->getAccountID(), m_message->getMessageID());
	popup->setShowInstant(true);
	popup->show();
	onClose(nullptr);
}

void GJMessagePopup::onBlock(CCObject* sender)
{
	std::string userName = m_message->getUserName();
	FLAlertLayer* alert = FLAlertLayer::create(this, "Confirm Block",
		CCString::createWithFormat("Are you sure you want to block <cg>%s</c>?\n<cg>%s</c> will no longer be able to:\n- <cy>View your profile</c>\n- <cl>Send messages</c>\n- <cp>Send friend requests</c>\n- <cr>Messages from this user will be removed</c>", userName.c_str(), userName.c_str())->getCString(),
		"Back", "Block", 380.0f, false, 0.0f);
	alert->getBtn2()->updateBGImage("GJ_button_06.png");
	alert->setTag(1);
	alert->show();
}

void GJMessagePopup::onRemove(CCObject* sender)
{
	FLAlertLayer* alert = FLAlertLayer::create(this, "Delete", "Are you sure you want to <cr>delete</c> this message?", "Back", "Delete", 380.0f, false, 0.0f);
	alert->getBtn2()->updateBGImage("GJ_button_06.png");
	alert->setTag(2);
	alert->show();
}

void GJMessagePopup::FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked)
{
	if (!button2Clicked)
		return;

	int tag = layer->getTag();
	if (tag == 1) {
		blockUser();
	} else if (tag == 2) {
		if (!GameLevelManager::sharedState()->deleteUserMessages(m_message, nullptr, m_message->getIsSender()))
			return;
		GameLevelManager::sharedState()->setUActionDelegate(this);
		if (m_uploadPopup)
			m_uploadPopup->setDelegate(nullptr);
		m_uploadPopup = UploadActionPopup::create(this, "Deleting message...");
		m_uploadPopup->show();
	}
}

void GJMessagePopup::blockUser()
{
	if (!GameLevelManager::sharedState()->blockUser(m_message->getAccountID()))
		return;

	m_uploadPopup = UploadActionPopup::create(this, "Blocking user...");
	m_uploadPopup->show();
}

void GJMessagePopup::uploadActionFinished(int id, int type)
{
	if (m_message->getMessageID() != id) {
		if (type != (int)GJHttpType::BlockUser || id != m_message->getAccountID())
			return;
	}

	m_actionDone = true;
	if (!m_uploadPopup)
		return;

	std::string text = "Unknown action";
	if (type == (int)GJHttpType::DeleteUserMessages)
		text = "Message removed";
	else if (type == (int)GJHttpType::BlockUser)
		text = "User blocked!";
	m_uploadPopup->showSuccessMessage(text);
}

void GJMessagePopup::uploadActionFailed(int id, int type)
{
	if (m_message->getMessageID() != id) {
		if (type != (int)GJHttpType::BlockUser || id != m_message->getAccountID())
			return;
	}

	if (m_uploadPopup)
		m_uploadPopup->showFailMessage("Failed. Please try again later.");
}

void GJMessagePopup::onClosePopup(UploadActionPopup* popup)
{
	popup->closePopup();
	if (m_uploadPopup != popup)
		return;

	m_uploadPopup = nullptr;
	if (m_actionDone)
		onClose(nullptr);
}

void GJMessagePopup::keyBackClicked()
{
	onClose(nullptr);
}

void GJMessagePopup::onClose(CCObject* sender)
{
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}
