#include "SetupPulsePopup.h"
#include "EffectGameObject.h"
#include "ConfigureHSVWidget.h"
#include "ButtonSprite.h"
#include "GameManager.h"
#include "GameToolbox.h"
#include "Slider.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "InfoAlertButton.h"

USING_NS_CC;
USING_NS_CC_EXT;

// inlined into SetupPulsePopup::create @0x40ed60 (0x1ec..0x204, 0x210..0x22c, 0x234, 0x260, 0x274, 0x278
// are left to init)
SetupPulsePopup::SetupPulsePopup() {
	m_colorPicker = NULL;
	m_unk1d8 = false;
	m_colorNodes = NULL;
	m_hsvNodes = NULL;
	m_targetObject = NULL;
	m_targetObjects = NULL;
	m_currentColorSprite = NULL;
	m_originalColorSprite = NULL;
	m_hsvValue = ccHSVValueDefault;
	m_targetIDInput = NULL;
	m_disableTextDelegate = false;
	m_touchTriggerToggle = NULL;
	m_spawnTriggerToggle = NULL;
	m_touchTriggered = false;
	m_spawnedByTrigger = false;
	m_mainOnlyToggle = NULL;
	m_detailOnlyToggle = NULL;
	m_mainOnlyLabel = NULL;
	m_detailOnlyLabel = NULL;
	m_groupMainOnly = false;
	m_groupSecondaryOnly = false;
	m_targetID = 0;
	m_ignoreColorChange = false;
	m_fadeInTime = 0;
	m_holdTime = 0;
	m_fadeOutTime = 0;
	m_isInitializing = false;
}

// 0x408800
SetupPulsePopup::~SetupPulsePopup() {
	removeAllChildrenWithCleanup(true);
	CC_SAFE_RELEASE(m_targetObject);
	CC_SAFE_RELEASE(m_targetObjects);
	CC_SAFE_RELEASE(m_colorNodes);
	CC_SAFE_RELEASE(m_hsvNodes);
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
}

