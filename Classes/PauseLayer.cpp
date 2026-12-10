// Decompiled by ItzZyann and aloaf

#include "PauseLayer.h"
#include "GameManager.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "RT_COCOS/CCMenuItemToggler.h"
#include "GameSoundManager.h"
#include "LevelEditorLayer.h"
#include "TutorialLayer.h"
#include "AdToolbox.h"
#include "EveryplayToolbox.h"
#include "PlatformToolbox.h"
#include "FMODAudioEngine.h"
#include "Slider.h"

#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;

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

	float centerX = winSize.width * 0.5f;
	float toggleX = centerX - 210.0f;
	float toggleY = CCDirector::sharedDirector()->getScreenBottom() + 25.0f;
	bool recordSupported = EveryplayToolbox::isRecordingSupported();
	// without the Record toggle the row shifts right by 50
	float rowOffset = recordSupported ? 0.0f : 50.0f;

	createToggleButton("Auto-Retry", menu_selector(PauseLayer::onAutoRetry), !GM->getGameVariable("0026"), toggleMenu, ccp(toggleX + rowOffset, toggleY));
	createToggleButton("Auto-Checkpoints", menu_selector(PauseLayer::onAutoCheckpoints), !GM->getGameVariable("0027"), toggleMenu, ccp(centerX - 80.0f + rowOffset, toggleY));
	createToggleButton("Progress Bar", menu_selector(PauseLayer::onProgressBar), !GM->getShowProgressBar(), toggleMenu, ccp(centerX + 40.0f + rowOffset, toggleY));
	if (recordSupported)
		createToggleButton("Record", menu_selector(PauseLayer::onRecordReplays), !GM->getRecordGameplay(), toggleMenu, ccp(centerX + 156.0f, toggleY));

	this->addChild(toggleMenu);

	// 1.93: music / sfx volume sliders replace the Music and SFX toggles
	CCPoint sliderPos = ccp(winSize.width * 0.5f, winSize.height * 0.5f - 105.0f);

	Slider* musicSlider = Slider::create(this, menu_selector(PauseLayer::musicSliderChanged), 0.8f);
	musicSlider->setBarVisibility(true);
	this->addChild(musicSlider);
	musicSlider->setPosition(sliderPos + ccp(-100.0f, 0.0f));
	musicSlider->setValue(FMODAudioEngine::sharedEngine()->getBackgroundMusicVolume());

	Slider* sfxSlider = Slider::create(this, menu_selector(PauseLayer::sfxSliderChanged), 0.8f);
	sfxSlider->setBarVisibility(true);
	this->addChild(sfxSlider);
	sfxSlider->setPosition(sliderPos + ccp(100.0f, 0.0f));
	sfxSlider->setValue(FMODAudioEngine::sharedEngine()->getEffectsVolume());

	CCLabelBMFont* musicLabel = CCLabelBMFont::create("Music", "bigFont.fnt");
	this->addChild(musicLabel, 1);
	musicLabel->setPosition(musicSlider->getPosition() + ccp(0.0f, 20.0f));
	musicLabel->setScale(0.5f);

	CCLabelBMFont* sfxLabel = CCLabelBMFont::create("SFX", "bigFont.fnt");
	this->addChild(sfxLabel, 1);
	sfxLabel->setPosition(sfxSlider->getPosition() + ccp(0.0f, 20.0f));
	sfxLabel->setScale(0.5f);

	if (PlatformToolbox::isControllerConnected()) {
		CCSprite* startIcon = CCSprite::createWithSpriteFrameName("controllerBtn_Start_001.png");
		this->addChild(startIcon);
		CCPoint pos = this->convertToNodeSpace(resumeExtra->getParent()->convertToWorldSpace(resumeExtra->getPosition()));
		startIcon->setPosition(pos + ccp(0.0f, -40.0f));

		CCSprite* bIcon = CCSprite::createWithSpriteFrameName("controllerBtn_B_001.png");
		this->addChild(bIcon);
		pos = this->convertToNodeSpace(menuExtra->getParent()->convertToWorldSpace(menuExtra->getPosition()));
		bIcon->setPosition(pos + ccp(0.0f, -30.0f));
		bIcon->setScale(0.8f);

		CCSprite* xIcon = CCSprite::createWithSpriteFrameName("controllerBtn_X_001.png");
		this->addChild(xIcon);
		pos = this->convertToNodeSpace(practiceExtra->getParent()->convertToWorldSpace(practiceExtra->getPosition()));
		xIcon->setPosition(pos + ccp(0.0f, -30.0f));
		xIcon->setScale(0.8f);
	}
}

