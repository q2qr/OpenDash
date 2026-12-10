#include "GJUserCell.h"
#include "GJUserScore.h"
#include "GJFriendRequest.h"
#include "GJWriteMessagePopup.h"
#include "FriendRequestPopup.h"
#include "GameLevelManager.h"
#include "GameManager.h"
#include "GJHttpResult.h"
#include "ProfilePage.h"
#include "SimplePlayer.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;

GJUserCell::GJUserCell(const char* identifier, float width, float height) : TableViewCell(identifier, width, height)
{
	init();
}

GJUserCell::~GJUserCell()
{
	if (m_uploadPopup)
		m_uploadPopup->setDelegate(nullptr);
	CC_SAFE_RELEASE(m_userScore);
}

bool GJUserCell::init()
{
	m_userScore = nullptr;
	m_uploadPopup = nullptr;
	return true;
}

void GJUserCell::draw()
{
	CCSize size(m_width, m_height);
	ccDrawColor4B(0, 0, 0, 75);
	glLineWidth(2.0f);
	ccDrawLine(ccp(1.0f, size.height), ccp(size.width - 1.0f, size.height));
	ccDrawLine(ccp(1.0f, 0.0f), ccp(size.width - 1.0f, 0.0f));
}

void GJUserCell::updateBGColor(int index)
{
	if (index & 1)
		m_backgroundLayer->setColor(ccc3(194, 114, 62));
	else
		m_backgroundLayer->setColor(ccc3(161, 88, 44));
	m_backgroundLayer->setOpacity(255);
}