// 0x40ed60
SetupPulsePopup* SetupPulsePopup::create(EffectGameObject* target, CCArray* targets) {
	SetupPulsePopup* pRet = new SetupPulsePopup();
	if (pRet->init(target, targets)) {
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return NULL;
}

// 0x40b5b0
bool SetupPulsePopup::init(EffectGameObject* target, CCArray* targets) {
	if (!CCLayerColor::initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	m_isInitializing = true;
	if (target) {
		m_targetObject = target;
		target->retain();
	}
	else if (targets) {
		m_targetObjects = targets;
		targets->retain();
	}

	m_colorNodes = CCArray::create();
	m_colorNodes->retain();
	m_hsvNodes = CCArray::create();
	m_hsvNodes->retain();

	m_ignoreColorChange = true;
	m_showInstant = true;
	determineStartValues();

	setOpacity(200);
	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);
	setTouchEnabled(true);
	setKeypadEnabled(true);
	m_disableTextDelegate = true;

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setContentSize(CCSize(450, 310));
	m_internalLayer->addChild(bg, -2);
	bg->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f));

	CCLabelBMFont* title = CCLabelBMFont::create("Setup Pulse Effect", "goldFont.fnt");
	m_internalLayer->addChild(title);
	title->setScale(0.8f);
	title->setPosition(CCPoint(winSize.width * 0.5f - 65.f, winSize.height * 0.5f + 138.f));

	CCMenuItemSpriteExtra* okBtn = CCMenuItemSpriteExtra::create(
		ButtonSprite::create("OK", 40, 0, 0.8f, true, "goldFont.fnt", "GJ_button_01.png", 30.f),
		NULL, this, menu_selector(SetupPulsePopup::closeColorSelect));
	m_buttonMenu = CCMenu::create(okBtn, NULL);
	m_internalLayer->addChild(m_buttonMenu, 10);
	m_buttonMenu->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f - 130.f));
	m_controlTouchID = -1;

	// fade in / hold / fade out rows, 27 apart
	ccColor3B inputBGColor = ccc3(108, 60, 36);
	CCPoint labelOffset(-10, 12);
	CCPoint timePos(winSize.width * 0.5f - 29.f, winSize.height * 0.5f - 44.f);

	CCLabelBMFont* fadeInText = CCLabelBMFont::create("Fade In: ", "goldFont.fnt");
	fadeInText->setScale(0.5f);
	fadeInText->setPosition(timePos + labelOffset);
	fadeInText->setAnchorPoint(CCPoint(1.f, 0.5f));
	m_internalLayer->addChild(fadeInText, 10);

	CCRect inputRect(0, 0, 40, 40);
	CCScale9Sprite* fadeInBG = CCScale9Sprite::create("square02b_small.png", inputRect);
	fadeInBG->setColor(inputBGColor);
	CCSize timeBGSize(60, 20);
	fadeInBG->setContentSize(timeBGSize);
	m_internalLayer->addChild(fadeInBG, -1);
	fadeInBG->setPosition(timePos + CCPoint(40, 0));

	// 2.011 keeps one placeholder variable: once a value is mixed, the later inputs also get "Mixed"
	const char* placeholder = "Num";
	if (m_fadeInTime == -0.1f)
		placeholder = "Mixed";
	m_fadeInInput = CCTextInputNode::create(50, 20, placeholder, "Thonburi", 24, "bigFont.fnt");
	m_internalLayer->addChild(m_fadeInInput, 20);
	m_fadeInInput->setPosition(fadeInBG->getPosition());
	m_fadeInInput->setMaxLabelScale(0.6f);
	m_fadeInInput->setMaxLabelWidth(50.f);
	m_fadeInInput->getTextField()->setVisible(false);
	m_fadeInInput->setCharLimit(4);
	m_fadeInInput->setAllowedChars("0123456789.");
	m_fadeInInput->setLabelPlaceholderColor(ccc3(120, 170, 240));
	m_fadeInInput->setLabelPlaceholderScale(0.5f);
	m_fadeInInput->setDelegate(this);
	m_fadeInInput->setTag(8);
	m_fadeInInput->setClearAtZero(true);

	m_fadeInSlider = Slider::create(this, menu_selector(SetupPulsePopup::sliderChanged), 0.8f);
	m_internalLayer->addChild(m_fadeInSlider);
	m_fadeInSlider->setBarVisibility(true);
	m_fadeInSlider->setPosition(timePos + CCPoint(-96, -1.5f));
	m_fadeInSlider->getThumb()->setTag(1);
	float value = 0;
	if (m_fadeInTime != -0.1f) {
		value = m_fadeInTime / 10.f;
		value = value < 1.f ? MAX(value, 0.f) : 1.f;
	}
	m_fadeInSlider->setValue(value);
	updateFadeInLabel(false);

	timePos = timePos + CCPoint(0, -27);

	CCLabelBMFont* holdText = CCLabelBMFont::create("Hold: ", "goldFont.fnt");
	holdText->setScale(0.5f);
	holdText->setPosition(timePos + labelOffset);
	holdText->setAnchorPoint(CCPoint(1.f, 0.5f));
	m_internalLayer->addChild(holdText, 10);

	CCScale9Sprite* holdBG = CCScale9Sprite::create("square02b_small.png", inputRect);
	holdBG->setColor(inputBGColor);
	holdBG->setContentSize(timeBGSize);
	m_internalLayer->addChild(holdBG, -1);
	holdBG->setPosition(timePos + CCPoint(40, 0));

	if (m_holdTime == -0.1f)
		placeholder = "Mixed";
	m_holdInput = CCTextInputNode::create(50, 20, placeholder, "Thonburi", 24, "bigFont.fnt");
	m_internalLayer->addChild(m_holdInput, 20);
	m_holdInput->setPosition(holdBG->getPosition());
	m_holdInput->setMaxLabelScale(0.6f);
	m_holdInput->setMaxLabelWidth(50.f);
	m_holdInput->getTextField()->setVisible(false);
	m_holdInput->setCharLimit(4);
	m_holdInput->setAllowedChars("0123456789.");
	m_holdInput->setLabelPlaceholderColor(ccc3(120, 170, 240));
	m_holdInput->setLabelPlaceholderScale(0.5f);
	m_holdInput->setDelegate(this);
	m_holdInput->setTag(9);
	m_holdInput->setClearAtZero(true);

	m_holdSlider = Slider::create(this, menu_selector(SetupPulsePopup::sliderChanged), 0.8f);
	m_internalLayer->addChild(m_holdSlider);
	m_holdSlider->setBarVisibility(true);
	m_holdSlider->setPosition(timePos + CCPoint(-96, -1.5f));
	m_holdSlider->getThumb()->setTag(2);
	value = 0;
	if (m_holdTime != -0.1f) {
		value = m_holdTime / 10.f;
		value = value < 1.f ? MAX(value, 0.f) : 1.f;
	}
	m_holdSlider->setValue(value);
	updateHoldLabel(false);

	timePos = timePos + CCPoint(0, -27);

	CCLabelBMFont* fadeOutText = CCLabelBMFont::create("Fade Out: ", "goldFont.fnt");
	fadeOutText->setScale(0.5f);
	fadeOutText->setPosition(timePos + labelOffset);
	fadeOutText->setAnchorPoint(CCPoint(1.f, 0.5f));
	m_internalLayer->addChild(fadeOutText, 10);

	CCScale9Sprite* fadeOutBG = CCScale9Sprite::create("square02b_small.png", inputRect);
	fadeOutBG->setColor(inputBGColor);
	fadeOutBG->setContentSize(timeBGSize);
	m_internalLayer->addChild(fadeOutBG, -1);
	fadeOutBG->setPosition(timePos + CCPoint(40, 0));

	if (m_fadeOutTime == -0.1f)
		placeholder = "Mixed";
	m_fadeOutInput = CCTextInputNode::create(50, 20, placeholder, "Thonburi", 24, "bigFont.fnt");
	m_internalLayer->addChild(m_fadeOutInput, 20);
	m_fadeOutInput->setPosition(fadeOutBG->getPosition());
	m_fadeOutInput->setMaxLabelScale(0.6f);
	m_fadeOutInput->setMaxLabelWidth(50.f);
	m_fadeOutInput->getTextField()->setVisible(false);
	m_fadeOutInput->setCharLimit(4);
	m_fadeOutInput->setAllowedChars("0123456789.");
	m_fadeOutInput->setLabelPlaceholderColor(ccc3(120, 170, 240));
	m_fadeOutInput->setLabelPlaceholderScale(0.5f);
	m_fadeOutInput->setDelegate(this);
	m_fadeOutInput->setTag(10);
	m_fadeOutInput->setClearAtZero(true);

	m_fadeOutSlider = Slider::create(this, menu_selector(SetupPulsePopup::sliderChanged), 0.8f);
	m_internalLayer->addChild(m_fadeOutSlider);
	m_fadeOutSlider->setBarVisibility(true);
	m_fadeOutSlider->setPosition(timePos + CCPoint(-96, -1.5f));
	m_fadeOutSlider->getThumb()->setTag(3);
	value = 0;
	if (m_fadeOutTime != -0.1f) {
		value = m_fadeOutTime / 10.f;
		value = value < 1.f ? MAX(value, 0.f) : 1.f;
	}
	m_fadeOutSlider->setValue(value);
	updateFadeOutLabel(false);

	// target type: channel or group
	CCPoint targetPos(winSize.width * 0.5f + 145.f, winSize.height * 0.5f - 60.f);
	CCPoint targetMenuPos = m_buttonMenu->convertToNodeSpace(targetPos);

	CCLabelBMFont* targetTypeText = CCLabelBMFont::create("Target Type", "goldFont.fnt");
	m_internalLayer->addChild(targetTypeText);
	targetTypeText->setPosition(targetPos + CCPoint(0, 25));
	targetTypeText->setScale(0.5f);

	m_channelButton = CCMenuItemSpriteExtra::create(
		ButtonSprite::create("Channel", 45, 0, 0.45f, true, "bigFont.fnt", "GJ_button_04.png", 25.f),
		NULL, this, menu_selector(SetupPulsePopup::onSelectTargetMode));
	m_buttonMenu->addChild(m_channelButton);
	m_channelButton->setTag(0);

	m_groupButton = CCMenuItemSpriteExtra::create(
		ButtonSprite::create("Group", 45, 0, 0.45f, true, "bigFont.fnt", "GJ_button_04.png", 25.f),
		NULL, this, menu_selector(SetupPulsePopup::onSelectTargetMode));
	m_buttonMenu->addChild(m_groupButton);
	m_groupButton->setTag(1);

	m_channelButton->setPosition(targetMenuPos + CCPoint(-35, 0));
	m_groupButton->setPosition(targetMenuPos + CCPoint(35, 0));

	m_targetIDLabel = CCLabelBMFont::create("Channel ID", "goldFont.fnt");
	m_internalLayer->addChild(m_targetIDLabel);
	m_targetIDLabel->setScale(0.5f);
	m_targetIDLabel->setPosition(targetPos + CCPoint(0, -35));

	CCPoint idPos = targetPos + CCPoint(0, -65);

	CCScale9Sprite* idBG = CCScale9Sprite::create("square02b_small.png", inputRect);
	idBG->setOpacity(100);
	idBG->setColor(ccc3(0, 0, 0));
	CCSize idBGSize(50, 30);
	idBG->setContentSize(idBGSize);
	m_internalLayer->addChild(idBG, -1);
	idBG->setPosition(idPos);

	m_targetIDInput = CCTextInputNode::create(50, 40, "Num", "Thonburi", 24, "bigFont.fnt");
	m_internalLayer->addChild(m_targetIDInput, 20);
	m_targetIDInput->setPosition(idPos);
	m_targetIDInput->setMaxLabelScale(0.6f);
	m_targetIDInput->setMaxLabelWidth(200.f);
	m_targetIDInput->getTextField()->setVisible(false);
	m_targetIDInput->setCharLimit(3);
	m_targetIDInput->setAllowedChars("0123456789");
	m_targetIDInput->setLabelPlaceholderColor(ccc3(120, 170, 240));
	m_targetIDInput->setLabelPlaceholderScale(0.5f);
	m_targetIDInput->setDelegate(this);
	m_targetIDInput->setTag(4);
	m_targetIDInput->setClearAtZero(true);

	CCPoint idMenuPos = m_buttonMenu->convertToNodeSpace(idPos);

	CCSprite* prevSpr = CCSprite::createWithSpriteFrameName("edit_leftBtn_001.png");
	prevSpr->setScale(1.1f);
	CCMenuItemSpriteExtra* prevBtn = CCMenuItemSpriteExtra::create(prevSpr, NULL, this, menu_selector(SetupPulsePopup::onUpdateCustomColor));
	m_buttonMenu->addChild(prevBtn);
	prevBtn->setTag(1);
	prevBtn->setPosition(idMenuPos + CCPoint(-50, 0));
	prevBtn->setSizeMult(2.f);

	CCSprite* nextSpr = CCSprite::createWithSpriteFrameName("edit_rightBtn_001.png");
	nextSpr->setScale(1.1f);
	CCMenuItemSpriteExtra* nextBtn = CCMenuItemSpriteExtra::create(nextSpr, NULL, this, menu_selector(SetupPulsePopup::onUpdateCustomColor));
	m_buttonMenu->addChild(nextBtn);
	nextBtn->setTag(2);
	nextBtn->setPosition(idMenuPos + CCPoint(50, 0));
	nextBtn->setSizeMult(2.f);

	m_specialTargetButton = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_plus2Btn_001.png"),
		NULL, this, menu_selector(SetupPulsePopup::onSelectSpecialTargetID));
	m_buttonMenu->addChild(m_specialTargetButton);
	m_specialTargetButton->setPosition(idMenuPos + CCPoint(50, 30));
	m_specialTargetButton->setVisible(false);

	// pulse mode: color or HSV
	CCLabelBMFont* pulseModeText = CCLabelBMFont::create("Pulse Mode", "goldFont.fnt");
	m_internalLayer->addChild(pulseModeText);
	pulseModeText->setPosition(targetPos + CCPoint(0, 75));
	pulseModeText->setScale(0.5f);

	CCPoint modeMenuPos = m_buttonMenu->convertToNodeSpace(pulseModeText->getPosition() + CCPoint(0, -25));

	m_colorModeButton = CCMenuItemSpriteExtra::create(
		ButtonSprite::create("Color", 45, 0, 0.45f, true, "bigFont.fnt", "GJ_button_04.png", 25.f),
		NULL, this, menu_selector(SetupPulsePopup::onSelectPulseMode));
	m_buttonMenu->addChild(m_colorModeButton);
	m_colorModeButton->setTag(0);

	m_hsvModeButton = CCMenuItemSpriteExtra::create(
		ButtonSprite::create("HSV", 45, 0, 0.45f, true, "bigFont.fnt", "GJ_button_04.png", 25.f),
		NULL, this, menu_selector(SetupPulsePopup::onSelectPulseMode));
	m_buttonMenu->addChild(m_hsvModeButton);
	m_hsvModeButton->setTag(1);

	m_colorModeButton->setPosition(modeMenuPos + CCPoint(-35, 0));
	m_hsvModeButton->setPosition(modeMenuPos + CCPoint(35, 0));

	// toggles
	CCPoint triggerPos(winSize.width * 0.5f - 200.f, winSize.height * 0.5f - 130.f);
	m_touchTriggerToggle = GameToolbox::createToggleButton("Touch\nTriggered", menu_selector(SetupPulsePopup::onTouchTriggered), m_touchTriggered, m_buttonMenu,
		triggerPos, this, m_internalLayer, 0.7f, 0.3f, 0, CCPoint(8, 0), "bigFont.fnt", false, 0);
	m_spawnTriggerToggle = GameToolbox::createToggleButton("Spawn\nTriggered", menu_selector(SetupPulsePopup::onSpawnedByTrigger), m_spawnedByTrigger, m_buttonMenu,
		triggerPos + CCPoint(90, 0), this, m_internalLayer, 0.7f, 0.3f, 0, CCPoint(8, 0), "bigFont.fnt", false, 0);

	CCPoint groupPos(winSize.width * 0.5f + 95.f, winSize.height * 0.5f + 130.f);
	m_mainOnlyToggle = GameToolbox::createToggleButton("Main\nOnly", menu_selector(SetupPulsePopup::onGroupMainOnly), m_groupMainOnly, m_buttonMenu,
		groupPos, this, m_internalLayer, 0.7f, 0.3f, 0, CCPoint(8, 0), "bigFont.fnt", false, 1100);
	m_mainOnlyLabel = m_internalLayer->getChildByTag(1100);
	m_detailOnlyToggle = GameToolbox::createToggleButton("Detail\nOnly", menu_selector(SetupPulsePopup::onGroupSecondaryOnly), m_groupSecondaryOnly, m_buttonMenu,
		groupPos + CCPoint(0, -30), this, m_internalLayer, 0.7f, 0.3f, 0, CCPoint(8, 0), "bigFont.fnt", false, 1200);
	m_detailOnlyLabel = m_internalLayer->getChildByTag(1200);

	// color mode nodes
	CCScale9Sprite* colorBG = CCScale9Sprite::create("square02_001.png", CCRect(0, 0, 80, 80));
	colorBG->setOpacity(75);
	colorBG->setContentSize(CCSize(260, 145));
	m_internalLayer->addChild(colorBG, -1);
	colorBG->setPosition(CCPoint(winSize.width * 0.5f - 65.f, winSize.height * 0.5f + 52.f));
	m_colorNodes->addObject(colorBG);

	m_colorPicker = CCControlColourPicker::create();
	m_colorPicker->setDelegate(this);
	m_internalLayer->addChild(m_colorPicker, 2);
	m_colorPicker->setPosition(CCPoint(winSize.width * 0.5f - 25.f, winSize.height * 0.5f + 35.f));
	m_colorPicker->setScale(0.8f);
	m_colorNodes->addObject(m_colorPicker);

	ButtonSprite* copySpr = ButtonSprite::create("Copy", 40, 0, 0.6f, true, "goldFont.fnt", "GJ_button_04.png", 30.f);
	ButtonSprite* pasteSpr = ButtonSprite::create("Paste", 40, 0, 0.6f, true, "goldFont.fnt", "GJ_button_04.png", 30.f);
	CCMenuItemSpriteExtra* copyBtn = CCMenuItemSpriteExtra::create(copySpr, NULL, this, menu_selector(SetupPulsePopup::onCopy));
	m_buttonMenu->addChild(copyBtn);
	CCMenuItemSpriteExtra* pasteBtn = CCMenuItemSpriteExtra::create(pasteSpr, NULL, this, menu_selector(SetupPulsePopup::onPaste));
	m_buttonMenu->addChild(pasteBtn);
	copyBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f + 190.f, winSize.height * 0.5f + 130.f)));
	pasteBtn->setPosition(copyBtn->getPosition() + CCPoint(0, -40));
	m_colorNodes->addObject(copyBtn);
	m_colorNodes->addObject(pasteBtn);

	m_currentColorSprite = CCSprite::createWithSpriteFrameName("whiteSquare60_001.png");
	m_currentColorSprite->setScale(1.f);
	m_internalLayer->addChild(m_currentColorSprite, 5);
	m_currentColorSprite->setPosition(CCPoint(winSize.width * 0.5f - 135.f, winSize.height * 0.5f + 60.f));
	m_colorNodes->addObject(m_currentColorSprite);

	m_originalColorSprite = CCSprite::createWithSpriteFrameName("whiteSquare60_001.png");
	m_originalColorSprite->setScale(1.f);
	m_internalLayer->addChild(m_originalColorSprite, 5);
	m_originalColorSprite->setPosition(m_currentColorSprite->getPosition() + CCPoint(0, -30));
	m_colorNodes->addObject(m_originalColorSprite);

	selectColor(m_color);

	// HSV mode nodes
	m_hsvWidget = ConfigureHSVWidget::create(m_hsvValue, false);
	addChild(m_hsvWidget);
	m_hsvWidget->setPosition(CCPoint(winSize.width * 0.5f - 75.f, winSize.height * 0.5f + 45.f));
	m_hsvWidget->setScale(0.85f);
	m_hsvNodes->addObject(m_hsvWidget);

	targetPos = CCPoint(winSize.width * 0.5f + 142.f, winSize.height * 0.5f + 76.f);

	CCLabelBMFont* colorIDText = CCLabelBMFont::create("Color ID", "goldFont.fnt");
	addChild(colorIDText);
	colorIDText->setScale(0.5f);
	colorIDText->setPosition(targetPos);
	m_hsvNodes->addObject(colorIDText);

	CCPoint copyColorPos = targetPos + CCPoint(0, -30);

	CCScale9Sprite* copyColorBG = CCScale9Sprite::create("square02b_small.png", inputRect);
	copyColorBG->setOpacity(100);
	copyColorBG->setColor(ccc3(0, 0, 0));
	copyColorBG->setContentSize(idBGSize);
	m_internalLayer->addChild(copyColorBG, -1);
	copyColorBG->setPosition(copyColorPos);
	m_hsvNodes->addObject(copyColorBG);

	m_copyColorInput = CCTextInputNode::create(50, 40, "Num", "Thonburi", 24, "bigFont.fnt");
	m_internalLayer->addChild(m_copyColorInput, 20);
	m_copyColorInput->setPosition(copyColorPos);
	m_copyColorInput->setMaxLabelScale(0.6f);
	m_copyColorInput->setMaxLabelWidth(200.f);
	m_copyColorInput->getTextField()->setVisible(false);
	m_copyColorInput->setCharLimit(3);
	m_copyColorInput->setAllowedChars("0123456789");
	m_copyColorInput->setLabelPlaceholderColor(ccc3(120, 170, 240));
	m_copyColorInput->setLabelPlaceholderScale(0.5f);
	m_copyColorInput->setDelegate(this);
	m_copyColorInput->setTag(5);
	m_copyColorInput->setClearAtZero(true);
	m_hsvNodes->addObject(m_copyColorInput);

	idMenuPos = m_buttonMenu->convertToNodeSpace(copyColorPos);

	CCSprite* copyPrevSpr = CCSprite::createWithSpriteFrameName("edit_leftBtn_001.png");
	copyPrevSpr->setScale(1.1f);
	CCMenuItemSpriteExtra* copyPrevBtn = CCMenuItemSpriteExtra::create(copyPrevSpr, NULL, this, menu_selector(SetupPulsePopup::onUpdateCopyColor));
	m_buttonMenu->addChild(copyPrevBtn);
	copyPrevBtn->setTag(1);
	copyPrevBtn->setPosition(idMenuPos + CCPoint(-50, 0));
	copyPrevBtn->setSizeMult(2.f);
	m_hsvNodes->addObject(copyPrevBtn);

	CCSprite* copyNextSpr = CCSprite::createWithSpriteFrameName("edit_rightBtn_001.png");
	copyNextSpr->setScale(1.1f);
	CCMenuItemSpriteExtra* copyNextBtn = CCMenuItemSpriteExtra::create(copyNextSpr, NULL, this, menu_selector(SetupPulsePopup::onUpdateCopyColor));
	m_buttonMenu->addChild(copyNextBtn);
	copyNextBtn->setTag(2);
	copyNextBtn->setPosition(idMenuPos + CCPoint(50, 0));
	copyNextBtn->setSizeMult(2.f);
	m_hsvNodes->addObject(copyNextBtn);

	CCMenuItemSpriteExtra* specialColorBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_plus2Btn_001.png"),
		NULL, this, menu_selector(SetupPulsePopup::onSelectSpecialColor));
	m_buttonMenu->addChild(specialColorBtn);
	specialColorBtn->setPosition(m_buttonMenu->convertToNodeSpace(copyColorPos + CCPoint(50, 40)));
	m_hsvNodes->addObject(specialColorBtn);

	InfoAlertButton* infoBtn = InfoAlertButton::create("Pulse Effect",
		"<cy>Applies a temporary color effect to a group or channel.</c>\n"
		"- <cg>Color Mode tints the target to the selected color.</c>\n"
		"<cl>HSV Mode modifies the base colors Hue, saturation and brightness</c>\n"
		"<cp>HSV mode can optionally use another color as the base (Color ID)</c>\n"
		"<cg>Target Type target a channel or a group.</c>\n"
		" <cy>You can toggle the group to target main, detail or both colors.</c>", 1.f);
	m_buttonMenu->addChild(infoBtn);
	infoBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f - 225.f + 18.f, winSize.height * 0.5f + 155.f - 18.f)));

	CCObject* modeBtn = NULL;
	if (m_pulseMode == 0)
		modeBtn = m_colorModeButton;
	else if (m_pulseMode == 1)
		modeBtn = m_hsvModeButton;
	onSelectPulseMode(modeBtn);

	CCObject* targetBtn = NULL;
	if (m_pulseTargetType == 0)
		targetBtn = m_channelButton;
	else if (m_pulseTargetType == 1)
		targetBtn = m_groupButton;
	onSelectTargetMode(targetBtn);

	updateTextInputLabel();
	updateCopyColorTextInputLabel();
	m_ignoreColorChange = false;
	m_isInitializing = false;
	return true;
}

