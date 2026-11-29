// Decompiled by ItzZyann and aloaf

#include "PauseLayer.h"
#include "GameManager.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "RT_COCOS/CCMenuItemToggler.h"
#include "GameSoundManager.h"
#include "LevelEditorLayer.h"
#include "TutorialLayer.h"
#include "AdToolbox.h"

#include "cocos-ext.h"
#include "SimpleAudioEngine.h"
USING_NS_CC;
USING_NS_CC_EXT;
using namespace CocosDenshion;

void PauseLayer::customSetup()
{
	this->setColor(ccBLACK);
	this->setOpacity(75);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCRect bgRect = CCRect(0, 0, 80, 80);
	float bgWidth = (CCDirector::sharedDirector()->getScreenRight() - 20.0f) - CCDirector::sharedDirector()->getScreenLeft();
	float bgHeight = (CCDirector::sharedDirector()->getScreenTop() - 20.0f) - CCDirector::sharedDirector()->getScreenBottom();
	
	CCScale9Sprite* background = CCScale9Sprite::create("square04_001.png", bgRect);
	background->setOpacity(175);
	CCSize bgSize = CCSize(bgWidth, bgHeight);
	background->setContentSize(bgSize);
	this->addChild(background, -1);
	
	background->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));
	background->setColor(ccBLACK);

	CCLabelBMFont* levelLabel = CCLabelBMFont::create(PLAY_LAYER->getLevel()->getLevelName().c_str(), "bigFont.fnt");
	levelLabel->setPosition(ccp(winSize.width * 0.5f, (bgHeight * 0.5f + winSize.height * 0.5f) - 20.0f));
	this->addChild(levelLabel);

	setupProgressBars();

	CCMenu* mainButtonMenu = CCMenu::create();
	this->addChild(mainButtonMenu);

	CCSprite* menuBtn = CCSprite::createWithSpriteFrameName("GJ_menuBtn_001.png");

	if (PLAY_LAYER->getLevel()->getLevelType() == GJLevelType::LocalLevel) {
		CCSprite* editBtn = CCSprite::createWithSpriteFrameName("GJ_editBtn_001.png");
		editBtn->setScale(menuBtn->getContentSize().width / editBtn->getContentSize().width);
		CCMenuItemSpriteExtra* editExtra = CCMenuItemSpriteExtra::create(editBtn, NULL, this, menu_selector(PauseLayer::onEdit));
		mainButtonMenu->addChild(editExtra);
	}

	CCSprite* practiceBtn;
	SEL_MenuHandler practiceCallback;
	if (!PLAY_LAYER->getPracticeMode()) {
		practiceBtn = CCSprite::createWithSpriteFrameName("GJ_practiceBtn_001.png");
		practiceCallback = menu_selector(PauseLayer::onPracticeMode);
	}
	else {
		practiceBtn = CCSprite::createWithSpriteFrameName("GJ_normalBtn_001.png");
		practiceCallback = menu_selector(PauseLayer::onNormalMode);
	}
	CCMenuItemSpriteExtra* practiceExtra = CCMenuItemSpriteExtra::create(practiceBtn, NULL, this, practiceCallback);
	mainButtonMenu->addChild(practiceExtra);

	CCSprite* resumeBtn = CCSprite::createWithSpriteFrameName("GJ_playBtn2_001.png");
	CCMenuItemSpriteExtra* resumeExtra = CCMenuItemSpriteExtra::create(resumeBtn, NULL, this, menu_selector(PauseLayer::onResume));
	mainButtonMenu->addChild(resumeExtra);

	CCMenuItemSpriteExtra* menuExtra = CCMenuItemSpriteExtra::create(menuBtn, NULL, this, menu_selector(PauseLayer::onQuit));
	mainButtonMenu->addChild(menuExtra);

	if (PLAY_LAYER->getLevel()->getLevelType() == GJLevelType::LocalLevel) {
		CCSprite* restartBtn = CCSprite::createWithSpriteFrameName("GJ_replayBtn_001.png");
		CCMenuItemSpriteExtra* restartExtra = CCMenuItemSpriteExtra::create(restartBtn, NULL, this, menu_selector(PauseLayer::onRestart));
		mainButtonMenu->addChild(restartExtra);
	}

	float spacing;
	if (PLAY_LAYER->getLevel()->getLevelType() == GJLevelType::LocalLevel)
		spacing = 15.0f;
	else
		spacing = 20.0f;

	mainButtonMenu->alignItemsHorizontallyWithPadding(spacing);
	mainButtonMenu->setPosition(ccp(mainButtonMenu->getPosition().x, (winSize.height * 0.5f) - 30.0f));

	
	if (!GM->getClickedPractice() && PLAY_LAYER->getLevel()->getLevelType() != GJLevelType::LocalLevel) {
		CCSprite* practiceTxt = CCSprite::createWithSpriteFrameName("GJ_practiceTxt_001.png");
		this->addChild(practiceTxt);
		practiceTxt->setPosition(ccp((winSize.width * 0.5f) - 165.0f, (winSize.height * 0.5f) - 12.0f));
	}

	CCMenu* toggleMenu = CCMenu::create();

	float screenBottom = CCDirector::sharedDirector()->getScreenBottom();
	float centerX = winSize.width * 0.5f;

	createToggleButton("Music", menu_selector(PauseLayer::onMusic), !GM->getMusicEnabled(), toggleMenu, ccp(centerX - 185.0f, screenBottom + 65.0f));
	createToggleButton("SFX", menu_selector(PauseLayer::onFX), !GM->getFxEnabled(), toggleMenu, ccp(centerX - 22.0f, screenBottom + 65.0f));
	createToggleButton("Auto-Retry", menu_selector(PauseLayer::onAutoRetry), !GM->getAutoRetryLevel(), toggleMenu, ccp(centerX + 84.0f, screenBottom + 65.0f));
	createToggleButton("Auto-Checkpoints", menu_selector(PauseLayer::onAutoCheckpoints), !GM->getAutoCheckpoints(), toggleMenu, ccp(centerX - 185.0f, screenBottom + 30.0f));
	createToggleButton("Progress Bar", menu_selector(PauseLayer::onProgressBar), !GM->getShowProgressBar(), toggleMenu, ccp(centerX - 22.0f, screenBottom + 30.0f));
	
	this->addChild(toggleMenu);
}

