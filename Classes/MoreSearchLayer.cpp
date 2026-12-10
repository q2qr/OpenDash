#include "MoreSearchLayer.h"
#include "GameLevelManager.h"
#include "LevelTools.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "RT_COCOS/CCMenuItemToggler.h"
#include "ButtonSprite.h"
#include <cstdlib>
USING_NS_CC;
USING_NS_CC_EXT;

MoreSearchLayer* MoreSearchLayer::create()
{
	MoreSearchLayer* pRet = new MoreSearchLayer();
	if (pRet && pRet->init())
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

MoreSearchLayer::~MoreSearchLayer()
{
	CC_SAFE_RELEASE(m_normalSongNodes);
	CC_SAFE_RELEASE(m_customSongNodes);
	CC_SAFE_RELEASE(m_songNodes);
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
}

bool MoreSearchLayer::init()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);

	if (!initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	setTouchEnabled(true);
	setKeypadEnabled(true);
	setKeyboardEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	m_normalSongNodes = CCArray::create();
	m_normalSongNodes->retain();
	m_customSongNodes = CCArray::create();
	m_customSongNodes->retain();
	m_songNodes = CCArray::create();
	m_songNodes->retain();

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setOpacity(255);
	bg->setContentSize(CCSize(440, 290));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f));

	CCMenuItemSpriteExtra* closeBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png"), nullptr, this, menu_selector(MoreSearchLayer::onClose));
	closeBtn->setSizeMult(2.0f);
	m_buttonMenu = CCMenu::create(closeBtn, nullptr);
	m_buttonMenu->setPosition(CCPoint(winSize.width * 0.5f - 220.0f + 10.0f, winSize.height * 0.5f + 145.0f - 10.0f));
	m_internalLayer->addChild(m_buttonMenu, 10);
	m_controlTouchID = -1;

	CCLabelBMFont* title = CCLabelBMFont::create("Advanced Options", "bigFont.fnt");
	m_internalLayer->addChild(title, 20);
	title->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 145.0f - 20.0f));

	float leftX = winSize.width * 0.5f - 140.0f;
	float rightX = winSize.width * 0.5f + 60.0f;
	float topY = winSize.height * 0.5f + 75.0f;
	createToggleButton("Uncompleted", menu_selector(MoreSearchLayer::onUncompleted), !GameLevelManager::sharedState()->getBoolForKey("uncompleted_filter"), m_buttonMenu, CCPoint(leftX, topY));
	createToggleButton("Featured", menu_selector(MoreSearchLayer::onFeatured), !GameLevelManager::sharedState()->getBoolForKey("featured_filter"), m_buttonMenu, CCPoint(rightX, topY));
	createToggleButton("Original", menu_selector(MoreSearchLayer::onOriginal), !GameLevelManager::sharedState()->getBoolForKey("original_filter"), m_buttonMenu, CCPoint(leftX, topY - 45.0f));
	createToggleButton("2-Player", menu_selector(MoreSearchLayer::onTwoPlayer), !GameLevelManager::sharedState()->getBoolForKey("twoP_filter"), m_buttonMenu, CCPoint(rightX, topY - 45.0f));
	createToggleButton("Song", menu_selector(MoreSearchLayer::onSongFilter), !GameLevelManager::sharedState()->getBoolForKey("enable_songFilter"), m_buttonMenu, CCPoint(leftX, topY - 90.0f));
	createToggleButton("No Star", menu_selector(MoreSearchLayer::onNoStar), !GameLevelManager::sharedState()->getBoolForKey("nostar_filter"), m_buttonMenu, CCPoint(rightX, topY - 90.0f));
	createToggleButton("Coins", menu_selector(MoreSearchLayer::onCoins), !GameLevelManager::sharedState()->getBoolForKey("coin_filter"), m_buttonMenu, CCPoint(leftX, topY - 135.0f));

	CCLabelBMFont* selectLabel = CCLabelBMFont::create("Select Song:", "goldFont.fnt");
	m_internalLayer->addChild(selectLabel);
	selectLabel->setScale(0.5f);
	selectLabel->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f - 90.0f));
	m_songNodes->addObject(selectLabel);

	float modeY = selectLabel->getPosition().y + 25.0f;

	ButtonSprite* normalSpr = ButtonSprite::create("Normal", 40, 0, 0.4f, false, "bigFont.fnt", "GJ_button_01.png", 20.0f);
	m_normalBtn = CCMenuItemSpriteExtra::create(normalSpr, nullptr, this, menu_selector(MoreSearchLayer::onSongMode));
	m_normalBtn->setSizeMult(1.1f);
	m_buttonMenu->addChild(m_normalBtn);
	m_normalBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f - 34.0f, modeY)));
	m_normalBtn->setTag(1);
	m_songNodes->addObject(m_normalBtn);

	ButtonSprite* customSpr = ButtonSprite::create("Custom", 40, 0, 0.4f, false, "bigFont.fnt", "GJ_button_01.png", 20.0f);
	m_customBtn = CCMenuItemSpriteExtra::create(customSpr, nullptr, this, menu_selector(MoreSearchLayer::onSongMode));
	m_customBtn->setSizeMult(1.1f);
	m_buttonMenu->addChild(m_customBtn);
	m_customBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f + 34.0f, modeY)));
	m_customBtn->setTag(2);
	m_songNodes->addObject(m_customBtn);

	m_audioLabel = CCLabelBMFont::create(" ", "bigFont.fnt");
	m_internalLayer->addChild(m_audioLabel);
	m_audioLabel->setPosition(selectLabel->getPosition() + CCPoint(0.0f, -25.0f));
	m_audioLabel->setScale(0.6f);
	m_normalSongNodes->addObject(m_audioLabel);
	float labelY = m_audioLabel->getPosition().y;

	CCSprite* leftSpr = CCSprite::createWithSpriteFrameName("edit_leftBtn_001.png");
	leftSpr->setScale(1.2f);
	m_leftBtn = CCMenuItemSpriteExtra::create(leftSpr, nullptr, this, menu_selector(MoreSearchLayer::audioPrevious));
	m_buttonMenu->addChild(m_leftBtn);
	m_normalSongNodes->addObject(m_leftBtn);
	m_leftBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f - 120.0f, labelY)));
	m_leftBtn->setSizeMult(2.0f);

	CCSprite* rightSpr = CCSprite::createWithSpriteFrameName("edit_rightBtn_001.png");
	rightSpr->setScale(1.2f);
	m_rightBtn = CCMenuItemSpriteExtra::create(rightSpr, nullptr, this, menu_selector(MoreSearchLayer::audioNext));
	m_buttonMenu->addChild(m_rightBtn);
	m_rightBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f + 120.0f, labelY)));
	m_rightBtn->setSizeMult(2.0f);
	m_normalSongNodes->addObject(m_rightBtn);

	CCPoint inputPos = CCPoint(m_audioLabel->getPosition());
	CCScale9Sprite* inputBg = CCScale9Sprite::create("square02_small.png", CCRect(0, 0, 40, 40));
	inputBg->setOpacity(100);
	inputBg->setContentSize(CCSize(180, 30));
	m_internalLayer->addChild(inputBg, -1);
	inputBg->setPosition(inputPos);
	m_customSongNodes->addObject(inputBg);

	m_songIDInput = CCTextInputNode::create(100.0f, 50.0f, "Enter song ID", "Thonburi", 24, "bigFont.fnt");
	m_internalLayer->addChild(m_songIDInput, 20);
	m_songIDInput->setDelegate(this);
	m_songIDInput->setPosition(inputPos);
	m_songIDInput->setMaxLabelScale(0.7f);
	m_songIDInput->setMaxLabelWidth(160.0f);
	m_songIDInput->getTextField()->setVisible(false);
	m_songIDInput->setCharLimit(7);
	m_songIDInput->setAllowedChars("0123456789");
	m_songIDInput->setLabelPlaceholderColor(ccc3(120, 170, 240));
	m_songIDInput->setLabelPlaceholderScale(0.5f);
	m_songIDInput->forceOffset();
	m_customSongNodes->addObject(m_songIDInput);

	onSongFilter(nullptr);

	bool custom = GameLevelManager::sharedState()->getBoolForKey("customsong_filter");
	bool enabled = GameLevelManager::sharedState()->getBoolForKey("enable_songFilter");
	int song = GameLevelManager::sharedState()->getIntForKey("song_filter");
	onSongMode(custom ? m_customBtn : m_normalBtn);
	if (enabled && custom && song)
		m_songIDInput->setString(CCString::createWithFormat("%i", song)->getCString());

	CCMenuItemSpriteExtra* infoBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png"), nullptr, this, menu_selector(MoreSearchLayer::onInfo));
	infoBtn->setSizeMult(2.0f);
	m_buttonMenu->addChild(infoBtn);
	infoBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f + 220.0f - 17.0f, winSize.height * 0.5f + 145.0f - 17.0f)));

	return true;
}