// 0x408d50 (several triggers: flags only if all have them; values that differ become mixed: times -0.1,
// modes -1, IDs 0, color white, HSV hue -0.001 for ConfigureHSVWidget)
void SetupPulsePopup::determineStartValues() {
	if (m_targetObject) {
		m_touchTriggered = m_targetObject->getTouchTriggered();
		m_spawnedByTrigger = m_targetObject->getSpawnedByTrigger();
		m_color = m_targetObject->getTintColor();
		m_targetID = m_targetObject->getTargetID();
		m_copyColorID = m_targetObject->getCopyColorIdx();
		m_fadeInTime = m_targetObject->getFadeInTime();
		m_holdTime = m_targetObject->getHoldTime();
		m_fadeOutTime = m_targetObject->getFadeOutTime();
		m_pulseMode = m_targetObject->getPulseMode();
		m_hsvValue = m_targetObject->getHSVValue();
		m_pulseTargetType = m_targetObject->getPulseTargetType();
		m_groupMainOnly = m_targetObject->getGroupMainOnly();
		m_groupSecondaryOnly = m_targetObject->getGroupSecondaryOnly();
	}
	else if (m_targetObjects && m_targetObjects->count()) {
		m_touchTriggered = true;
		m_hsvValue = ccHSVValueDefault;
		m_spawnedByTrigger = true;
		m_groupMainOnly = true;
		m_groupSecondaryOnly = true;
		m_color = ccc3(255, 255, 255);
		m_targetID = -1;
		m_copyColorID = -1;

		bool firstHSV = true;
		bool hsvMixed = false;
		int targetType = -1;
		int pulseMode = -1;
		float fadeOut = -1.f;
		float hold = -1.f;
		float fadeIn = -1.f;
		bool firstColor = true;
		bool colorMixed = false;

		for (unsigned int i = 0; i < m_targetObjects->count(); i++) {
			EffectGameObject* obj = (EffectGameObject*)m_targetObjects->objectAtIndex(i);

			if (!obj->getTouchTriggered())
				m_touchTriggered = false;
			if (!obj->getSpawnedByTrigger())
				m_spawnedByTrigger = false;
			if (!obj->getGroupMainOnly())
				m_groupMainOnly = false;
			if (!obj->getGroupSecondaryOnly())
				m_groupSecondaryOnly = false;

			if (fadeIn == -1.f)
				fadeIn = obj->getFadeInTime();
			else if (fadeIn != obj->getFadeInTime())
				fadeIn = -2.f;

			if (hold == -1.f)
				hold = obj->getHoldTime();
			else if (hold != obj->getHoldTime())
				hold = -2.f;

			if (fadeOut == -1.f)
				fadeOut = obj->getFadeOutTime();
			else if (fadeOut != obj->getFadeOutTime())
				fadeOut = -2.f;

			if (pulseMode == -1)
				pulseMode = obj->getPulseMode();
			else if (pulseMode != obj->getPulseMode())
				pulseMode = -2;

			if (targetType == -1)
				targetType = obj->getPulseTargetType();
			else if (targetType != obj->getPulseTargetType())
				targetType = -2;

			if (!colorMixed) {
				if (firstColor) {
					m_color = obj->getTintColor();
					firstColor = false;
				}
				else {
					ccColor3B color = obj->getTintColor();
					if (m_color.r != color.r || m_color.g != color.g || m_color.b != color.b) {
						m_color = ccc3(255, 255, 255);
						colorMixed = true;
					}
				}
			}

			if (!hsvMixed) {
				if (firstHSV) {
					m_hsvValue = obj->getHSVValue();
					firstHSV = false;
				}
				else {
					ccHSVValue hsv = obj->getHSVValue();
					if (m_hsvValue.h != hsv.h || m_hsvValue.s != hsv.s || m_hsvValue.v != hsv.v
						|| m_hsvValue.absoluteSaturation != hsv.absoluteSaturation || m_hsvValue.absoluteBrightness != hsv.absoluteBrightness) {
						m_hsvValue.h = -0.001f;
						m_hsvValue.s = 0;
						m_hsvValue.v = 0;
						m_hsvValue.absoluteSaturation = false;
						m_hsvValue.absoluteBrightness = false;
						hsvMixed = true;
					}
				}
			}

			if (m_targetID == -1)
				m_targetID = obj->getTargetID();
			else if (m_targetID != obj->getTargetID())
				m_targetID = 0;

			if (m_copyColorID == -1)
				m_copyColorID = obj->getCopyColorIdx();
			else if (m_copyColorID != obj->getCopyColorIdx())
				m_copyColorID = 0;
		}

		// a shared 0 also ends up mixed (2.011 keeps only values > 0)
		m_fadeInTime = fadeIn > 0 ? fadeIn : -0.1f;
		m_holdTime = hold > 0 ? hold : -0.1f;
		m_fadeOutTime = fadeOut > 0 ? fadeOut : -0.1f;
		m_pulseMode = pulseMode > 0 ? pulseMode : -1;
		m_pulseTargetType = targetType > 0 ? targetType : -1;
	}
}

