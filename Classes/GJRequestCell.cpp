#include "GJRequestCell.h"
#include "GJUserScore.h"
#include "GJFriendRequest.h"
#include "FriendRequestPopup.h"
#include "GameLevelManager.h"
#include "GameManager.h"
#include "GJAccountManager.h"
#include "GJHttpResult.h"
#include "ProfilePage.h"
#include "SimplePlayer.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "RT_COCOS/CCMenuItemToggler.h"
USING_NS_CC;

GJRequestCell::GJRequestCell(const char* identifier, float width, float height) : TableViewCell(identifier, width, height)
{
	init();
}

GJRequestCell::~GJRequestCell()
{
	if (GameLevelManager::sharedState()->getUActionDelegate() == this)
		GameLevelManager::sharedState()->setUActionDelegate(nullptr);
	if (m_uploadPopup)
		m_uploadPopup->setDelegate(nullptr);
	CC_SAFE_RELEASE(m_userScore);
}

bool GJRequestCell::init()
{
	m_userScore = nullptr;
	m_uploadPopup = nullptr;
	m_toggler = nullptr;
	return true;
}

void GJRequestCell::draw()
{
	CCSize size(m_width, m_height);
	ccDrawColor4B(0, 0, 0, 75);
	glLineWidth(2.0f);
	ccDrawLine(ccp(1.0f, size.height), ccp(size.width - 1.0f, size.height));
	ccDrawLine(ccp(1.0f, 0.0f), ccp(size.width - 1.0f, 0.0f));
}

void GJRequestCell::updateBGColor(int index)
{
	if (index & 1)
		m_backgroundLayer->setColor(ccc3(194, 114, 62));
	else
		m_backgroundLayer->setColor(ccc3(161, 88, 44));
	m_backgroundLayer->setOpacity(255);
}

void GJRequestCell::loadFromScore(GJUserScore* score)
{
	m_mainLayer->removeAllChildrenWithCleanup(true);
	if (!score)
		return;

	score->retain();
	CC_SAFE_RELEASE(m_userScore);
	m_userScore = score;

	float iconScale = 1.0f;
	if (score->getIconType() == (int)IconType::Ship)
		iconScale = 0.9f;

	SimplePlayer* player = SimplePlayer::create(1);
	m_mainLayer->addChild(player, 1);
	player->setScale(0.9f * iconScale);
	player->setPosition(ccp(60.0f, m_height * 0.5f));
	player->setColor(GameManager::sharedState()->colorForIdx(m_userScore->getColor1()));
	player->setSecondColor(GameManager::sharedState()->colorForIdx(m_userScore->getColor2()));
	player->setUseGlow(m_userScore->getSpecial() == 2);
	player->updatePlayerFrame(m_userScore->getIcon(), (IconType)m_userScore->getIconType());
	player->updateColors();

	CCMenu* menu = CCMenu::create(nullptr);
	m_mainLayer->addChild(menu);

	if (m_userScore->getUserName().size() == 0)
		m_userScore->setUserName("-");

	CCLabelBMFont* nameLabel = CCLabelBMFont::create(m_userScore->getUserName().c_str(), "bigFont.fnt");
	nameLabel->limitLabelWidth(120.0f, 0.8f, 0.0f);
	CCPoint namePos = player->getPosition() + ccp(nameLabel->getScale() * (nameLabel->getContentSize().width * 0.5f) + 25.0f, 0.0f);
	CCMenuItemSpriteExtra* nameBtn = CCMenuItemSpriteExtra::create(nameLabel, nullptr, this, menu_selector(GJRequestCell::onViewProfile));
	menu->addChild(nameBtn);
	nameBtn->setPosition(menu->convertToNodeSpace(namePos));

	ButtonSprite* viewSpr = ButtonSprite::create("View", 50, 0, 0.6f, false, "bigFont.fnt", "GJ_button_01.png", 25.0f);
	CCMenuItemSpriteExtra* viewBtn = CCMenuItemSpriteExtra::create(viewSpr, nullptr, this, menu_selector(GJRequestCell::onViewFriendRequest));
	viewBtn->setSizeMult(1.5f);
	menu->addChild(viewBtn);
	viewBtn->setPosition(menu->convertToNodeSpace(ccp(m_width - viewSpr->getContentSize().width * 0.5f - 45.0f, m_height * 0.5f)));

	ButtonSprite* deleteSpr = ButtonSprite::create("X", 50, 0, 0.6f, false, "bigFont.fnt", "GJ_button_06.png", 31.25f);
	deleteSpr->setScale(0.8f);
	// TODO(ButtonSprite::getBtnLabel): needed here (2.011 virtual getter)
	deleteSpr->getBtnLabel()->setPosition(deleteSpr->getBtnLabel()->getPosition() + ccp(1.5f, -0.5f));
	CCMenuItemSpriteExtra* deleteBtn = CCMenuItemSpriteExtra::create(deleteSpr, nullptr, this, menu_selector(GJRequestCell::onDeleteRequest));
	deleteBtn->setSizeMult(1.5f);
	menu->addChild(deleteBtn);
	deleteBtn->setPosition(menu->convertToNodeSpace(ccp(m_width - 22.0f, m_height * 0.5f)));

	CCSprite* checkOn = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
	CCSprite* checkOff = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");
	checkOn->setScale(0.7f);
	checkOff->setScale(0.7f);
	m_toggler = CCMenuItemToggler::create(checkOff, checkOn, this, menu_selector(GJRequestCell::onToggle));
	m_toggler->toggle(m_userScore->getIsToggled());
	menu->addChild(m_toggler);
	m_toggler->setPosition(menu->convertToNodeSpace(ccp(20.0f, m_height * 0.5f)));
	m_toggler->setSizeMult(1.2f);

	if (m_userScore->getIsNewRelation()) {
		CCLabelBMFont* newLabel = CCLabelBMFont::create("!", "bigFont.fnt");
		newLabel->setColor(ccc3(0, 255, 0));
		newLabel->setScale(0.5f);
		newLabel->setAnchorPoint(ccp(0.0f, 0.5f));
		m_mainLayer->addChild(newLabel, 10);
		newLabel->setTag(100);
		newLabel->setPosition(namePos + ccp(nameLabel->getScale() * (nameLabel->getContentSize().width * 0.5f) + 5.0f, 0.0f));
	}
}