void MoreSearchLayer::createToggleButton(std::string text, SEL_MenuHandler selector, bool toggled, CCMenu* menu, CCPoint position)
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
	label->setPosition(position + CCPoint(onSpr->getContentSize().width * 0.5f * 0.8f + 8.0f, 0.0f));

	if (label->getContentSize().width > 120.0f)
		label->setScale(120.0f / label->getContentSize().width);
	label->setScale(MIN(label->getScale(), 0.5f));
}

void MoreSearchLayer::onClose(CCObject* sender)
{
	m_songIDInput->onClickTrackNode(false);
	int songID = atoi(m_songIDInput->getString().c_str());
	bool custom = GameLevelManager::sharedState()->getBoolForKey("customsong_filter");
	if (GameLevelManager::sharedState()->getBoolForKey("enable_songFilter") && custom)
		GameLevelManager::sharedState()->setIntForKey(songID, "song_filter");

	setKeypadEnabled(false);
	CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(false);
	removeFromParentAndCleanup(true);
}

void MoreSearchLayer::onInfo(CCObject* sender)
{
	FLAlertLayer::create(nullptr, "Search Info", "<cl>Custom Songs:</c> To only show levels using custom songs. Select <cy>Song</c> and <cy>Custom</c> but leave the textfield blank.", "OK", nullptr, 300.0f)->show();
}