// 0x40a060
void SetupPulsePopup::show() {
	m_ignoreColorChange = true;
	m_originalColor = getColorValue();
	colorValueChanged(m_originalColor);
	m_ignoreColorChange = false;

	CCNode* parent = m_targetScene;
	if (!parent)
		parent = CCDirector::sharedDirector()->getRunningScene();
	if (m_zOrderPriority == 0)
		m_zOrderPriority = 105;
	parent->addChild(this, m_zOrderPriority);
}

// 0x40a140 (the color argument is not read)
void SetupPulsePopup::colorValueChanged(ccColor3B color) {
	if (!m_currentColorSprite)
		return;
	m_color = getColorValue();
	m_currentColorSprite->setColor(m_color);
	m_originalColorSprite->setColor(m_originalColor);
	updateColorValue();
}

// 0x409ed0
void SetupPulsePopup::updateColorValue() {
	if (m_ignoreColorChange)
		return;
	if (m_targetObject) {
		m_targetObject->setTintColor(m_color);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setTintColor(m_color);
	}
}

// 0x409f90
void SetupPulsePopup::selectColor(ccColor3B color) {
	m_colorPicker->setColorValue(color);
}

// 0x40a020
ccColor3B SetupPulsePopup::getColorValue() {
	return m_colorPicker->getColorValue();
}

