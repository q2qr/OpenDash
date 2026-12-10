#include "GJMessageCell.h"
#include "GJUserMessage.h"
#include "GJUserScore.h"
#include "GJMessagePopup.h"
#include "GameLevelManager.h"
#include "GJAccountManager.h"
#include "ProfilePage.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "RT_COCOS/CCMenuItemToggler.h"
USING_NS_CC;

GJMessageCell::GJMessageCell(const char* identifier, float width, float height) : TableViewCell(identifier, width, height)
{
	init();
}

GJMessageCell::~GJMessageCell()
{
	if (GameLevelManager::sharedState()->getUActionDelegate() == this)
		GameLevelManager::sharedState()->setUActionDelegate(nullptr);
	if (m_uploadPopup)
		m_uploadPopup->setDelegate(nullptr);
	CC_SAFE_RELEASE(m_message);
}

bool GJMessageCell::init()
{
	m_message = nullptr;
	m_uploadPopup = nullptr;
	m_toggler = nullptr;
	return true;
}

void GJMessageCell::draw()
{
	CCSize size(m_width, m_height);
	ccDrawColor4B(0, 0, 0, 75);
	glLineWidth(2.0f);
	ccDrawLine(ccp(1.0f, size.height), ccp(size.width - 1.0f, size.height));
	ccDrawLine(ccp(1.0f, 0.0f), ccp(size.width - 1.0f, 0.0f));
}

void GJMessageCell::loadFromMessage(GJUserMessage* message)
{
	m_mainLayer->removeAllChildrenWithCleanup(true);
	if (!message)
		return;

	CC_SAFE_RELEASE(m_message);
	m_message = message;
	message->retain();

	CCLabelBMFont* subjectLabel = CCLabelBMFont::create(m_message->getSubject().c_str(), "bigFont.fnt");
	m_mainLayer->addChild(subjectLabel);
	subjectLabel->setAnchorPoint(ccp(0.0f, 0.5f));
	subjectLabel->setScale(1.0f);
	subjectLabel->setPosition(ccp(38.0f, m_height * 0.5f + 14.0f));
	subjectLabel->limitLabelWidth(180.0f, 0.5f, 0.0f);

	ButtonSprite* viewSpr = ButtonSprite::create("View", 50, 0, 0.6f, false, "bigFont.fnt", "GJ_button_01.png", 25.0f);
	CCMenuItemSpriteExtra* viewBtn = CCMenuItemSpriteExtra::create(viewSpr, nullptr, this, menu_selector(GJMessageCell::onViewMessage));
	viewBtn->setSizeMult(1.1f);
	CCMenu* menu = CCMenu::create(viewBtn, nullptr);
	m_mainLayer->addChild(menu);
	menu->setPosition(ccp(m_width - viewSpr->getContentSize().width * 0.5f - 45.0f, m_height * 0.5f));

	ButtonSprite* deleteSpr = ButtonSprite::create("X", 50, 0, 0.6f, false, "bigFont.fnt", "GJ_button_06.png", 31.25f);
	deleteSpr->setScale(0.8f);
	// TODO(ButtonSprite::getBtnLabel): needed here (2.011 virtual getter)
	deleteSpr->getBtnLabel()->setPosition(deleteSpr->getBtnLabel()->getPosition() + ccp(1.5f, -0.5f));
	CCMenuItemSpriteExtra* deleteBtn = CCMenuItemSpriteExtra::create(deleteSpr, nullptr, this, menu_selector(GJMessageCell::onDeleteMessage));
	deleteBtn->setSizeMult(1.1f);
	menu->addChild(deleteBtn);
	deleteBtn->setPosition(menu->convertToNodeSpace(ccp(m_width - 22.0f, m_height * 0.5f)));

	std::string prefix = m_message->getIsSender() ? "To:" : "From:";
	CCLabelBMFont* nameLabel = CCLabelBMFont::create(CCString::createWithFormat("%s %s", prefix.c_str(), m_message->getUserName().c_str())->getCString(), "goldFont.fnt");
	nameLabel->setScale(1.0f);
	nameLabel->limitLabelWidth(140.0f, 0.5f, 0.0f);
	CCPoint namePos = subjectLabel->getPosition() + ccp(nameLabel->getContentSize().width * 0.5f * nameLabel->getScale() + 1.0f, -15.0f);
	CCMenuItemSpriteExtra* nameBtn = CCMenuItemSpriteExtra::create(nameLabel, nullptr, this, menu_selector(GJMessageCell::onViewProfile));
	menu->addChild(nameBtn);
	nameBtn->setPosition(menu->convertToNodeSpace(namePos));

	if (m_message->getDate().size() != 0) {
		CCLabelBMFont* dateLabel = CCLabelBMFont::create(CCString::createWithFormat("%s ago", m_message->getDate().c_str())->getCString(), "chatFont.fnt");
		m_mainLayer->addChild(dateLabel, 1);
		dateLabel->setAnchorPoint(ccp(0.0f, 0.5f));
		dateLabel->setScale(0.5f);
		dateLabel->setColor(ccc3(0, 0, 0));
		dateLabel->setOpacity(125);
		dateLabel->setPosition(ccp(subjectLabel->getPosition().x + 3.0f, 10.0f));
	}

	CCSprite* checkOn = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
	CCSprite* checkOff = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");
	checkOn->setScale(0.7f);
	checkOff->setScale(0.7f);
	m_toggler = CCMenuItemToggler::create(checkOff, checkOn, this, menu_selector(GJMessageCell::onToggle));
	m_toggler->toggle(m_message->getIsToggled());
	menu->addChild(m_toggler);
	m_toggler->setPosition(menu->convertToNodeSpace(ccp(20.0f, m_height * 0.5f)));
	m_toggler->setSizeMult(1.2f);

	if (!m_message->getIsRead() && !m_message->getIsSender()) {
		CCLabelBMFont* newLabel = CCLabelBMFont::create("!", "bigFont.fnt");
		newLabel->setColor(ccc3(0, 255, 0));
		newLabel->setScale(0.5f);
		newLabel->setAnchorPoint(ccp(0.0f, 0.5f));
		m_mainLayer->addChild(newLabel, 10);
		newLabel->setPosition(subjectLabel->getPosition() + ccp(subjectLabel->getContentSize().width * subjectLabel->getScale() + 5.0f, 0.0f));
		newLabel->setTag(100);
	}
}