void GJRequestCell::markAsRead()
{
	if (!m_userScore->getIsNewRelation())
		return;

	CCNode* newLabel = m_mainLayer->getChildByTag(100);
	if (newLabel)
		newLabel->setVisible(false);
	m_userScore->setIsNewRelation(false);

	GJUserScore* score = GameLevelManager::sharedState()->userInfoForAccountID(GJAccountManager::sharedState()->getAccountID());
	if (!score)
		return;
	int newRequests = score->getNewRequests() - 1;
	if (newRequests < 0)
		newRequests = 0;
	score->setNewRequests(newRequests);
}

void GJRequestCell::onToggle(CCObject* sender)
{
	if (m_userScore)
		m_userScore->setIsToggled(!m_userScore->getIsToggled());
}

void GJRequestCell::updateToggle()
{
	if (m_userScore && m_toggler)
		m_toggler->toggle(m_userScore->getIsToggled());
}

void GJRequestCell::onViewProfile(CCObject* sender)
{
	if (m_userScore && m_userScore->getAccountID() > 0)
		ProfilePage::create(m_userScore->getAccountID(), false)->show();
}

void GJRequestCell::onViewFriendRequest(CCObject* sender)
{
	if (!m_userScore || m_userScore->getAccountID() <= 0)
		return;

	GJFriendRequest* request = GameLevelManager::sharedState()->friendRequestFromAccountID(m_userScore->getAccountID());
	if (!request)
		return;

	markAsRead();
	FriendRequestPopup::create(request)->show();
}

void GJRequestCell::onDeleteRequest(CCObject* sender)
{
	if (!m_userScore || m_userScore->getAccountID() <= 0)
		return;

	FLAlertLayer* alert = FLAlertLayer::create(this, "Delete", "Are you sure you want to <cr>delete</c> this friend request?", "Back", "Delete", 380.0f, false, 0.0f);
	alert->getBtn2()->updateBGImage("GJ_button_06.png");
	alert->setTag(1);
	alert->show();
}

void GJRequestCell::FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked)
{
	if (!button2Clicked || layer->getTag() != 1 || !m_userScore)
		return;

	GJFriendRequest* request = GameLevelManager::sharedState()->friendRequestFromAccountID(m_userScore->getAccountID());
	if (!request)
		return;

	markAsRead();
	GameLevelManager::sharedState()->setUActionDelegate(this);
	if (!GameLevelManager::sharedState()->deleteFriendRequests(request->getFromAccountID(), nullptr, false))
		return;

	m_uploadPopup = UploadActionPopup::create(this, "Removing Friend Request...");
	m_uploadPopup->show();
}

void GJRequestCell::onClosePopup(UploadActionPopup* popup)
{
	popup->closePopup();
	m_uploadPopup = nullptr;
}

void GJRequestCell::uploadActionFinished(int id, int type)
{
	if (!m_userScore)
		return;

	GJFriendRequest* request = GameLevelManager::sharedState()->friendRequestFromAccountID(m_userScore->getAccountID());
	if (request && request->getFromAccountID() != id)
		return;
	if (!m_uploadPopup)
		return;

	std::string text = "Unknown action finished";
	if (type == (int)GJHttpType::DeleteFriendRequest)
		text = "Request removed!";
	m_uploadPopup->showSuccessMessage(text);
	m_uploadPopup->setDelegate(nullptr);
	m_uploadPopup = nullptr;
}

void GJRequestCell::uploadActionFailed(int id, int type)
{
	if (!m_userScore)
		return;

	GJFriendRequest* request = GameLevelManager::sharedState()->friendRequestFromAccountID(m_userScore->getAccountID());
	if (request && request->getFromAccountID() != id)
		return;
	if (!m_uploadPopup)
		return;

	m_uploadPopup->showFailMessage("Failed. Please try again later.");
	m_uploadPopup->setDelegate(nullptr);
	m_uploadPopup = nullptr;
}