// 0x40a1f0
void SetupPulsePopup::onCopy(CCObject* sender) {
	GameManager::sharedState()->setStoredColor(getColorValue());
}

// 0x409fc0
void SetupPulsePopup::onPaste(CCObject* sender) {
	selectColor(GameManager::sharedState()->getStoredColor());
}

// 0x409480
void SetupPulsePopup::updateTouchTriggered() {
	if (m_targetObject) {
		m_targetObject->setTouchTriggered(m_touchTriggered);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setTouchTriggered(m_touchTriggered);
	}
}

// 0x409520
void SetupPulsePopup::updateSpawnedByTrigger() {
	if (m_targetObject) {
		m_targetObject->setSpawnedByTrigger(m_spawnedByTrigger);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setSpawnedByTrigger(m_spawnedByTrigger);
	}
}

// 0x409640 (touch and spawn triggered exclude each other; the GameToolbox toggles are on when the flag is set)
void SetupPulsePopup::onTouchTriggered(CCObject* sender) {
	m_touchTriggered = !m_touchTriggered;
	if (m_touchTriggered && m_spawnedByTrigger) {
		m_spawnedByTrigger = false;
		updateSpawnedByTrigger();
		m_spawnTriggerToggle->toggle(m_spawnedByTrigger);
	}
	updateTouchTriggered();
}