void PauseLayer::createToggleButton(std::string text, SEL_MenuHandler callback, bool toggled, CCMenu* menu, CCPoint position)
{
	CCSprite* onSprite = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
	CCSprite* offSprite = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");

	onSprite->setScale(0.6f);
	offSprite->setScale(0.6f);

	CCMenuItemToggler* toggler = CCMenuItemToggler::create(onSprite, offSprite, this, callback);
	toggler->toggle(toggled);

	menu->addChild(toggler);
	toggler->setPosition(menu->convertToNodeSpace(position));
	toggler->setSizeMult(1.5f);

	CCLabelBMFont* label = CCLabelBMFont::create(text.c_str(), "bigFont.fnt");
	this->addChild(label);

	label->setAnchorPoint(ccp(0.0f, 0.5f));

	float checkHalfW = onSprite->getContentSize().width * 0.5f;
	label->setPosition(position + ccp(checkHalfW * 0.6f + 6.0f, 0.0f));

	label->limitLabelWidth(80.0f, 0.4f, 0.0f);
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

// 0x24fe80
void PauseLayer::keyDown(enumKeyCodes key)
{
	switch (key) {
	case 0x20: // space
	case 0x3e9: // controller button (unnamed in the engine enum)
	case 0x3ed: // controller button (unnamed in the engine enum)
		onResume(nullptr);
		break;
	case KEY_Escape:
	case KEY_Controller_B:
		onQuit(nullptr);
		break;
	case 0x3ec: // controller button (unnamed in the engine enum): toggles practice mode
		if (PLAY_LAYER->getPracticeMode())
			onNormalMode(nullptr);
		else
			onPracticeMode(nullptr);
		break;
	default:
		break;
	}
}

// 0x24f740: empty
void PauseLayer::keyUp(enumKeyCodes key)
{
}

void PauseLayer::onResume(CCObject* sender)
{
	PLAY_LAYER->resume();
	removeMeAndCleanup();	
}

void PauseLayer::onQuit(CCObject* sender)
{
	this->unscheduleAllSelectors();
	PLAY_LAYER->onQuit();
	GameSoundManager::sharedManager()->playEffect("quitSound_01.ogg", 1.0f, 0.0f, 0.7f);
}

void PauseLayer::onEdit(CCObject* sender)
{
	PLAY_LAYER->stopRecording();
	PLAY_LAYER->stopAllActions();
	PLAY_LAYER->unscheduleAllSelectors();

	GameSoundManager::sharedManager()->stopBackgroundMusic();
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

// 0x24fbb0
void PauseLayer::musicSliderChanged(CCObject* sender)
{
	float value = static_cast<SliderThumb*>(sender)->getValue();
	if (value < 0.03f)
		value = 0.0f;
	FMODAudioEngine::sharedEngine()->setBackgroundMusicVolume(value);
}

// 0x24fb50
void PauseLayer::sfxSliderChanged(CCObject* sender)
{
	float value = static_cast<SliderThumb*>(sender)->getValue();
	if (value < 0.03f)
		value = 0.0f;
	FMODAudioEngine::sharedEngine()->setEffectsVolume(value);
}

void PauseLayer::onNormalMode(CCObject* sender)
{
	CCDirector::sharedDirector()->getScheduler()->setTimeScale(1.0f);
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
	GM->toggleGameVariable("0027");
}

void PauseLayer::onAutoRetry(CCObject* sender)
{
	GM->toggleGameVariable("0026");
}

void PauseLayer::onRecordReplays(CCObject* sender)
{
	GM->setRecordGameplay(!GM->getRecordGameplay());
	if (!GM->getRecordGameplay())
		EveryplayToolbox::stopRecording();
}

// 0x24fd00
void PauseLayer::tryShowBanner(float dt)
{
	if (EveryplayToolbox::isRecording())
		return;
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

// 0x2d70f0 (2.011; no caller creates a button for it)
void PauseLayer::onTime(CCObject* sender)
{
	if (((CCNode*)sender)->getTag() == 1)
		CCDirector::sharedDirector()->getScheduler()->setTimeScale(0.1f);
	else
		CCDirector::sharedDirector()->getScheduler()->setTimeScale(1.0f);
	onResume(nullptr);
}
