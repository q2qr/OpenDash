#include "GJWriteMessagePopup.h"
#include "GJUserMessage.h"
#include "GJMessagePopup.h"
#include "GameLevelManager.h"
#include "GameToolbox.h"
#include "ButtonSprite.h"
#include "TextArea.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x3f9ff0)
GJWriteMessagePopup::GJWriteMessagePopup()
{
	m_accountID = 0;
	m_replyID = 0;
	m_bodyArea = nullptr;
	m_subjectArea = nullptr;
	m_bodyInput = nullptr;
	m_subjectInput = nullptr;
	m_bodyCountLabel = nullptr;
	m_subjectCountLabel = nullptr;
	m_uploadPopup = nullptr;
	m_sent = false;
}

GJWriteMessagePopup::~GJWriteMessagePopup()
{
	if (GameLevelManager::sharedState()->getMsgUDelegate() == this)
		GameLevelManager::sharedState()->setMsgUDelegate(nullptr);
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
}

GJWriteMessagePopup* GJWriteMessagePopup::create(int accountID, int replyID)
{
	GJWriteMessagePopup* pRet = new GJWriteMessagePopup();
	if (pRet && pRet->init(accountID, replyID)) {
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

bool GJWriteMessagePopup::init(int accountID, int replyID)
{
	if (!initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);
	setTouchEnabled(true);
	setKeypadEnabled(true);
	m_accountID = accountID;
	m_replyID = replyID;

	GJUserMessage* reply = nullptr;
	if (replyID > 0)
		reply = GameLevelManager::sharedState()->getStoredUserMessageReply(replyID);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square02.png", CCRect(0.0f, 0.0f, 80.0f, 80.0f));
	bg->setOpacity(255);
	bg->setContentSize(CCSize(420.0f, 240.0f));
	m_internalLayer->addChild(bg, -1);
	CCPoint center = ccp(winSize.width * 0.5f, winSize.height * 0.5f);
	bg->setPosition(center);

	CCLabelBMFont* titleLabel = CCLabelBMFont::create(m_replyID ? "Send Reply" : "Send Message", "bigFont.fnt");
	titleLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 120.0f - 16.0f));
	m_internalLayer->addChild(titleLabel);
	titleLabel->setScale(0.6f);

	std::string toText = "To: ";
	std::string userName = "-";
	userName = GameLevelManager::sharedState()->userNameForUserID(GameLevelManager::sharedState()->userIDForAccountID(m_accountID));
	toText += userName;
	CCLabelBMFont* toLabel = CCLabelBMFont::create(toText.c_str(), "goldFont.fnt");
	toLabel->setPosition(titleLabel->getPosition() + ccp(0.0f, -20.0f));
	m_internalLayer->addChild(toLabel);
	toLabel->setScale(0.6f);

	m_controlTouchID = -1;
	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);

	CCArray* buttons = CCArray::create();
	CCMenuItemSpriteExtra* closeBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create(m_replyID ? "Back" : "Cancel", 65, 0, 0.55f, true, "bigFont.fnt", "GJ_button_05.png", 26.0f), nullptr, this, menu_selector(GJWriteMessagePopup::onClose));
	m_buttonMenu->addChild(closeBtn);
	buttons->addObject(closeBtn);

	CCMenuItemSpriteExtra* sendBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Send", 65, 0, 0.55f, true, "bigFont.fnt", "GJ_button_01.png", 26.0f), nullptr, this, menu_selector(GJWriteMessagePopup::onSend));
	m_buttonMenu->addChild(sendBtn);
	buttons->addObject(sendBtn);

	GameToolbox::alignItemsHorisontally(buttons, 15.0f, m_buttonMenu->convertToNodeSpace(ccp(center.x, center.y - 120.0f + 22.0f + m_internalLayer->getPosition().y)));

	CCRect bgRect = CCRect(0.0f, 0.0f, 80.0f, 80.0f);

	CCPoint subjectPos = ccp(center.x, center.y + 53.0f);
	CCScale9Sprite* subjectBg = CCScale9Sprite::create("square02_small.png", CCRect(0.0f, 0.0f, 40.0f, 40.0f));
	subjectBg->setOpacity(100);
	subjectBg->setColor(ccc3(0, 0, 0));
	subjectBg->setContentSize(CCSize(370.0f, 28.0f));
	m_internalLayer->addChild(subjectBg, 1);
	subjectBg->setPosition(subjectPos);
	subjectBg->setColor(ccc3(0, 0, 0));

	m_subjectInput = CCTextInputNode::create(370.0f, 50.0f, "Subject", "Thonburi", 24, nullptr);
	m_subjectInput->setProfanityFilter(false);
	m_internalLayer->addChild(m_subjectInput, 20);
	m_subjectInput->setDelegate(this);
	m_subjectInput->setPosition(subjectPos);
	m_subjectInput->setAllowedChars(" abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.,-!?:;)(/\\\"'`*=+-_%[]<>|@&^#{}%$~");
	m_subjectInput->setCharLimit(35);
	m_subjectInput->getTextField()->setVisible(false);
	m_subjectInput->setTag(0);

	m_subjectArea = TextArea::create("", "chatFont.fnt", 1.0f, 305.0f, ccp(0.0f, 0.5f), 20.0f, true);
	m_internalLayer->addChild(m_subjectArea, 2);
	m_subjectArea->setPosition(subjectPos);
	m_subjectArea->setAnchorPoint(ccp(0.0f, 1.0f));
	m_subjectArea->setPosition(subjectPos + ccp(-179.0f, 0.0f));

	m_subjectCountLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", 200)->getCString(), "chatFont.fnt");
	m_internalLayer->addChild(m_subjectCountLabel, 2);
	m_subjectCountLabel->setAnchorPoint(ccp(1.0f, 0.5f));
	m_subjectCountLabel->setPosition(subjectPos + ccp(175.0f, 0.0f));

	updateSubject("");

	CCPoint bodyPos = ccp(center.x, center.y - 25.0f);
	CCScale9Sprite* bodyBg = CCScale9Sprite::create("square02b_001.png", bgRect);
	bodyBg->setOpacity(100);
	bodyBg->setContentSize(CCSize(370.0f, 106.0f));
	m_internalLayer->addChild(bodyBg, 1);
	bodyBg->setPosition(bodyPos);
	bodyBg->setColor(ccc3(0, 0, 0));

	m_bodyInput = CCTextInputNode::create(370.0f, 50.0f, "Message", "Thonburi", 24, nullptr);
	m_bodyInput->setProfanityFilter(false);
	m_internalLayer->addChild(m_bodyInput, 20);
	m_bodyInput->setDelegate(this);
	m_bodyInput->setPosition(bodyPos);
	m_bodyInput->setAllowedChars(" abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.,-!?:;)(/\\\"'`*=+-_%[]<>|@&^#{}%$~");
	m_bodyInput->setCharLimit(200);
	m_bodyInput->getTextField()->setVisible(false);
	m_bodyInput->setTag(1);
	m_bodyInput->setContentSize(CCSize(370.0f, 96.0f));
	// TODO(CCTextInputNode::setForceOffset): 2.011 calls the virtual setForceOffset(true) (vtable 0x278); forceOffset() sets the same flag
	m_bodyInput->forceOffset();

	m_bodyArea = TextArea::create("", "chatFont.fnt", 1.0f, 305.0f, ccp(0.0f, 1.0f), 20.0f, true);
	m_internalLayer->addChild(m_bodyArea, 2);
	m_bodyArea->setPosition(bodyPos);
	m_bodyArea->setAnchorPoint(ccp(0.0f, 1.0f));
	m_bodyArea->setPosition(bodyPos + ccp(-179.0f, 47.0f));

	m_bodyCountLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", 200)->getCString(), "chatFont.fnt");
	m_internalLayer->addChild(m_bodyCountLabel, 2);
	m_bodyCountLabel->setAnchorPoint(ccp(1.0f, 0.5f));
	m_bodyCountLabel->setPosition(210.0f + center.x - 10.0f, 120.0f + center.y - 14.0f);

	updateBody("");

	CCMenuItemSpriteExtra* resetBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_resetBtn_001.png"), nullptr, this, menu_selector(GJWriteMessagePopup::onClearBody));
	m_buttonMenu->addChild(resetBtn);
	resetBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f + 210.0f - 18.0f, winSize.height * 0.5f - 120.0f + 20.0f)));

	if (reply) {
		m_subjectInput->setString(reply->getSubject());
		m_bodyInput->setString(reply->getBody());
	}
	return true;
}