void GJUserCell::loadFromScore(GJUserScore* score)
{
	m_mainLayer->removeAllChildrenWithCleanup(true);
	if (m_userScore) {
		m_userScore->release();
		m_userScore = nullptr;
	}
	if (!score)
		return;

	m_userScore = score;
	score->retain();

	bool isBlocked = score->getFriendStatus() == GJFriendStatus::Blocked;
	bool isOutgoing = score->getFriendStatus() == GJFriendStatus::OutgoingRequest;
	m_userScore->getIconType(); // result unused in 2.011

	SimplePlayer* player = SimplePlayer::create(1);
	m_mainLayer->addChild(player, 1);
	player->setScale(1.0f);
	player->setPosition(ccp(30.0f, m_height * 0.5f));
	player->setColor(GameManager::sharedState()->colorForIdx(m_userScore->getColor1()));
	player->setSecondColor(GameManager::sharedState()->colorForIdx(m_userScore->getColor2()));
	player->setUseGlow(m_userScore->getSpecial() == 2 || m_userScore->getGlow());
	player->updatePlayerFrame(m_userScore->getIcon(), (IconType)m_userScore->getIconType());
	player->updateColors();

	CCMenu* menu = CCMenu::create(nullptr);
	m_mainLayer->addChild(menu);

	if (m_userScore->getUserName().size() == 0)
		m_userScore->setUserName("-");

	CCLabelBMFont* nameLabel = CCLabelBMFont::create(m_userScore->getUserName().c_str(), "bigFont.fnt");
	nameLabel->limitLabelWidth(150.0f, 0.8f, 0.0f);
	CCPoint namePos = player->getPosition() + ccp(nameLabel->getScale() * (nameLabel->getContentSize().width * 0.5f) + 35.0f, 0.0f);
	CCMenuItemSpriteExtra* nameBtn = CCMenuItemSpriteExtra::create(nameLabel, nullptr, this, menu_selector(GJUserCell::onViewProfile));
	menu->addChild(nameBtn);
	nameBtn->setPosition(menu->convertToNodeSpace(namePos));

	if (isBlocked || isOutgoing) {
		ButtonSprite* buttonSpr;
		CCMenuItemSpriteExtra* button;
		if (isBlocked) {
			nameBtn->setEnabled(false);
			buttonSpr = ButtonSprite::create("Unblock", 50, 0, 0.6f, false, "bigFont.fnt", "GJ_button_05.png", 28.0f);
			button = CCMenuItemSpriteExtra::create(buttonSpr, nullptr, this, menu_selector(GJUserCell::onUnblockUser));
		} else {
			buttonSpr = ButtonSprite::create("Cancel", 50, 0, 0.6f, false, "bigFont.fnt", "GJ_button_05.png", 28.0f);
			button = CCMenuItemSpriteExtra::create(buttonSpr, nullptr, this, menu_selector(GJUserCell::onCancelFriendRequest));
		}
		button->setSizeMult(1.5f);
		menu->addChild(button);
		button->setPosition(menu->convertToNodeSpace(ccp(m_width - buttonSpr->getContentSize().width * 0.5f - 9.0f, m_height * 0.5f)));
	}

	if (score->getFriendStatus() == GJFriendStatus::Friend) {
		if (score->getMessageSetting() != 2) {
			CCSprite* messageSpr = CCSprite::createWithSpriteFrameName("accountBtn_messages_001.png");
			messageSpr->setScale(0.7f);
			CCMenuItemSpriteExtra* messageBtn = CCMenuItemSpriteExtra::create(messageSpr, nullptr, this, menu_selector(GJUserCell::onSendMessage));
			messageBtn->setSizeMult(1.2f);
			menu->addChild(messageBtn);
			messageBtn->setPosition(menu->convertToNodeSpace(ccp(m_width - 60.0f, m_height * 0.5f)));
		}

		CCSprite* removeSpr = CCSprite::createWithSpriteFrameName("accountBtn_removeFriend_001.png");
		removeSpr->setScale(0.7f);
		CCMenuItemSpriteExtra* removeBtn = CCMenuItemSpriteExtra::create(removeSpr, nullptr, this, menu_selector(GJUserCell::onRemoveFriend));
		removeBtn->setSizeMult(1.2f);
		menu->addChild(removeBtn);
		removeBtn->setPosition(menu->convertToNodeSpace(ccp(m_width - 24.0f, m_height * 0.5f)));
	}

	if (m_userScore->getIsNewRelation() && !isBlocked && !isOutgoing) {
		CCLabelBMFont* newLabel = CCLabelBMFont::create("New!", "goldFont.fnt");
		newLabel->setScale(0.5f);
		newLabel->setAnchorPoint(ccp(0.0f, 0.5f));
		m_mainLayer->addChild(newLabel, 10);
		newLabel->setTag(100);
		newLabel->setPosition(namePos + ccp(nameLabel->getScale() * (nameLabel->getContentSize().width * 0.5f) + 10.0f, 0.0f));
	}
}

void GJUserCell::onViewProfile(CCObject* sender)
{
	if (m_userScore && m_userScore->getAccountID() > 0)
		ProfilePage::create(m_userScore->getAccountID(), false)->show();
}

void GJUserCell::onSendMessage(CCObject* sender)
{
	if (m_userScore && m_userScore->getAccountID() > 0)
		GJWriteMessagePopup::create(m_userScore->getAccountID(), 0)->show();
}

void GJUserCell::onViewFriendRequest(CCObject* sender)
{
	if (!m_userScore || m_userScore->getAccountID() <= 0)
		return;

	GJFriendRequest* request = GameLevelManager::sharedState()->friendRequestFromAccountID(m_userScore->getAccountID());
	if (!request)
		return;

	if (m_userScore->getIsNewRelation()) {
		CCNode* newLabel = m_mainLayer->getChildByTag(100);
		if (newLabel)
			newLabel->setVisible(false);
		m_userScore->setIsNewRelation(false);
	}
	FriendRequestPopup::create(request)->show();
}

