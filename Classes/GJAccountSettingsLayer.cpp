#include "GJAccountSettingsLayer.h"
#include "UpdateAccountSettingsPopup.h"
#include "GameLevelManager.h"
#include "GJUserScore.h"
#include "GameToolbox.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "RT_COCOS/CCMenuItemToggler.h"
#include "cocos-ext.h"
#include <cstdlib>
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x3f3080); only these two members are set
GJAccountSettingsLayer::GJAccountSettingsLayer()
{
	m_messageSetting = 0;
	m_friendRequestSetting = 0;
}

// 0x3ed340
GJAccountSettingsLayer::~GJAccountSettingsLayer()
{
	CC_SAFE_RELEASE(m_messageToggles);
	CC_SAFE_RELEASE(m_friendRequestToggles);
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
}

// 0x3f3080
GJAccountSettingsLayer* GJAccountSettingsLayer::create(int accountID)
{
	GJAccountSettingsLayer* pRet = new GJAccountSettingsLayer();
	if (pRet && pRet->init(accountID)) {
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

// 0x3f1d50
bool GJAccountSettingsLayer::init(int accountID)
{
	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);
	if (!initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	setTouchEnabled(true);
	setKeypadEnabled(true);
	setKeyboardEnabled(true);
	m_accountID = accountID;

	GJUserScore* score = GameLevelManager::sharedState()->userInfoForAccountID(accountID);
	if (score) {
		m_messageSetting = score->getMessageSetting();
		m_friendRequestSetting = score->getFriendReqSetting();
		m_youtube = score->getYtUsername();
	}

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0.0f, 0.0f, 80.0f, 80.0f));
	bg->setOpacity(255);
	bg->setContentSize(CCSize(290.0f, 250.0f));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);
	m_controlTouchID = -1;

	CCLabelBMFont* titleLabel = CCLabelBMFont::create("Account Settings", "bigFont.fnt");
	m_internalLayer->addChild(titleLabel, 20);
	titleLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 125.0f - 15.0f));
	titleLabel->setScale(0.7f);

	// messages
	m_messageToggles = CCArray::create();
	m_messageToggles->retain();

	CCPoint messagePos = ccp(winSize.width * 0.5f, winSize.height * 0.5f + 85.0f);
	CCScale9Sprite* messageBg = CCScale9Sprite::create("square02_small.png", CCRect(0.0f, 0.0f, 40.0f, 40.0f));
	messageBg->setOpacity(50);
	messageBg->setContentSize(CCSize(260.0f, 35.0f));
	m_internalLayer->addChild(messageBg, -1);
	messageBg->setPosition(messagePos + ccp(0.0f, -30.0f));

	CCLabelBMFont* messageLabel = CCLabelBMFont::create("Allow messages from:", "goldFont.fnt");
	m_internalLayer->addChild(messageLabel, 20);
	messageLabel->setPosition(messagePos);
	messageLabel->setScale(0.6f);

	CCMenuItemToggler* messageAll = createToggleButton("All", menu_selector(GJAccountSettingsLayer::onMessageSetting), true, m_buttonMenu, messagePos + ccp(-105.0f, -30.0f), 50.0f, 0.4f);
	messageAll->setDontToggle(true);
	messageAll->setTag(0);

	CCMenuItemToggler* messageFriends = createToggleButton("Friends", menu_selector(GJAccountSettingsLayer::onMessageSetting), true, m_buttonMenu, messagePos + ccp(-30.0f, -30.0f), 50.0f, 0.4f);
	messageFriends->setDontToggle(true);
	messageFriends->setTag(1);

	CCMenuItemToggler* messageNone = createToggleButton("None", menu_selector(GJAccountSettingsLayer::onMessageSetting), true, m_buttonMenu, messagePos + ccp(70.0f, -30.0f), 50.0f, 0.4f);
	messageNone->setDontToggle(true);
	messageNone->setTag(2);

	m_messageToggles->addObject(messageAll);
	m_messageToggles->addObject(messageFriends);
	m_messageToggles->addObject(messageNone);

	// friend requests
	m_friendRequestToggles = CCArray::create();
	m_friendRequestToggles->retain();

	CCPoint requestPos = ccp(winSize.width * 0.5f, winSize.height * 0.5f + 25.0f);
	CCScale9Sprite* requestBg = CCScale9Sprite::create("square02_small.png", CCRect(0.0f, 0.0f, 40.0f, 40.0f));
	requestBg->setOpacity(50);
	requestBg->setContentSize(CCSize(260.0f, 35.0f));
	m_internalLayer->addChild(requestBg, -1);
	requestBg->setPosition(requestPos + ccp(0.0f, -30.0f));

	CCLabelBMFont* requestLabel = CCLabelBMFont::create("Allow friend requests from:", "goldFont.fnt");
	m_internalLayer->addChild(requestLabel, 20);
	requestLabel->setPosition(requestPos);
	requestLabel->setScale(0.6f);

	CCMenuItemToggler* requestAll = createToggleButton("All", menu_selector(GJAccountSettingsLayer::onFriendRequests), true, m_buttonMenu, requestPos + ccp(-70.0f, -30.0f), 50.0f, 0.4f);
	requestAll->setDontToggle(true);
	requestAll->setTag(0);

	CCMenuItemToggler* requestNone = createToggleButton("None", menu_selector(GJAccountSettingsLayer::onFriendRequests), true, m_buttonMenu, requestPos + ccp(30.0f, -30.0f), 50.0f, 0.4f);
	requestNone->setDontToggle(true);
	requestNone->setTag(1);

	m_friendRequestToggles->addObject(requestAll);
	m_friendRequestToggles->addObject(requestNone);

	// YouTube
	CCPoint youtubePos = ccp(winSize.width * 0.5f, winSize.height * 0.5f - 65.0f);
	CCLabelBMFont* youtubeLabel = CCLabelBMFont::create("YouTube Username:", "goldFont.fnt");
	m_internalLayer->addChild(youtubeLabel);
	youtubeLabel->setScale(0.6f);
	youtubeLabel->setPosition(youtubePos + ccp(0.0f, 28.0f));

	CCRect youtubeRect = CCRect(0.0f, 0.0f, 40.0f, 40.0f);
	CCScale9Sprite* youtubeBg = CCScale9Sprite::create("square02_small.png", youtubeRect);
	youtubeBg->setOpacity(100);
	youtubeBg->setContentSize(CCSize(260.0f, 30.0f));
	m_internalLayer->addChild(youtubeBg, -1);
	youtubeBg->setPosition(youtubePos);

	m_youtubeInput = CCTextInputNode::create(100.0f, 50.0f, "youtube.com/channel/....", "Thonburi", 24, "bigFont.fnt");
	if (m_youtube.size() != 0)
		m_youtubeInput->setString(m_youtube);
	m_internalLayer->addChild(m_youtubeInput, 20);
	m_youtubeInput->setDelegate(this);
	m_youtubeInput->setPosition(youtubePos);
	m_youtubeInput->setMaxLabelScale(0.7f);
	m_youtubeInput->setMaxLabelWidth(240.0f);
	m_youtubeInput->getTextField()->setVisible(false);
	m_youtubeInput->setCharLimit(30);
	m_youtubeInput->setAllowedChars(" abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-");
	m_youtubeInput->setLabelPlaceholderColor(ccc3(120, 170, 240));
	m_youtubeInput->setLabelPlaceholderScale(0.45f);
	m_youtubeInput->forceOffset();

	CCArray* buttons = CCArray::create();
	CCMenuItemSpriteExtra* cancelBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Cancel", 60, 0, 0.6f, true, "bigFont.fnt", "GJ_button_01.png", 25.0f), nullptr, this, menu_selector(GJAccountSettingsLayer::onClose));
	m_buttonMenu->addChild(cancelBtn);
	buttons->addObject(cancelBtn);

	CCMenuItemSpriteExtra* updateBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Update", 60, 0, 0.6f, true, "bigFont.fnt", "GJ_button_01.png", 25.0f), nullptr, this, menu_selector(GJAccountSettingsLayer::onUpdate));
	m_buttonMenu->addChild(updateBtn);
	buttons->addObject(updateBtn);

	GameToolbox::alignItemsHorisontally(buttons, 20.0f, m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 125.0f + 20.0f)));

	onMessageSetting(nullptr);
	onFriendRequests(nullptr);
	return true;
}