void GJWriteMessagePopup::registerWithTouchDispatcher()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, -500, true);
}

void GJWriteMessagePopup::keyBackClicked()
{
	onClose(nullptr);
}

void GJWriteMessagePopup::onClose(CCObject* sender)
{
	closeMessagePopup(false);
}

void GJWriteMessagePopup::closeMessagePopup(bool sent)
{
	m_bodyInput->onClickTrackNode(false);
	m_subjectInput->onClickTrackNode(false);

	if (!sent && m_replyID) {
		if (m_body.size() != 0) {
			GJUserMessage* reply = GJUserMessage::create();
			reply->setBody(m_body);
			reply->setSubject(m_subject);
			GameLevelManager::sharedState()->storeUserMessageReply(m_replyID, reply);
		}
		GJUserMessage* message = GameLevelManager::sharedState()->getStoredUserMessage(m_replyID);
		if (message) {
			GJMessagePopup* popup = GJMessagePopup::create(message);
			popup->setShowInstant(true);
			popup->show();
		}
	}

	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

void GJWriteMessagePopup::onSend(CCObject* sender)
{
	m_bodyInput->onClickTrackNode(false);
	m_subjectInput->onClickTrackNode(false);

	if (m_subject.size() == 0) {
		FLAlertLayer::create(nullptr, "No subject", "You must enter a <cg>subject</c> for the message", "Ok", nullptr, 380.0f, false, 0.0f)->show();
		return;
	}
	if (m_body.size() == 0) {
		FLAlertLayer::create(nullptr, "No message", "You can't send an <cr>empty</c> message.", "Ok", nullptr, 380.0f, false, 0.0f)->show();
		return;
	}

	GameLevelManager::sharedState()->setMsgUDelegate(this);
	GameLevelManager::sharedState()->uploadUserMessage(m_accountID, m_subject, m_body);
	m_uploadPopup = UploadActionPopup::create(this, "Sending...");
	m_uploadPopup->show();
}

void GJWriteMessagePopup::uploadMessageFinished(int accountID)
{
	if (m_accountID != accountID || !m_uploadPopup)
		return;

	m_uploadPopup->showSuccessMessage("Message sent!");
	m_sent = true;
}

void GJWriteMessagePopup::uploadMessageFailed(int accountID)
{
	if (m_accountID != accountID || !m_uploadPopup)
		return;

	m_uploadPopup->showFailMessage("Failed. Please try again later.");
}

void GJWriteMessagePopup::onClosePopup(UploadActionPopup* popup)
{
	popup->closePopup();
	if (m_uploadPopup == popup)
		m_uploadPopup = nullptr;
	if (m_sent)
		closeMessagePopup(true);
}

void GJWriteMessagePopup::onClearBody(CCObject* sender)
{
	FLAlertLayer* alert = FLAlertLayer::create(this, "Reset Message", "Are you sure you want to reset this message?", "Cancel", "Reset", 380.0f, false, 0.0f);
	alert->getBtn2()->updateBGImage("GJ_button_05.png");
	alert->setTag(1);
	alert->show();
}

void GJWriteMessagePopup::FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked)
{
	if (button2Clicked && layer->getTag() == 1)
		m_bodyInput->setString("");
}