void GJUserCell::onCancelFriendRequest(CCObject* sender)
{
	if (!m_userScore || m_userScore->getAccountID() <= 0)
		return;

	FLAlertLayer* alert = FLAlertLayer::create(this, "Cancel friend request", "Are you sure you want to remove this friend request?", "Back", "Remove", 380.0f, false, 0.0f);
	alert->getBtn2()->updateBGImage("GJ_button_06.png");
	alert->setTag(3);
	alert->show();
}

void GJUserCell::onRemoveFriend(CCObject* sender)
{
	if (!m_userScore || m_userScore->getAccountID() <= 0)
		return;

	std::string text = CCString::createWithFormat("Are you sure you want to <cr>remove</c> <cy>%s</c> from your friends list?", m_userScore->getUserName().c_str())->getCString();
	FLAlertLayer* alert = FLAlertLayer::create(this, "Unfriend", text, "Back", "Unfriend", 380.0f, false, 0.0f);
	alert->getBtn2()->updateBGImage("GJ_button_06.png");
	alert->setTag(2);
	alert->show();
}

void GJUserCell::onUnblockUser(CCObject* sender)
{
	if (!m_userScore || m_userScore->getAccountID() <= 0)
		return;

	std::string text = CCString::createWithFormat("Are you sure you want to <cl>unblock</c> <cy>%s</c>?", m_userScore->getUserName().c_str())->getCString();
	FLAlertLayer* alert = FLAlertLayer::create(this, "Unblock user", text, "Back", "Unblock", 300.0f);
	alert->setTag(1);
	alert->getBtn2()->updateBGImage("GJ_button_05.png");
	alert->show();
}

void GJUserCell::FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked)
{
	if (!button2Clicked)
		return;

	if (layer->getTag() == 1) {
		if (!m_userScore)
			return;
		if (!GameLevelManager::sharedState()->unblockUser(m_userScore->getAccountID()))
			return;
		GameLevelManager::sharedState()->setUActionDelegate(this);
		if (m_uploadPopup)
			m_uploadPopup->setDelegate(nullptr);
		m_uploadPopup = UploadActionPopup::create(this, "Unblocking user...");
		m_uploadPopup->show();
	} else if (layer->getTag() == 2) {
		if (!m_userScore)
			return;
		if (!GameLevelManager::sharedState()->removeFriend(m_userScore->getAccountID()))
			return;
		GameLevelManager::sharedState()->setUActionDelegate(this);
		if (m_uploadPopup)
			m_uploadPopup->setDelegate(nullptr);
		m_uploadPopup = UploadActionPopup::create(this, "Removing Friend...");
		m_uploadPopup->show();
	} else if (layer->getTag() == 3) {
		if (!GameLevelManager::sharedState()->deleteSentFriendRequest(m_userScore->getAccountID()))
			return;
		GameLevelManager::sharedState()->setUActionDelegate(this);
		m_uploadPopup = UploadActionPopup::create(this, "Removing Friend Request...");
		m_uploadPopup->show();
	}
}

void GJUserCell::onClosePopup(UploadActionPopup* popup)
{
	popup->closePopup();
	m_uploadPopup = nullptr;
}

void GJUserCell::uploadActionFinished(int id, int type)
{
	if (m_userScore->getAccountID() != id || !m_uploadPopup)
		return;

	std::string text = "Unknown action finished";
	if (type == (int)GJHttpType::DeleteFriendRequest)
		text = "Request removed!";
	else if (type == (int)GJHttpType::RemoveFriend)
		text = "Friend removed!";
	else if (type == (int)GJHttpType::UnblockUser)
		text = "User unblocked!";
	m_uploadPopup->showSuccessMessage(text);
	m_uploadPopup->setDelegate(nullptr);
	m_uploadPopup = nullptr;
}

void GJUserCell::uploadActionFailed(int id, int type)
{
	if (m_userScore->getAccountID() != id || !m_uploadPopup)
		return;

	m_uploadPopup->showFailMessage("Failed. Please try again later.");
	m_uploadPopup->setDelegate(nullptr);
	m_uploadPopup = nullptr;
}