void GJMessageCell::markAsRead()
{
	if (m_message->getIsRead())
		return;

	m_message->setIsRead(true);
	CCNode* newLabel = m_mainLayer->getChildByTag(100);
	if (newLabel)
		newLabel->setVisible(false);

	GJUserScore* score = GameLevelManager::sharedState()->userInfoForAccountID(GJAccountManager::sharedState()->getAccountID());
	if (score) {
		int newMessages = score->getNewMessages() - 1;
		if (newMessages < 0)
			newMessages = 0;
		score->setNewMessages(newMessages);
	}
}

void GJMessageCell::onViewMessage(CCObject* sender)
{
	if (!m_message)
		return;

	markAsRead();
	GJUserMessage* message = GameLevelManager::sharedState()->getStoredUserMessage(m_message->getMessageID());
	if (!message)
		message = m_message;
	GJMessagePopup::create(message)->show();
}

void GJMessageCell::onViewProfile(CCObject* sender)
{
	if (m_message && m_message->getAccountID() > 0)
		ProfilePage::create(m_message->getAccountID(), false)->show();
}

void GJMessageCell::onToggle(CCObject* sender)
{
	if (m_message)
		m_message->setIsToggled(!m_message->getIsToggled());
}

void GJMessageCell::updateToggle()
{
	if (m_message && m_toggler)
		m_toggler->toggle(m_message->getIsToggled());
}

void GJMessageCell::onDeleteMessage(CCObject* sender)
{
	if (!m_message || m_message->getAccountID() <= 0)
		return;

	FLAlertLayer* alert = FLAlertLayer::create(this, "Delete", "Are you sure you want to <cr>delete</c> this message?", "Back", "Delete", 380.0f, false, 0.0f);
	alert->getBtn2()->updateBGImage("GJ_button_06.png");
	alert->setTag(1);
	alert->show();
}

void GJMessageCell::FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked)
{
	if (!button2Clicked || layer->getTag() != 1 || !m_message)
		return;

	markAsRead();
	if (!GameLevelManager::sharedState()->deleteUserMessages(m_message, nullptr, m_message->getIsSender()))
		return;

	GameLevelManager::sharedState()->setUActionDelegate(this);
	if (m_uploadPopup)
		m_uploadPopup->setDelegate(nullptr);
	m_uploadPopup = UploadActionPopup::create(this, "Deleting message...");
	m_uploadPopup->show();
}

void GJMessageCell::uploadActionFinished(int id, int type)
{
	if (m_message->getMessageID() != id || !m_uploadPopup)
		return;

	std::string text = "Unknown action finished";
	if (type == (int)GJHttpType::DeleteUserMessages)
		text = "Message removed!";
	m_uploadPopup->showSuccessMessage(text);
	m_uploadPopup->setDelegate(nullptr);
	m_uploadPopup = nullptr;
}

void GJMessageCell::uploadActionFailed(int id, int type)
{
	if (m_message->getMessageID() != id || !m_uploadPopup)
		return;

	m_uploadPopup->showFailMessage("Failed. Please try again later.");
	m_uploadPopup->setDelegate(nullptr);
	m_uploadPopup = nullptr;
}

void GJMessageCell::onClosePopup(UploadActionPopup* popup)
{
	popup->closePopup();
	m_uploadPopup = nullptr;
}

void GJMessageCell::updateBGColor(int index)
{
	if (index & 1)
		m_backgroundLayer->setColor(ccc3(194, 114, 62));
	else
		m_backgroundLayer->setColor(ccc3(161, 88, 44));
	m_backgroundLayer->setOpacity(255);
}