void MoreSearchLayer::textInputShouldOffset(CCTextInputNode* input, float offset)
{
	m_internalLayer->stopAllActions();
	m_internalLayer->runAction(CCMoveTo::create(0.2f, CCPoint(0.0f, offset)));
}

void MoreSearchLayer::textInputReturn(CCTextInputNode* input)
{
	m_internalLayer->stopAllActions();
	m_internalLayer->runAction(CCMoveTo::create(0.2f, CCPoint(0.0f, 0.0f)));
}

void MoreSearchLayer::keyBackClicked()
{
	onClose(nullptr);
}

void MoreSearchLayer::onFeatured(CCObject* sender)
{
	GameLevelManager::sharedState()->setBoolForKey(!GameLevelManager::sharedState()->getBoolForKey("featured_filter"), "featured_filter");
}

void MoreSearchLayer::onOriginal(CCObject* sender)
{
	GameLevelManager::sharedState()->setBoolForKey(!GameLevelManager::sharedState()->getBoolForKey("original_filter"), "original_filter");
}

void MoreSearchLayer::onTwoPlayer(CCObject* sender)
{
	GameLevelManager::sharedState()->setBoolForKey(!GameLevelManager::sharedState()->getBoolForKey("twoP_filter"), "twoP_filter");
}

void MoreSearchLayer::onUncompleted(CCObject* sender)
{
	GameLevelManager::sharedState()->setBoolForKey(!GameLevelManager::sharedState()->getBoolForKey("uncompleted_filter"), "uncompleted_filter");
}

void MoreSearchLayer::onNoStar(CCObject* sender)
{
	GameLevelManager::sharedState()->setBoolForKey(!GameLevelManager::sharedState()->getBoolForKey("nostar_filter"), "nostar_filter");
}

void MoreSearchLayer::onCoins(CCObject* sender)
{
	GameLevelManager::sharedState()->setBoolForKey(!GameLevelManager::sharedState()->getBoolForKey("coin_filter"), "coin_filter");
}