// 0x4095c0
void SetupPulsePopup::onSpawnedByTrigger(CCObject* sender) {
	m_spawnedByTrigger = !m_spawnedByTrigger;
	if (m_spawnedByTrigger && m_touchTriggered) {
		m_touchTriggered = false;
		updateTouchTriggered();
		m_touchTriggerToggle->toggle(m_touchTriggered);
	}
	updateSpawnedByTrigger();
}

// 0x4096c0
void SetupPulsePopup::updateGroupMainOnly() {
	if (m_targetObject) {
		m_targetObject->setGroupMainOnly(m_groupMainOnly);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setGroupMainOnly(m_groupMainOnly);
	}
}

// 0x409760
void SetupPulsePopup::updateGroupSecondaryOnly() {
	if (m_targetObject) {
		m_targetObject->setGroupSecondaryOnly(m_groupSecondaryOnly);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setGroupSecondaryOnly(m_groupSecondaryOnly);
	}
}

// 0x409880 (main only and detail only exclude each other)
void SetupPulsePopup::onGroupMainOnly(CCObject* sender) {
	m_groupMainOnly = !m_groupMainOnly;
	if (m_groupMainOnly && m_groupSecondaryOnly) {
		m_groupSecondaryOnly = false;
		updateGroupSecondaryOnly();
		m_detailOnlyToggle->toggle(m_groupSecondaryOnly);
	}
	updateGroupMainOnly();
}

// 0x409800
void SetupPulsePopup::onGroupSecondaryOnly(CCObject* sender) {
	m_groupSecondaryOnly = !m_groupSecondaryOnly;
	if (m_groupSecondaryOnly && m_groupMainOnly) {
		m_groupMainOnly = false;
		updateGroupMainOnly();
		m_mainOnlyToggle->toggle(m_groupMainOnly);
	}
	updateGroupSecondaryOnly();
}

// 0x409900
void SetupPulsePopup::updateFadeInTime() {
	if (m_targetObject) {
		m_targetObject->setFadeInTime(m_fadeInTime);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setFadeInTime(m_fadeInTime);
	}
}

// 0x4099a0
void SetupPulsePopup::updateHoldTime() {
	if (m_targetObject) {
		m_targetObject->setHoldTime(m_holdTime);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setHoldTime(m_holdTime);
	}
}

// 0x409a40
void SetupPulsePopup::updateFadeOutTime() {
	if (m_targetObject) {
		m_targetObject->setFadeOutTime(m_fadeOutTime);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setFadeOutTime(m_fadeOutTime);
	}
}

// 0x408990 (whole numbers without decimals unless forceDecimal)
void SetupPulsePopup::updateFadeInLabel(bool forceDecimal) {
	m_disableTextDelegate = true;
	const char* text;
	if (m_fadeInTime == -0.1f)
		text = "Mixed";
	else if (!forceDecimal && m_fadeInTime - (int)m_fadeInTime == 0)
		text = CCString::createWithFormat("%i", (int)m_fadeInTime)->getCString();
	else
		text = CCString::createWithFormat("%.02f", m_fadeInTime)->getCString();
	m_fadeInInput->setString(text);
	m_disableTextDelegate = false;
}

// 0x408ad0
void SetupPulsePopup::updateHoldLabel(bool forceDecimal) {
	m_disableTextDelegate = true;
	const char* text;
	if (m_holdTime == -0.1f)
		text = "Mixed";
	else if (!forceDecimal && m_holdTime - (int)m_holdTime == 0)
		text = CCString::createWithFormat("%i", (int)m_holdTime)->getCString();
	else
		text = CCString::createWithFormat("%.02f", m_holdTime)->getCString();
	m_holdInput->setString(text);
	m_disableTextDelegate = false;
}

// 0x408c10
void SetupPulsePopup::updateFadeOutLabel(bool forceDecimal) {
	m_disableTextDelegate = true;
	const char* text;
	if (m_fadeOutTime == -0.1f)
		text = "Mixed";
	else if (!forceDecimal && m_fadeOutTime - (int)m_fadeOutTime == 0)
		text = CCString::createWithFormat("%i", (int)m_fadeOutTime)->getCString();
	else
		text = CCString::createWithFormat("%.02f", m_fadeOutTime)->getCString();
	m_fadeOutInput->setString(text);
	m_disableTextDelegate = false;
}

// 0x409ae0 (thumb tag 1 = fade in, 2 = hold, 3 = fade out; 0..10 in steps of 0.1)
void SetupPulsePopup::sliderChanged(CCObject* sender) {
	float value = CCString::createWithFormat("%.01f", static_cast<SliderThumb*>(sender)->getValue() * 10.f)->floatValue();
	switch (static_cast<CCNode*>(sender)->getTag()) {
	case 1:
		m_fadeInTime = value;
		updateFadeInTime();
		updateFadeInLabel(true);
		break;
	case 2:
		m_holdTime = value;
		updateHoldTime();
		updateHoldLabel(true);
		break;
	case 3:
		m_fadeOutTime = value;
		updateFadeOutTime();
		updateFadeOutLabel(true);
		break;
	}
}

