#include "CustomSongLayer.h"
#include "CustomSongWidget.h"
#include "SongInfoObject.h"
#include "SongOptionsLayer.h"
#include "GJSongBrowser.h"
#include "LevelSettingsObject.h"
#include "GJGameLevel.h"
#include "GameSoundManager.h"
#include "GameManager.h"
#include "ButtonSprite.h"
#include "CreateGuidelinesLayer.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined in create (0x2f05a0)
CustomSongLayer::CustomSongLayer()
{
	m_levelSettings = nullptr;
	m_songIDInput = nullptr;
	m_delegate = nullptr;
}

// 0x2eead0
CustomSongLayer::~CustomSongLayer()
{
	CC_SAFE_RELEASE(m_levelSettings);
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
	CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(false);
}

// 0x2f05a0
CustomSongLayer* CustomSongLayer::create(LevelSettingsObject* levelSettings)
{
	CustomSongLayer* ret = new CustomSongLayer();
	if (ret->init(levelSettings)) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return nullptr;
}

// 0x2ef3b0
bool CustomSongLayer::init(LevelSettingsObject* levelSettings)
{
	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);
	if (!initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	m_levelSettings = levelSettings;
	m_levelSettings->retain();
	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_button_05.png", CCRect(0, 0, 40, 40));
	bg->setOpacity(255);
	bg->setContentSize(CCSize(440, 290));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f));

	m_controlTouchID = -1;

	CCLabelBMFont* title = CCLabelBMFont::create("Custom Song Selection", "bigFont.fnt");
	title->setScale(0.8f);
	m_internalLayer->addChild(title);
	title->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 145 - 17));

	CCLabelBMFont* step1 = CCLabelBMFont::create("1. Find a song on Newgrounds.com", "goldFont.fnt");
	step1->setScale(0.55f);
	step1->setAnchorPoint(CCPoint(0, 0.5f));
	m_internalLayer->addChild(step1);
	step1->setPosition(CCPoint(winSize.width * 0.5f - step1->getContentSize().width * 0.5f * step1->getScale() - 2, winSize.height * 0.5f + 102));

	CCLabelBMFont* step2 = CCLabelBMFont::create("2. Save the song ID", "goldFont.fnt");
	step2->setScale(0.55f);
	step2->setAnchorPoint(CCPoint(0, 0.5f));
	m_internalLayer->addChild(step2);
	step2->setPosition(step1->getPosition() + CCPoint(0, -22));

	CCLabelBMFont* step3 = CCLabelBMFont::create("3. Enter the ID in the search box", "goldFont.fnt");
	step3->setScale(0.55f);
	step3->setAnchorPoint(CCPoint(0, 0.5f));
	m_internalLayer->addChild(step3);
	step3->setPosition(step2->getPosition() + CCPoint(0, -22));

	CCMenuItemSpriteExtra* closeBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png"), nullptr, this, menu_selector(CustomSongLayer::onClose));
	closeBtn->setSizeMult(2.0f);
	m_buttonMenu = CCMenu::create(closeBtn, nullptr);
	m_buttonMenu->setPosition(CCPoint(winSize.width * 0.5f - 220 + 10, winSize.height * 0.5f + 145 - 10));
	m_internalLayer->addChild(m_buttonMenu, 10);

	CCMenuItemSpriteExtra* infoBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_helpBtn2_001.png"), nullptr, this, menu_selector(CustomSongLayer::onInfo));
	infoBtn->setSizeMult(1.2f);
	m_buttonMenu->addChild(infoBtn);
	infoBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f + 220 - 27, winSize.height * 0.5f + 145 - 27)));

	CCMenuItemSpriteExtra* browserBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_savedSongsBtn_001.png"), nullptr, this, menu_selector(CustomSongLayer::onSongBrowser));
	browserBtn->setSizeMult(1.2f);
	m_buttonMenu->addChild(browserBtn);
	browserBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f + 220 - 24, winSize.height * 0.5f - 145 + 24 + 2)));

	CCMenuItemSpriteExtra* linesBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_createLinesBtn_001.png"), nullptr, this, menu_selector(CustomSongLayer::onCreateLines));
	linesBtn->setSizeMult(1.2f);
	m_buttonMenu->addChild(linesBtn);
	linesBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f - 220 + 24, winSize.height * 0.5f - 145 + 24 + 2)));

	CCMenuItemSpriteExtra* ngBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Newgrounds.com", 220, 0, 0.6f, false, "bigFont.fnt", "GJ_button_01.png", 25.0f), nullptr, this, menu_selector(CustomSongLayer::onNewgrounds));
	m_buttonMenu->addChild(ngBtn);
	ngBtn->setSizeMult(1.1f);
	ngBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f - 75, winSize.height * 0.5f + 24)));

	CCMenuItemSpriteExtra* guidelinesBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Guidelines", 220, 0, 0.6f, false, "bigFont.fnt", "GJ_button_05.png", 25.0f), nullptr, this, menu_selector(CustomSongLayer::onGuidelines));
	m_buttonMenu->addChild(guidelinesBtn);
	guidelinesBtn->setSizeMult(1.1f);
	guidelinesBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f + 100, winSize.height * 0.5f + 24)));

	CCSprite* optionsSprite = CCSprite::createWithSpriteFrameName("GJ_optionsBtn02_001.png");
	optionsSprite->setScale(0.8f);
	CCMenuItemSpriteExtra* optionsBtn = CCMenuItemSpriteExtra::create(optionsSprite, nullptr, this, menu_selector(CustomSongLayer::onOptions));
	optionsBtn->setSizeMult(2.0f);
	m_buttonMenu->addChild(optionsBtn);
	optionsBtn->setPosition(infoBtn->getPosition() + CCPoint(0, -50));

	// search box
	CCPoint inputPos = CCPoint(winSize.width * 0.5f - 42, winSize.height * 0.5f - 20);
	CCSize inputSize = CCSize(210, 35);
	CCScale9Sprite* inputBg = CCScale9Sprite::create("square02_small.png", CCRect(0, 0, 40, 40));
	inputBg->setOpacity(100);
	inputBg->setContentSize(inputSize);
	m_internalLayer->addChild(inputBg, -1);
	inputBg->setPosition(inputPos);

	CCScale9Sprite* inputBg2 = CCScale9Sprite::create("square02_small.png", CCRect(0, 0, 40, 40));
	inputBg2->setOpacity(40);
	inputBg2->setContentSize(CCSize(inputSize.width - 7, inputSize.height - 6));
	m_internalLayer->addChild(inputBg2, 0);
	inputBg2->setPosition(inputPos);

	m_songIDInput = CCTextInputNode::create(210, 50, "Enter song ID", "Thonburi", 24, "bigFont.fnt");
	m_internalLayer->addChild(m_songIDInput, 20);
	m_songIDInput->setDelegate(this);
	m_songIDInput->setPosition(inputPos + CCPoint(-95, 0));
	m_songIDInput->getTextField()->setAnchorPoint(CCPoint(0, 0.5f));
	m_songIDInput->getLabel()->setAnchorPoint(CCPoint(0, 0.5f));
	m_songIDInput->setMaxLabelScale(0.7f);
	m_songIDInput->setMaxLabelWidth(210);
	m_songIDInput->getTextField()->setVisible(false);
	m_songIDInput->setCharLimit(7);
	m_songIDInput->setAllowedChars("0123456789");
	m_songIDInput->setLabelPlaceholderColor(ccc3(120, 170, 240));
	m_songIDInput->setLabelPlaceholderScale(0.5f);
	m_songIDInput->forceOffset();

	CCMenuItemSpriteExtra* searchBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Search", 50, 0, 0.8f, true, "goldFont.fnt", "GJ_button_04.png", 35.0f), nullptr, this, menu_selector(CustomSongLayer::onSearch));
	m_buttonMenu->addChild(searchBtn);
	searchBtn->setPosition(m_buttonMenu->convertToNodeSpace(inputPos + CCPoint(155, 0)));

	int songID = m_levelSettings->getLevel()->getSongID();
	m_songWidget = CustomSongWidget::create(songID ? SongInfoObject::create(songID) : nullptr, m_levelSettings, true, true, true, false, false);
	m_internalLayer->addChild(m_songWidget, 2);
	m_songWidget->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f - 145 + 50));
	m_songWidget->getSongInfoIfUnloaded();
	return true;
}