// 0x3f1b20
CCMenuItemToggler* GJAccountSettingsLayer::createToggleButton(std::string text, SEL_MenuHandler selector, bool toggled, CCMenu* menu, CCPoint position, float maxWidth, float maxScale)
{
	CCSprite* onSpr = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
	CCSprite* offSpr = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");
	onSpr->setScale(0.8f);
	offSpr->setScale(0.8f);

	CCMenuItemToggler* toggler = CCMenuItemToggler::create(onSpr, offSpr, this, selector);
	toggler->toggle(toggled);
	menu->addChild(toggler);
	toggler->setPosition(menu->convertToNodeSpace(position));
	toggler->setSizeMult(1.5f);

	CCLabelBMFont* label = CCLabelBMFont::create(text.c_str(), "bigFont.fnt");
	m_internalLayer->addChild(label);
	label->setAnchorPoint(CCPoint(0.0f, 0.5f));
	label->setPosition(position + CCPoint(onSpr->getContentSize().width * 0.5f * 0.8f + 4.0f, 0.0f));
	label->limitLabelWidth(maxWidth, maxScale, 0.0f);
	return toggler;
}

// 0x3ecab0
void GJAccountSettingsLayer::onMessageSetting(CCObject* sender)
{
	if (sender)
		m_messageSetting = static_cast<CCNode*>(sender)->getTag();

	CCObject* obj;
	CCARRAY_FOREACH(m_messageToggles, obj) {
		CCMenuItemToggler* toggler = static_cast<CCMenuItemToggler*>(obj);
		toggler->toggle(toggler->getTag() != m_messageSetting);
	}
}