void GJWriteMessagePopup::textInputOpened(CCTextInputNode* input)
{
	std::string text = input->getString();
	int tag = input->getTag();
	if (tag == 0)
		m_subjectArea->setString(text);
	else if (tag == 1)
		m_bodyArea->setString(text);
}

void GJWriteMessagePopup::textInputClosed(CCTextInputNode* input)
{
	textChanged(input);
}

void GJWriteMessagePopup::textChanged(CCTextInputNode* input)
{
	std::string text = input->getString();
	int tag = input->getTag();
	if (tag == 0)
		updateSubject(text.c_str());
	else if (tag == 1)
		updateBody(text.c_str());
}

void GJWriteMessagePopup::textInputReturn(CCTextInputNode* input)
{
	m_internalLayer->stopAllActions();
	m_internalLayer->runAction(CCMoveTo::create(0.2f, ccp(0.0f, 0.0f)));
}

void GJWriteMessagePopup::textInputShouldOffset(CCTextInputNode* input, float offset)
{
	m_internalLayer->stopAllActions();
	m_internalLayer->runAction(CCMoveTo::create(0.2f, ccp(0.0f, offset)));
}

void GJWriteMessagePopup::updateSubject(std::string text)
{
	updateText(text, 0);
}

void GJWriteMessagePopup::updateBody(std::string text)
{
	updateText(text, 1);
}

void GJWriteMessagePopup::updateText(std::string text, int field)
{
	std::string placeholder = "";
	TextArea* area;
	if (field == 0) {
		m_subject = text;
		area = m_subjectArea;
		placeholder = "Subject";
	} else {
		m_body = text;
		area = m_bodyArea;
		placeholder = "Message";
	}

	if (text.size() == 0) {
		area->setString(placeholder);
		area->colorAllCharactersTo(ccc3(200, 200, 200));
		if (field == 1) {
			area->setScale(1.0f);
			area->setMaxWidth(290.0f);
		}
	} else {
		if (field == 1) {
			int length = m_body.size();
			float scale = 0.94f;
			if (length <= 180) {
				scale = 0.96f;
				if (length <= 150) {
					scale = 0.98f;
					if (length <= 100)
						scale = 1.0f;
				}
			}
			area->setScale(scale);
			area->setMaxWidth(290.0f / scale);
		}
		area->setString(text.c_str());
		area->colorAllCharactersTo(ccc3(255, 255, 255));
	}
	updateCharCountLabel(field);
}

void GJWriteMessagePopup::updateCharCountLabel(int field)
{
	int length;
	CCLabelBMFont* label;
	int limit;
	float fadeLimit;
	float warnLimit;
	if (field == 0) {
		length = m_subject.size();
		label = m_subjectCountLabel;
		limit = 35;
		fadeLimit = 24.5f;
		warnLimit = 35.0f * 0.9f;
	} else {
		length = m_body.size();
		label = m_bodyCountLabel;
		limit = 200;
		fadeLimit = 140.0f;
		warnLimit = 200.0f * 0.9f;
	}

	if (fadeLimit > (float)length) {
		label->setOpacity(100);
		label->setColor(ccc3(255, 255, 255));
	} else if (warnLimit > (float)length) {
		label->setOpacity(255);
		label->setColor(ccc3(255, 255, 255));
	} else {
		label->setOpacity(255);
		label->setColor(ccc3(255, 0, 0));
	}
	label->setString(CCString::createWithFormat("%i", limit - length)->getCString());
}