void MoreSearchLayer::onFollowed(CCObject* sender)
{
	GameLevelManager::sharedState()->setBoolForKey(!GameLevelManager::sharedState()->getBoolForKey("follow_filter"), "follow_filter");
}

void MoreSearchLayer::onFriends(CCObject* sender)
{
	GameLevelManager::sharedState()->setBoolForKey(!GameLevelManager::sharedState()->getBoolForKey("friend_filter"), "friend_filter");
}

void MoreSearchLayer::onSongFilter(CCObject* sender)
{
	// init calls this with nullptr to only refresh the nodes
	if (sender)
		GameLevelManager::sharedState()->setBoolForKey(!GameLevelManager::sharedState()->getBoolForKey("enable_songFilter"), "enable_songFilter");

	if (GameLevelManager::sharedState()->getBoolForKey("enable_songFilter")) {
		toggleSongNodes(GameLevelManager::sharedState()->getBoolForKey("customsong_filter"), false);
	} else {
		GameLevelManager::sharedState()->setIntForKey(0, "song_filter");
		toggleSongNodes(false, true);
		selectSong(0);
	}
}

void MoreSearchLayer::onSongMode(CCObject* sender)
{
	bool custom = static_cast<CCNode*>(sender)->getTag() == 2;
	bool wasCustom = GameLevelManager::sharedState()->getBoolForKey("customsong_filter");
	GameLevelManager::sharedState()->setBoolForKey(custom, "customsong_filter");
	if (custom != wasCustom) {
		GameLevelManager::sharedState()->setIntForKey(!custom, "song_filter");
		m_songIDInput->setString("");
	}

	const char* customTexture;
	if (custom) {
		static_cast<ButtonSprite*>(m_normalBtn->getNormalImage())->updateBGImage("GJ_button_04.png");
		customTexture = "GJ_button_01.png";
	} else {
		static_cast<ButtonSprite*>(m_normalBtn->getNormalImage())->updateBGImage("GJ_button_01.png");
		customTexture = "GJ_button_04.png";
	}
	static_cast<ButtonSprite*>(m_customBtn->getNormalImage())->updateBGImage(customTexture);

	toggleSongNodes(custom, !GameLevelManager::sharedState()->getBoolForKey("enable_songFilter"));
	updateAudioLabel();
}

void MoreSearchLayer::toggleSongNodes(bool custom, bool hideAll)
{
	for (unsigned int i = 0; i < m_normalSongNodes->count(); i++)
		static_cast<CCNode*>(m_normalSongNodes->objectAtIndex(i))->setVisible(!hideAll && !custom);
	for (unsigned int i = 0; i < m_customSongNodes->count(); i++)
		static_cast<CCNode*>(m_customSongNodes->objectAtIndex(i))->setVisible(!hideAll && custom);
	for (unsigned int i = 0; i < m_songNodes->count(); i++)
		static_cast<CCNode*>(m_songNodes->objectAtIndex(i))->setVisible(!hideAll);
}

void MoreSearchLayer::selectSong(int song)
{
	song = MIN(song, 20);
	GameLevelManager::sharedState()->setIntForKey(song > 0 ? song : 1, "song_filter");
	updateAudioLabel();
}

void MoreSearchLayer::audioPrevious(CCObject* sender)
{
	int song = GameLevelManager::sharedState()->getIntForKey("song_filter");
	if (song != 1)
		selectSong(song - 1);
}

void MoreSearchLayer::audioNext(CCObject* sender)
{
	int song = GameLevelManager::sharedState()->getIntForKey("song_filter");
	if (song != 20)
		selectSong(song + 1);
}

void MoreSearchLayer::updateAudioLabel()
{
	int song = GameLevelManager::sharedState()->getIntForKey("song_filter");
	int id = 1;
	int index = 0;
	if (song > 1) {
		id = GameLevelManager::sharedState()->getIntForKey("song_filter");
		index = id - 1;
	}
	m_audioLabel->setString(CCString::createWithFormat("%02d: %s", id, LevelTools::getAudioTitle(index).c_str())->getCString());
	if (200.0f / m_audioLabel->getContentSize().width < 0.8f)
		m_audioLabel->setScale(200.0f / m_audioLabel->getContentSize().width);
}