// 0x3eca10
void GJAccountSettingsLayer::onFriendRequests(CCObject* sender)
{
	if (sender)
		m_friendRequestSetting = static_cast<CCNode*>(sender)->getTag();

	CCObject* obj;
	CCARRAY_FOREACH(m_friendRequestToggles, obj) {
		CCMenuItemToggler* toggler = static_cast<CCMenuItemToggler*>(obj);
		toggler->toggle(toggler->getTag() != m_friendRequestSetting);
	}
}

// 0x3f3b90
void GJAccountSettingsLayer::onUpdate(CCObject* sender)
{
	m_youtubeInput->onClickTrackNode(false);
	m_youtube = m_youtubeInput->getString();
	UpdateAccountSettingsPopup::create(this, m_messageSetting, m_friendRequestSetting, m_youtube)->show();
}

// 0x3f3210
void GJAccountSettingsLayer::updateScoreValues()
{
	GJUserScore* score = GameLevelManager::sharedState()->userInfoForAccountID(m_accountID);
	if (!score)
		return;

	score->setMessageSetting(m_messageSetting);
	score->setFriendReqSetting(m_friendRequestSetting);
	score->setYtUsername(m_youtube);
}

// 0x3ed710
void GJAccountSettingsLayer::onClose(CCObject* sender)
{
	m_youtubeInput->onClickTrackNode(false);
	// the song filter lines below are in the 2.011 binary as they are in MoreSearchLayer::onClose
	int songID = atoi(m_youtubeInput->getString().c_str());
	bool custom = GameLevelManager::sharedState()->getBoolForKey("customsong_filter");
	if (GameLevelManager::sharedState()->getBoolForKey("enable_songFilter") && custom)
		GameLevelManager::sharedState()->setIntForKey(songID, "song_filter");

	setKeypadEnabled(false);
	CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(false);
	removeFromParentAndCleanup(true);
}

// 0x3ed880
void GJAccountSettingsLayer::keyBackClicked()
{
	onClose(nullptr);
}

// 0x3eb6f0
void GJAccountSettingsLayer::textInputReturn(CCTextInputNode* input)
{
	m_internalLayer->stopAllActions();
	m_internalLayer->runAction(CCMoveTo::create(0.2f, ccp(0.0f, 0.0f)));
}

// 0x3eb780
void GJAccountSettingsLayer::textInputShouldOffset(CCTextInputNode* input, float offset)
{
	m_internalLayer->stopAllActions();
	m_internalLayer->runAction(CCMoveTo::create(0.2f, ccp(0.0f, offset)));
}