// 0x2ee750; result unused in the binary
void CustomSongLayer::textChanged(CCTextInputNode* input)
{
	input->getTag();
}

// 0x2ef010; result unused in the binary
void CustomSongLayer::textInputOpened(CCTextInputNode* input)
{
	input->getString();
}

// 0x2ef080; results unused in the binary
void CustomSongLayer::textInputClosed(CCTextInputNode* input)
{
	input->getTag();
	input->getString();
}

// 0x2eef80
void CustomSongLayer::textInputShouldOffset(CCTextInputNode* input, float offset)
{
	m_internalLayer->stopAllActions();
	m_internalLayer->runAction(CCMoveTo::create(0.2f, CCPoint(0, offset)));
}

// 0x2eeef0
void CustomSongLayer::textInputReturn(CCTextInputNode* input)
{
	m_internalLayer->stopAllActions();
	m_internalLayer->runAction(CCMoveTo::create(0.2f, CCPoint(0, 0)));
}

// 0x3c1eb0
void CustomSongLayer::showNewgroundsMessage()
{
	FLAlertLayer::create(nullptr, "Newgrounds Info",
		"There are thousands of great custom songs for you to choose from Newgrounds. Please do not upload music you did not create. You are only allowed to use songs from artists that have been scouted on Newgrounds. For more information, please check the <cy>Audio Guidelines</c>.",
		"OK", nullptr, 380.0f)->show();
}