void PauseLayer::createToggleButton(std::string text, SEL_MenuHandler callback, bool toggled, CCMenu* menu, CCPoint position)
{
	CCSprite* onSprite = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
	CCSprite* offSprite = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");

	onSprite->setScale(0.8f);
	offSprite->setScale(0.8f);

	CCMenuItemToggler* toggler = CCMenuItemToggler::create(onSprite, offSprite, this, callback);
	toggler->toggle(toggled);

	menu->addChild(toggler);
	toggler->setPosition(menu->convertToNodeSpace(position));
	toggler->setSizeMult(1.5f);

	CCLabelBMFont* label = CCLabelBMFont::create(text.c_str(), "bigFont.fnt");
	this->addChild(label);

	label->setAnchorPoint(ccp(0.0f, 0.5f));

	float checkHalfW = onSprite->getContentSize().width * 0.5f;
	label->setPosition(ccpAdd(position, ccp(checkHalfW * 0.8f + 6.0f, 0.0f)));

	if (label->getContentSize().width > 110.0f)
		label->setScale(110.0f / label->getContentSize().width);

	label->setScale(MIN(label->getScale(), 0.5f));
}

void PauseLayer::setupProgressBars()
{
	GJGameLevel* level = PLAY_LAYER->getLevel();
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCSprite* normalBarBG = CCSprite::create("GJ_progressBar_001.png");
	normalBarBG->setColor(ccc3(0, 0, 0));
	normalBarBG->setOpacity(125);
	normalBarBG->setScale(1.0f);
	this->addChild(normalBarBG, 3);
	normalBarBG->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 80.0f));

	CCSprite* normalBarFill = CCSprite::create("GJ_progressBar_001.png");
	normalBarFill->setScaleX(0.992f);
	normalBarFill->setScaleY(0.86f);
	normalBarFill->setColor(ccGREEN);
	float fillInset = normalBarFill->getTextureRect().size.width - normalBarFill->getTextureRect().size.width * 0.992f;
	normalBarBG->addChild(normalBarFill, 1);
	normalBarFill->setAnchorPoint(ccp(0.0f, 0.5f));
	normalBarFill->setPosition(ccp(fillInset * 0.5f, normalBarBG->getContentSize().height * 0.5f));

	float normalBarW = normalBarFill->getTextureRect().size.width;
	normalBarFill->setTextureRect(CCRect(0, 0,
		MIN(normalBarW, level->getNormalPercent() / 100.0f * normalBarW),
		normalBarFill->getTextureRect().size.height));

	CCSprite* practiceBarBG = CCSprite::create("GJ_progressBar_001.png");
	practiceBarBG->setColor(ccc3(0, 0, 0));
	practiceBarBG->setOpacity(125);
	practiceBarBG->setScale(1.0f);
	this->addChild(practiceBarBG, 3);
	practiceBarBG->setPosition(ccpAdd(normalBarBG->getPosition(), ccp(0.0f, -50.0f)));

	CCSprite* practiceBarFill = CCSprite::create("GJ_progressBar_001.png");
	practiceBarFill->setScaleX(0.992f);
	practiceBarFill->setScaleY(0.86f);
	practiceBarFill->setColor(ccc3(0, 255, 255));
	practiceBarBG->addChild(practiceBarFill, 1);
	practiceBarFill->setAnchorPoint(ccp(0.0f, 0.5f));
	practiceBarFill->setPosition(normalBarFill->getPosition());

	float practiceBarW = practiceBarFill->getTextureRect().size.width;
	practiceBarFill->setTextureRect(CCRect(0, 0,
		MIN(practiceBarW, level->getPracticePercent() / 100.0f * practiceBarW),
		practiceBarFill->getTextureRect().size.height));

	CCLabelBMFont* normalPctLabel = CCLabelBMFont::create(
		CCString::createWithFormat("%i%%", level->getNormalPercent())->getCString(), "bigFont.fnt");
	this->addChild(normalPctLabel, 4);
	normalPctLabel->setPosition(normalBarBG->getPosition());
	normalPctLabel->setScale(0.5f);

	CCLabelBMFont* practicePctLabel = CCLabelBMFont::create(
		CCString::createWithFormat("%i%%", level->getPracticePercent())->getCString(), "bigFont.fnt");
	this->addChild(practicePctLabel, 4);
	practicePctLabel->setPosition(practiceBarBG->getPosition());
	practicePctLabel->setScale(0.5f);

	CCLabelBMFont* normalModeLabel = CCLabelBMFont::create("Normal Mode", "bigFont.fnt");
	this->addChild(normalModeLabel, 4);
	normalModeLabel->setPosition(ccpAdd(normalBarBG->getPosition(), ccp(0.0f, 20.0f)));
	normalModeLabel->setScale(0.5f);

	CCLabelBMFont* practiceModeLabel = CCLabelBMFont::create("Practice Mode", "bigFont.fnt");
	this->addChild(practiceModeLabel, 4);
	practiceModeLabel->setPosition(ccpAdd(practiceBarBG->getPosition(), ccp(0.0f, 20.0f)));
	practiceModeLabel->setScale(0.5f);
}