// 0x409be0
void SetupPulsePopup::updateHSVValue() {
	if (m_targetObject) {
		m_targetObject->setHSVValue(m_hsvValue);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setHSVValue(m_hsvValue);
	}
}

// 0x40a260
void SetupPulsePopup::updateTargetID() {
	if (m_targetObject) {
		m_targetObject->setTargetID(m_targetID);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setTargetID(m_targetID);
	}
}

// 0x40a300
void SetupPulsePopup::updateCopyColor() {
	if (m_targetObject) {
		m_targetObject->setCopyColorIdx(m_copyColorID);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setCopyColorIdx(m_copyColorID);
	}
}

// 0x40a3a0
void SetupPulsePopup::updatePulseMode() {
	if (m_targetObject) {
		m_targetObject->setPulseMode(m_pulseMode);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setPulseMode(m_pulseMode);
	}
}

// 0x40a610
void SetupPulsePopup::updatePulseTargetType() {
	if (m_targetObject) {
		m_targetObject->setPulseTargetType(m_pulseTargetType);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setPulseTargetType(m_pulseTargetType);
	}
}

// 0x40a440 (button tag 0 = color, 1 = HSV; NULL = mixed, neither selected)
void SetupPulsePopup::onSelectPulseMode(CCObject* sender) {
	int mode;
	bool hsvMode;
	const char* hsvImage;
	if (!sender) {
		mode = -1;
		static_cast<ButtonSprite*>(m_colorModeButton->getNormalImage())->updateBGImage("GJ_button_04.png");
		hsvMode = false;
		hsvImage = "GJ_button_04.png";
	}
	else {
		mode = static_cast<CCNode*>(sender)->getTag();
		if (mode == 0) {
			static_cast<ButtonSprite*>(m_colorModeButton->getNormalImage())->updateBGImage("GJ_button_02.png");
			hsvImage = "GJ_button_04.png";
			hsvMode = false;
		}
		else {
			static_cast<ButtonSprite*>(m_colorModeButton->getNormalImage())->updateBGImage("GJ_button_04.png");
			if (mode == 1) {
				hsvMode = true;
				hsvImage = "GJ_button_02.png";
			}
			else {
				hsvMode = false;
				hsvImage = "GJ_button_04.png";
			}
		}
	}
	static_cast<ButtonSprite*>(m_hsvModeButton->getNormalImage())->updateBGImage(hsvImage);

	for (unsigned int i = 0; i < m_colorNodes->count(); i++)
		((CCNode*)m_colorNodes->objectAtIndex(i))->setVisible(mode == 0);
	for (unsigned int i = 0; i < m_hsvNodes->count(); i++)
		((CCNode*)m_hsvNodes->objectAtIndex(i))->setVisible(hsvMode);
	m_copyColorInput->setTouchEnabled(hsvMode);

	m_pulseMode = mode;
	if (!m_isInitializing)
		updatePulseMode();
}

// 0x40b150 (button tag 0 = channel, 1 = group; NULL = mixed, neither selected)
void SetupPulsePopup::onSelectTargetMode(CCObject* sender) {
	int type;
	bool channelMode;
	bool groupMode;
	const char* text;
	if (!sender) {
		type = -1;
		static_cast<ButtonSprite*>(m_channelButton->getNormalImage())->updateBGImage("GJ_button_04.png");
		static_cast<ButtonSprite*>(m_groupButton->getNormalImage())->updateBGImage("GJ_button_04.png");
		groupMode = false;
		text = "ID";
		channelMode = false;
	}
	else {
		type = static_cast<CCNode*>(sender)->getTag();
		if (type == 0) {
			static_cast<ButtonSprite*>(m_channelButton->getNormalImage())->updateBGImage("GJ_button_02.png");
			groupMode = false;
			static_cast<ButtonSprite*>(m_groupButton->getNormalImage())->updateBGImage("GJ_button_04.png");
			text = "Channel ID";
			channelMode = true;
		}
		else {
			static_cast<ButtonSprite*>(m_channelButton->getNormalImage())->updateBGImage("GJ_button_04.png");
			if (type == 1) {
				groupMode = true;
				static_cast<ButtonSprite*>(m_groupButton->getNormalImage())->updateBGImage("GJ_button_02.png");
				text = "Group ID";
				channelMode = false;
			}
			else {
				static_cast<ButtonSprite*>(m_groupButton->getNormalImage())->updateBGImage("GJ_button_04.png");
				groupMode = false;
				text = "ID";
				channelMode = false;
			}
		}
	}

	m_specialTargetButton->setVisible(channelMode);
	m_specialTargetButton->setEnabled(channelMode);
	m_mainOnlyToggle->setVisible(groupMode);
	m_mainOnlyToggle->setEnabled(groupMode);
	if (m_mainOnlyLabel)
		m_mainOnlyLabel->setVisible(groupMode);
	m_detailOnlyToggle->setVisible(groupMode);
	m_detailOnlyToggle->setEnabled(groupMode);
	if (m_detailOnlyLabel)
		m_detailOnlyLabel->setVisible(groupMode);
	m_targetIDLabel->setString(text);

	m_pulseTargetType = type;
	// special channels (> 999) are not groups
	if (type == 1 && m_targetID > 999) {
		m_targetID = 0;
		updateTargetID();
		updateTextInputLabel();
	}
	if (!m_isInitializing)
		updatePulseTargetType();
}

// 0x40a6b0 (the trigger's label, tag 999, shows the target ID or the special channel's name)
void SetupPulsePopup::updateEditorLabel() {
	if (m_targetObject) {
		CCLabelBMFont* label = (CCLabelBMFont*)m_targetObject->getChildByTag(999);
		if (label) {
			const char* text = CCString::createWithFormat("%i", m_targetObject->getTargetID())->getCString();
			if (m_targetObject->getTargetID() > 999)
				text = GJSpecialColorSelect::textForColorIdx(m_targetObject->getTargetID());
			label->setString(text);
		}
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++) {
			EffectGameObject* obj = (EffectGameObject*)m_targetObjects->objectAtIndex(i);
			CCLabelBMFont* label = (CCLabelBMFont*)obj->getChildByTag(999);
			if (label) {
				const char* text = CCString::createWithFormat("%i", obj->getTargetID())->getCString();
				if (obj->getTargetID() > 999)
					text = GJSpecialColorSelect::textForColorIdx(obj->getTargetID());
				label->setString(text);
			}
		}
	}
}