// 0x3c1f80; the first search shows the Newgrounds message instead
void CustomSongLayer::onSearch(CCObject* sender)
{
	if (!GameManager::sharedState()->getGameVariable("0051"))
	{
		GameManager::sharedState()->setGameVariable("0051", true);
		showNewgroundsMessage();
		return;
	}

	GameSoundManager::sharedManager()->stopBackgroundMusic();
	m_songIDInput->onClickTrackNode(false);
	m_songWidget->updateSongObject(SongInfoObject::create(atoi(m_songIDInput->getString().c_str())));
	m_songWidget->getSongInfoIfUnloaded();
}

// 0x2ee870
void CustomSongLayer::onInfo(CCObject* sender)
{
	FLAlertLayer::create(nullptr, "Custom Songs",
		"Each <cg>song</c> has a <cl>unique ID</c> that can be found on <cy>Newgrounds.com</c>. If a song has the address <cl>www.newgrounds.com/audio/listen/</c><cy>568699</c>,\nthen the song ID is <cy>568699</c>.",
		"OK", nullptr, 380.0f)->show();
}

// 0x2eed60
void CustomSongLayer::onNewgrounds(CCObject* sender)
{
	CCApplication::sharedApplication()->openURL("http://www.newgrounds.com/audio/");
}

// 0x2f1590
void CustomSongLayer::onOptions(CCObject* sender)
{
	SongOptionsLayer::create(m_levelSettings)->show();
}

// 0x2eee40
void CustomSongLayer::onSongBrowser(CCObject* sender)
{
	GJSongBrowser* browser = GJSongBrowser::create(m_levelSettings);
	browser->setDelegate(this);
	CCScene* scene = CCDirector::sharedDirector()->getRunningScene();
	scene->addChild(browser, scene->getHighestChildZ() + 1);
	browser->showLayer(false);
}

// 0x3c0280
void CustomSongLayer::onGuidelines(CCObject* sender)
{
	CCApplication::sharedApplication()->openURL("http://www.newgrounds.com/wiki/help-information/terms-of-use/audio-guidelines");
}

// 0x2eee00
void CustomSongLayer::onCreateLines(CCObject* sender)
{
	GameSoundManager::sharedManager()->stopBackgroundMusic();
	CreateGuidelinesLayer::create(m_levelSettings)->show();
}

// 0x2eeda0; the browser may have deleted the selected song
void CustomSongLayer::dropDownLayerWillClose(GJDropDownLayer* layer)
{
	m_songWidget->updateSongObject(SongInfoObject::create(m_levelSettings->getLevel()->getSongID()));
}

// 0x2ee8d0
void CustomSongLayer::onClose(CCObject* sender)
{
	if (m_delegate)
		m_delegate->customSongLayerClosed();
	m_songIDInput->onClickTrackNode(false);
	GameSoundManager::sharedManager()->stopBackgroundMusic();
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

// 0x2ee960
void CustomSongLayer::keyBackClicked()
{
	onClose(nullptr);
}

// 0x2eec30
void CustomSongLayer::show()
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