// 0x22ee80
PauseLayer* PauseLayer::create(bool unknown)
{
	PauseLayer* ret = new PauseLayer();
	if (ret->init(unknown)) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return nullptr;
}

// 0x22ee50
bool PauseLayer::init(bool unknown)
{
	m_unknown = unknown;
	return CCBlockLayer::init();
}

// 0x22e950
void PauseLayer::keyDown(int key)
{
	if (key == 0x35) // the 1.8 key code for Escape
		onResume(nullptr);
}

void PauseLayer::onResume(CCObject* sender)
{
	PLAY_LAYER->resume();
	removeMeAndCleanup();	
}

void PauseLayer::onQuit(CCObject* sender)
{
	this->unscheduleAllSelectors();
	PLAY_LAYER->resume();
	PLAY_LAYER->onQuit();
	GameSoundManager::sharedManager()->playEffect("quitSound_01.ogg", 1.0f, 0.0f, 0.7f);
}

void PauseLayer::onEdit(CCObject* sender)
{
	PLAY_LAYER->resume();
	PLAY_LAYER->stopAllActions();
	PLAY_LAYER->unscheduleAllSelectors();

	SimpleAudioEngine::sharedEngine()->stopBackgroundMusic(false);
	PLAY_LAYER->removeAllObjects();

	// 1.8: the scene change waits a frame, in goEdit
	CCCallFunc* edit = CCCallFunc::create(this, callfunc_selector(PauseLayer::goEdit));
	runAction(CCSequence::create(CCDelayTime::create(0.0f), edit, nullptr));
}

// 0x22ea20
void PauseLayer::goEdit()
{
	CCScene* scene = LevelEditorLayer::scene(PLAY_LAYER->getLevel());
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, scene));
}

void PauseLayer::onFX(CCObject* sender)
{
	GameManager::sharedState()->toggleFX();
}

void PauseLayer::onMusic(CCObject* sender)
{
	GameManager::sharedState()->toggleMusic();
}

void PauseLayer::onNormalMode(CCObject* sender)
{
	PLAY_LAYER->togglePracticeMode(false);
	this->onResume(nullptr);
}

void PauseLayer::onPracticeMode(CCObject* sender)
{
	GameManager::sharedState()->setClickedPractice(true);
	PLAY_LAYER->togglePracticeMode(true);
	this->onResume(nullptr);
}

void PauseLayer::onRestart(CCObject* sender)
{
	PLAY_LAYER->resumeAndRestart();
	removeMeAndCleanup();
}

void PauseLayer::onHelp(CCObject* sender)
{
	TutorialLayer::create()->show();
}

void PauseLayer::onProgressBar(CCObject* sender)
{
	GM->setShowProgressBar(!GM->getShowProgressBar());
	PLAY_LAYER->toggleProgressbar();
}

void PauseLayer::onAutoCheckpoints(CCObject* sender)
{
	GM->setAutoCheckpoints(!GM->getAutoCheckpoints());
}

void PauseLayer::onAutoRetry(CCObject* sender)
{
	GM->setAutoRetryLevel(!GM->getAutoRetryLevel());
}

void PauseLayer::onRecordReplays(CCObject* sender)
{
	GM->setRecordGameplay(!GM->getRecordGameplay());
	GM->getRecordGameplay();
}

// @0x1e4590
void PauseLayer::tryShowBanner(float dt)
{
	AdToolbox::enableBanner();
	this->unschedule(schedule_selector(PauseLayer::tryShowBanner));
}

// 0x22ee10
void PauseLayer::keyBackClicked()
{
	if (!m_quitting) {
		m_quitting = true;
		onQuit(nullptr);
	}
}