// 0x40af60 (special channels show their name, see GJSpecialColorSelect)
void SetupPulsePopup::updateTextInputLabel() {
	m_disableTextDelegate = true;
	const char* text = CCString::createWithFormat("%i", m_targetID)->getCString();
	if (m_targetID >= 1000)
		text = "0";
	m_targetIDInput->setString(text);
	if (m_targetID > 999)
		m_targetIDInput->updateLabel(GJSpecialColorSelect::textForColorIdx(m_targetID));
	m_disableTextDelegate = false;
}

// 0x40b3c0
void SetupPulsePopup::updateCopyColorTextInputLabel() {
	m_disableTextDelegate = true;
	const char* text = CCString::createWithFormat("%i", m_copyColorID)->getCString();
	if (m_copyColorID >= 1000)
		text = "0";
	m_copyColorInput->setString(text);
	if (m_copyColorID > 999)
		m_copyColorInput->updateLabel(GJSpecialColorSelect::textForColorIdx(m_copyColorID));
	m_disableTextDelegate = false;
}

// 0x40b0c0 (tag 1 = previous; 1..999)
void SetupPulsePopup::onUpdateCustomColor(CCObject* sender) {
	if (m_targetID > 999)
		m_targetID = 0;
	int id = static_cast<CCNode*>(sender)->getTag() == 1 ? m_targetID - 1 : m_targetID + 1;
	m_targetID = MIN(MAX(id, 1), 999);
	updateTargetID();
	updateEditorLabel();
	updateTextInputLabel();
}

// 0x40b520 (tag 1 = previous; 0..999)
void SetupPulsePopup::onUpdateCopyColor(CCObject* sender) {
	if (m_copyColorID > 999)
		m_copyColorID = 0;
	int id = static_cast<CCNode*>(sender)->getTag() == 1 ? m_copyColorID - 1 : m_copyColorID + 1;
	m_copyColorID = MIN(MAX(id, 0), 999);
	updateCopyColor();
	updateCopyColorTextInputLabel();
}

// 0x408730 (the select popup is tagged 6: target ID)
void SetupPulsePopup::onSelectSpecialTargetID(CCObject* sender) {
	GJSpecialColorSelect* select = GJSpecialColorSelect::create(m_targetID, this);
	select->setTag(6);
	select->show();
}

// 0x408790 (the select popup is tagged 7: copy color)
void SetupPulsePopup::onSelectSpecialColor(CCObject* sender) {
	GJSpecialColorSelect* select = GJSpecialColorSelect::create(m_copyColorID, this);
	select->setTag(7);
	select->show();
}

// 0x40ace0 (only special channels are taken)
void SetupPulsePopup::colorSelectClosed(GJSpecialColorSelect* select, int colorID) {
	if (colorID <= 999)
		return;
	if (select->getTag() == 7) {
		m_copyColorID = colorID;
		m_disableTextDelegate = true;
		m_copyColorInput->setString("0");
		m_copyColorInput->updateLabel(GJSpecialColorSelect::textForColorIdx(colorID));
		updateCopyColor();
		m_disableTextDelegate = false;
	}
	else if (select->getTag() == 6) {
		m_targetID = colorID;
		m_disableTextDelegate = true;
		m_targetIDInput->setString("0");
		m_targetIDInput->updateLabel(GJSpecialColorSelect::textForColorIdx(colorID));
		updateTargetID();
		updateEditorLabel();
		m_disableTextDelegate = false;
	}
}

// 0x40a870 (tag 4 = target ID, 5 = copy color, 8 / 9 / 10 = fade in / hold / fade out)
void SetupPulsePopup::textChanged(CCTextInputNode* input) {
	if (m_disableTextDelegate)
		return;
	switch (input->getTag()) {
	case 4:
		m_targetID = atoi(input->getString().c_str());
		m_targetID = MIN(MAX(m_targetID, 1), 999);
		updateTargetID();
		updateEditorLabel();
		break;
	case 5:
		m_copyColorID = atoi(input->getString().c_str());
		m_copyColorID = MIN(MAX(m_copyColorID, 0), 999);
		updateCopyColor();
		break;
	case 8: {
		m_fadeInTime = strtod(input->getString().c_str(), NULL);
		m_fadeInTime = m_fadeInTime > 0 ? m_fadeInTime : 0.f;
		updateFadeInTime();
		float sliderValue = m_fadeInTime / 10.f;
		m_fadeInSlider->setValue(sliderValue < 1.f ? MAX(sliderValue, 0.f) : 1.f);
		break;
	}
	case 9: {
		m_holdTime = strtod(input->getString().c_str(), NULL);
		m_holdTime = m_holdTime > 0 ? m_holdTime : 0.f;
		updateHoldTime();
		float sliderValue = m_holdTime / 10.f;
		m_holdSlider->setValue(sliderValue < 1.f ? MAX(sliderValue, 0.f) : 1.f);
		break;
	}
	case 10: {
		m_fadeOutTime = strtod(input->getString().c_str(), NULL);
		m_fadeOutTime = m_fadeOutTime > 0 ? m_fadeOutTime : 0.f;
		updateFadeOutTime();
		float sliderValue = m_fadeOutTime / 10.f;
		m_fadeOutSlider->setValue(sliderValue < 1.f ? MAX(sliderValue, 0.f) : 1.f);
		break;
	}
	}
}

// 0x4085d0
void SetupPulsePopup::textInputOpened(CCTextInputNode* input) {
}

// 0x4085f0
void SetupPulsePopup::textInputClosed(CCTextInputNode* input) {
	textChanged(input);
}

// 0x4086b0
void SetupPulsePopup::textInputShouldOffset(CCTextInputNode* input, float offset) {
	m_internalLayer->stopAllActions();
	m_internalLayer->runAction(CCMoveTo::create(0.2f, CCPoint(0, offset)));
}

// 0x408620
void SetupPulsePopup::textInputReturn(CCTextInputNode* input) {
	m_internalLayer->stopAllActions();
	m_internalLayer->runAction(CCMoveTo::create(0.2f, CCPoint(0, 0)));
}

// 0x409cc0
void SetupPulsePopup::closeColorSelect(CCObject* sender) {
	m_targetIDInput->setDelegate(NULL);
	m_targetIDInput->onClickTrackNode(false);
	m_copyColorInput->setDelegate(NULL);
	m_copyColorInput->onClickTrackNode(false);
	m_fadeInInput->setDelegate(NULL);
	m_fadeInInput->onClickTrackNode(false);
	m_holdInput->setDelegate(NULL);
	m_holdInput->onClickTrackNode(false);
	m_fadeOutInput->setDelegate(NULL);
	m_fadeOutInput->onClickTrackNode(false);

	if (!m_hsvWidget->getIsMixed()) {
		m_hsvValue = m_hsvWidget->getHSVVal();
		updateHSVValue();
	}

	CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(false);
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

// 0x409ea0
void SetupPulsePopup::keyBackClicked() {
	closeColorSelect(NULL);
}
