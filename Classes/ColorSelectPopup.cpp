#include "ColorSelectPopup.h"
#include "EffectGameObject.h"
#include "ColorAction.h"
#include "ConfigureHSVWidget.h"
#include "ButtonSprite.h"
#include "GameManager.h"
#include "Slider.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "InfoAlertButton.h" // TODO(InfoAlertButton::create): needed here (social group, 2.011 class)

USING_NS_CC;
USING_NS_CC_EXT;

// getDelegate/setDelegate/getDuration/getCustom/getCustom2/getTargetOpacity/getAction: CC_SYNTHESIZE in the header

// inlined into ColorSelectPopup::create @0x326830 (0x1f0..0x1f8, 0x204, 0x23c, 0x250..0x258 are left to init)
ColorSelectPopup::ColorSelectPopup() {
	m_colorPicker = NULL;
	m_unk1d8 = false;
	m_opacityLabel = NULL;
	m_durSlider = NULL;
	m_opacitySlider = NULL;
	m_targetObject = NULL;
	m_targetObjects = NULL;
	m_currentColorSprite = NULL;
	m_hsvValue = ccHSVValueDefault;
	m_originalColorSprite = NULL;
	m_delegate = NULL;
	m_duration = 0.0f;
	m_custom = 0;
	m_custom2 = 0;
	m_targetOpacity = 1.0f;
	m_colorAction = NULL;
	m_customColorInput = NULL;
	m_disableTextDelegate = false;
	m_touchTriggered = false;
	m_isBGTrigger = false;
	m_tintGround = false;
	m_showOpacity = false;
	m_isColorTrigger = false;
	m_targetColorID = 0;
	m_ignoreColorChange = false;
	m_copyColorIdx = 0;
	m_copyOpacity = false;
	m_durInput = NULL;
	m_touchTriggerToggle = NULL;
	m_spawnTriggerToggle = NULL;
	m_spawnedByTrigger = false;
	m_copyColor = false;
}

// 0x321780
ColorSelectPopup::~ColorSelectPopup() {
	removeAllChildrenWithCleanup(true);
	CC_SAFE_RELEASE(m_targetObject);
	CC_SAFE_RELEASE(m_targetObjects);
	CC_SAFE_RELEASE(m_colorAction);
	CC_SAFE_RELEASE(m_colorNodes);
	CC_SAFE_RELEASE(m_copyColorNodes);
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
}

// 0x326830
ColorSelectPopup* ColorSelectPopup::create(EffectGameObject* target, CCArray* targets, ColorAction* action) {
	ColorSelectPopup* pRet = new ColorSelectPopup();
	if (pRet && pRet->init(target, targets, action)) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

// 0x326b50
ColorSelectPopup* ColorSelectPopup::create(EffectGameObject* target, CCArray* targets) {
	return create(target, targets, NULL);
}

// 0x326b10
ColorSelectPopup* ColorSelectPopup::create(ColorAction* action) {
	return create(NULL, NULL, action);
}

// 0x323e70
bool ColorSelectPopup::init(EffectGameObject* target, CCArray* targets, ColorAction* action) {
	if (!CCLayerColor::initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	if (target) {
		m_targetObject = target;
		target->retain();
	}
	else if (targets) {
		m_targetObjects = targets;
		targets->retain();
	}
	else if (action) {
		m_colorAction = action;
		action->retain();
	}

	m_colorNodes = CCArray::create();
	m_colorNodes->retain();
	m_copyColorNodes = CCArray::create();
	m_copyColorNodes->retain();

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

	bool isTrigger = true;
	if (!m_targetObject)
		isTrigger = m_targetObjects != NULL;

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setContentSize(CCSize(450, 300));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f));

	m_colorPicker = CCControlColourPicker::create();
	m_colorPicker->setDelegate(this);
	m_internalLayer->addChild(m_colorPicker, 10);
	m_colorPicker->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + (isTrigger ? 36.f : 20.f)));
	m_colorNodes->addObject(m_colorPicker);

	CCLabelBMFont* title = CCLabelBMFont::create("Select Color", "goldFont.fnt");
	title->setScale(0.9f);
	m_internalLayer->addChild(title);
	title->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 135.f));

	CCMenuItemSpriteExtra* okBtn = CCMenuItemSpriteExtra::create(
		ButtonSprite::create("OK", 40, 0, 0.8f, true, "goldFont.fnt", "GJ_button_01.png", 30.f),
		NULL, this, menu_selector(ColorSelectPopup::closeColorSelect));
	m_buttonMenu = CCMenu::create(okBtn, NULL);
	m_internalLayer->addChild(m_buttonMenu, 10);
	m_buttonMenu->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f - 128.f));
	m_controlTouchID = -1;

	if (isTrigger) {
		CCPoint durPos(winSize.width * 0.5f + (m_isColorTrigger ? -10.f : 0.f), winSize.height * 0.5f - 68.f);

		CCLabelBMFont* durText = CCLabelBMFont::create("Fade Time: ", "goldFont.fnt");
		durText->setScale(0.7f);
		durText->setPosition(durPos);
		durText->setAnchorPoint(CCPoint(1.f, 0.5f));
		m_internalLayer->addChild(durText);

		CCScale9Sprite* durBG = CCScale9Sprite::create("square02_small.png", CCRect(0, 0, 40, 40));
		durBG->setOpacity(100);
		durBG->setContentSize(CCSize(70, 30));
		m_internalLayer->addChild(durBG, -1);
		durBG->setPosition(durPos + CCPoint(45, 0));

		m_durInput = CCTextInputNode::create(50, 40, m_duration == -99999.f ? "Mixed" : "Num", "Thonburi", 24, "bigFont.fnt");
		m_internalLayer->addChild(m_durInput, 20);
		m_durInput->setPosition(durBG->getPosition());
		m_durInput->setMaxLabelScale(0.6f);
		m_durInput->setMaxLabelWidth(200.f);
		m_durInput->getTextField()->setVisible(false);
		m_durInput->setCharLimit(5);
		m_durInput->setAllowedChars("0123456789.");
		m_durInput->setLabelPlaceholderColor(ccc3(120, 170, 240));
		m_durInput->setLabelPlaceholderScale(0.5f);
		m_durInput->setDelegate(this);
		m_durInput->setTag(5);
		m_durInput->setClearAtZero(true);

		m_durSlider = Slider::create(this, menu_selector(ColorSelectPopup::sliderChanged), 0.8f);
		m_durSlider->setBarVisibility(false);
		m_internalLayer->addChild(m_durSlider);
		m_durSlider->setPosition(durPos + CCPoint(0, -28));
		float value = m_duration / 10.f;
		m_durSlider->setValue(value < 1.f ? MAX(value, 0.f) : 1.f);
		m_durSlider->getThumb()->setTag(1);
		updateDurLabel();
	}

	selectColor(m_color);

	if (m_showOpacity) {
		m_opacityLabel = CCLabelBMFont::create(" ", "goldFont.fnt");
		m_internalLayer->addChild(m_opacityLabel);
		m_opacityLabel->setScale(0.65f);
		m_opacityLabel->setPosition(CCPoint(winSize.width * 0.5f + 150.f, winSize.height * 0.5f - 15.f));

		m_opacitySlider = Slider::create(this, menu_selector(ColorSelectPopup::sliderChanged), 0.55f);
		m_opacitySlider->setBarVisibility(false);
		m_internalLayer->addChild(m_opacitySlider);
		m_opacitySlider->setPosition(m_opacityLabel->getPosition() + CCPoint(0, -20));
		m_opacitySlider->getThumb()->setTag(2);
		updateOpacityLabel();
		m_opacitySlider->setValue(m_targetOpacity);
	}

	ButtonSprite* copySpr = ButtonSprite::create("Copy", 40, 0, 0.6f, true, "goldFont.fnt", "GJ_button_04.png", 30.f);
	ButtonSprite* pasteSpr = ButtonSprite::create("Paste", 40, 0, 0.6f, true, "goldFont.fnt", "GJ_button_04.png", 30.f);
	CCMenuItemSpriteExtra* copyBtn = CCMenuItemSpriteExtra::create(copySpr, NULL, this, menu_selector(ColorSelectPopup::onCopy));
	m_buttonMenu->addChild(copyBtn);
	CCMenuItemSpriteExtra* pasteBtn = CCMenuItemSpriteExtra::create(pasteSpr, NULL, this, menu_selector(ColorSelectPopup::onPaste));
	m_buttonMenu->addChild(pasteBtn);
	copyBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f + 190.f, winSize.height * 0.5f + 130.f)));
	pasteBtn->setPosition(copyBtn->getPosition() + CCPoint(0, -40));
	m_colorNodes->addObject(copyBtn);
	m_colorNodes->addObject(pasteBtn);

	CCPoint triggerPos(winSize.width * 0.5f + 64.f, winSize.height * 0.5f - 130.f);
	CCPoint colorPos(winSize.width * 0.5f - 205.f, winSize.height * 0.5f - 90.f);

	if (isTrigger) {
		m_touchTriggerToggle = createToggleButton("Touch\nTrigger", menu_selector(ColorSelectPopup::onTouchTriggered), !m_touchTriggered, m_buttonMenu, triggerPos);
		m_spawnTriggerToggle = createToggleButton("Spawn\nTrigger", menu_selector(ColorSelectPopup::onSpawnedByTrigger), !m_spawnedByTrigger, m_buttonMenu, triggerPos + CCPoint(90, 0));
	}

	m_playerColor1Toggle = createToggleButton("Player\nColor 1", menu_selector(ColorSelectPopup::onPlayerColor1), m_custom != 1, m_buttonMenu, colorPos + CCPoint(0, -40));
	m_playerColor2Toggle = createToggleButton("Player\nColor 2", menu_selector(ColorSelectPopup::onPlayerColor2), m_custom != 2, m_buttonMenu, CCPoint(winSize.width * 0.5f - 108.f, winSize.height * 0.5f - 130.f));

	if (m_isBGTrigger)
		createToggleButton("Tint\nGround", menu_selector(ColorSelectPopup::onTintGround), !m_tintGround, m_buttonMenu, triggerPos + CCPoint(90, 40));

	if (m_showOpacity)
		createToggleButton("Blending", menu_selector(ColorSelectPopup::onToggleTintMode), m_custom2 != 1, m_buttonMenu, colorPos);
	createToggleButton("Copy Color", menu_selector(ColorSelectPopup::onToggleHSVMode), m_copyColorIdx == 0, m_buttonMenu, colorPos + CCPoint(0, m_showOpacity ? 40.f : 0.f));

	CCPoint copyOpacityPos(winSize.width * 0.5f + 110.f, winSize.height * 0.5f + 18.f);
	CCSprite* onSpr = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
	CCSprite* offSpr = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");
	onSpr->setScale(0.7f);
	offSpr->setScale(0.7f);
	CCMenuItemToggler* copyOpacityToggle = CCMenuItemToggler::create(onSpr, offSpr, this, menu_selector(ColorSelectPopup::onCopyOpacity));
	copyOpacityToggle->toggle(!m_copyOpacity);
	m_buttonMenu->addChild(copyOpacityToggle);
	copyOpacityToggle->setPosition(m_buttonMenu->convertToNodeSpace(copyOpacityPos));
	copyOpacityToggle->setSizeMult(1.5f);
	m_copyColorNodes->addObject(copyOpacityToggle);

	CCLabelBMFont* copyOpacityText = CCLabelBMFont::create("Copy Opacity", "bigFont.fnt");
	addChild(copyOpacityText);
	copyOpacityText->setAnchorPoint(CCPoint(0, 0.5f));
	copyOpacityText->setPosition(copyOpacityPos + CCPoint(onSpr->getContentSize().width * 0.5f * 0.7f + 6.f, 0));
	copyOpacityText->limitLabelWidth(110.f, 0.35f, 0);
	m_copyColorNodes->addObject(copyOpacityText);

	m_currentColorSprite = CCSprite::createWithSpriteFrameName("whiteSquare60_001.png");
	m_currentColorSprite->setScale(1.f);
	m_internalLayer->addChild(m_currentColorSprite, 5);
	m_currentColorSprite->setPosition(CCPoint(winSize.width * 0.5f - 200.f, winSize.height * 0.5f + 125.f));

	m_originalColorSprite = CCSprite::createWithSpriteFrameName("whiteSquare60_001.png");
	m_originalColorSprite->setScale(1.f);
	m_internalLayer->addChild(m_originalColorSprite, 5);
	m_originalColorSprite->setPosition(m_currentColorSprite->getPosition() + CCPoint(0, -30));

	m_colorNodes->addObject(m_currentColorSprite);
	m_colorNodes->addObject(m_originalColorSprite);

	if (m_isColorTrigger) {
		CCPoint idPos(winSize.width * 0.5f + 150.f, winSize.height * 0.5f - 90.f);

		CCLabelBMFont* idText = CCLabelBMFont::create("Color ID", "goldFont.fnt");
		idText->setScale(0.7f);
		m_internalLayer->addChild(idText);
		idText->setPosition(idPos + CCPoint(0, 30));

		CCScale9Sprite* idBG = CCScale9Sprite::create("square02b_small.png", CCRect(0, 0, 40, 40));
		idBG->setOpacity(100);
		idBG->setColor(ccc3(0, 0, 0));
		idBG->setContentSize(CCSize(50, 30));
		m_internalLayer->addChild(idBG, -1);
		idBG->setPosition(idPos);

		m_customColorInput = CCTextInputNode::create(50, 40, "Num", "Thonburi", 24, "bigFont.fnt");
		m_internalLayer->addChild(m_customColorInput, 20);
		m_customColorInput->setPosition(idPos);
		m_customColorInput->setMaxLabelScale(0.6f);
		m_customColorInput->setMaxLabelWidth(200.f);
		m_customColorInput->getTextField()->setVisible(false);
		m_customColorInput->setCharLimit(3);
		m_customColorInput->setAllowedChars("0123456789");
		m_customColorInput->setLabelPlaceholderColor(ccc3(120, 170, 240));
		m_customColorInput->setLabelPlaceholderScale(0.5f);
		m_customColorInput->setDelegate(this);
		m_customColorInput->setTag(3);
		m_customColorInput->setClearAtZero(true);

		CCPoint idMenuPos = m_buttonMenu->convertToNodeSpace(idPos);

		CCSprite* prevSpr = CCSprite::createWithSpriteFrameName("edit_leftBtn_001.png");
		prevSpr->setScale(1.1f);
		CCMenuItemSpriteExtra* prevBtn = CCMenuItemSpriteExtra::create(prevSpr, NULL, this, menu_selector(ColorSelectPopup::onUpdateCustomColor));
		m_buttonMenu->addChild(prevBtn);
		prevBtn->setTag(2);
		prevBtn->setPosition(idMenuPos + CCPoint(-50, 0));
		prevBtn->setSizeMult(2.f);

		CCSprite* nextSpr = CCSprite::createWithSpriteFrameName("edit_rightBtn_001.png");
		nextSpr->setScale(1.1f);
		CCMenuItemSpriteExtra* nextBtn = CCMenuItemSpriteExtra::create(nextSpr, NULL, this, menu_selector(ColorSelectPopup::onUpdateCustomColor));
		m_buttonMenu->addChild(nextBtn);
		nextBtn->setTag(1);
		nextBtn->setPosition(idMenuPos + CCPoint(50, 0));
		nextBtn->setSizeMult(2.f);

		updateTextInputLabel();
	}

	m_hsvWidget = ConfigureHSVWidget::create(m_hsvValue, false);
	addChild(m_hsvWidget);
	m_hsvWidget->setPosition(CCPoint(winSize.width * 0.5f - 75.f, winSize.height * 0.5f + 45.f));
	m_hsvWidget->setScale(0.85f);
	m_copyColorNodes->addObject(m_hsvWidget);

	CCPoint channelPos(winSize.width * 0.5f + 150.f, winSize.height * 0.5f + 90.f);

	CCLabelBMFont* channelText = CCLabelBMFont::create("Channel ID", "goldFont.fnt");
	addChild(channelText);
	channelText->setScale(0.7f);
	channelText->setPosition(channelPos);
	m_copyColorNodes->addObject(channelText);

	CCPoint channelInputPos = channelPos + CCPoint(0, -30);

	CCScale9Sprite* channelBG = CCScale9Sprite::create("square02b_small.png", CCRect(0, 0, 40, 40));
	channelBG->setOpacity(100);
	channelBG->setColor(ccc3(0, 0, 0));
	channelBG->setContentSize(CCSize(50, 30));
	m_internalLayer->addChild(channelBG, -1);
	channelBG->setPosition(channelInputPos);
	m_copyColorNodes->addObject(channelBG);

	m_copyColorInput = CCTextInputNode::create(50, 40, "Num", "Thonburi", 24, "bigFont.fnt");
	m_internalLayer->addChild(m_copyColorInput, 20);
	m_copyColorInput->setPosition(channelInputPos);
	m_copyColorInput->setMaxLabelScale(0.6f);
	m_copyColorInput->setMaxLabelWidth(200.f);
	m_copyColorInput->getTextField()->setVisible(false);
	m_copyColorInput->setCharLimit(3);
	m_copyColorInput->setAllowedChars("0123456789");
	m_copyColorInput->setLabelPlaceholderColor(ccc3(120, 170, 240));
	m_copyColorInput->setLabelPlaceholderScale(0.5f);
	m_copyColorInput->setDelegate(this);
	m_copyColorInput->setTag(4);
	m_copyColorInput->setClearAtZero(true);
	m_copyColorNodes->addObject(m_copyColorInput);

	CCPoint channelMenuPos = m_buttonMenu->convertToNodeSpace(channelInputPos);

	CCSprite* prevSpr = CCSprite::createWithSpriteFrameName("edit_leftBtn_001.png");
	prevSpr->setScale(1.1f);
	CCMenuItemSpriteExtra* prevBtn = CCMenuItemSpriteExtra::create(prevSpr, NULL, this, menu_selector(ColorSelectPopup::onUpdateCopyColor));
	m_buttonMenu->addChild(prevBtn);
	prevBtn->setTag(1);
	prevBtn->setPosition(channelMenuPos + CCPoint(-50, 0));
	prevBtn->setSizeMult(2.f);
	m_copyColorNodes->addObject(prevBtn);

	CCSprite* nextSpr = CCSprite::createWithSpriteFrameName("edit_rightBtn_001.png");
	nextSpr->setScale(1.1f);
	CCMenuItemSpriteExtra* nextBtn = CCMenuItemSpriteExtra::create(nextSpr, NULL, this, menu_selector(ColorSelectPopup::onUpdateCopyColor));
	m_buttonMenu->addChild(nextBtn);
	nextBtn->setTag(2);
	nextBtn->setPosition(channelMenuPos + CCPoint(50, 0));
	nextBtn->setSizeMult(2.f);
	m_copyColorNodes->addObject(nextBtn);

	CCMenuItemSpriteExtra* specialBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_plus2Btn_001.png"), NULL, this, menu_selector(ColorSelectPopup::onSelectSpecialColor));
	m_buttonMenu->addChild(specialBtn);
	specialBtn->setPosition(m_buttonMenu->convertToNodeSpace(channelPos + CCPoint(50, 25)));
	m_copyColorNodes->addObject(specialBtn);

	InfoAlertButton* infoBtn = InfoAlertButton::create("Color Effect help",
		"<cg>Change attributes of the color channel</c>\n<cy>Copy color inherits the color from another channel.</c>\n<cl>Color ID changes the target channel this trigger controls.</c>", 1.f);
	m_buttonMenu->addChild(infoBtn);
	infoBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f - 100.f, winSize.height * 0.5f + 150.f - 18.f)));

	updateHSVMode();
	updateCopyColorTextInputLabel();
	m_disableTextDelegate = false;
	m_ignoreColorChange = false;
	return true;
}

// 0x321db0 (several triggers: values that differ become "mixed")
void ColorSelectPopup::determineStartValues() {
	if (m_targetObject) {
		m_touchTriggered = m_targetObject->getTouchTriggered();
		m_spawnedByTrigger = m_targetObject->getSpawnedByTrigger();
		if (m_targetObject->getCopyPlayerColor1())
			m_custom = 1;
		else
			m_custom = m_targetObject->getCopyPlayerColor2() ? 2 : 0;
		m_custom2 = m_targetObject->getCustomColorBlend();
		m_isBGTrigger = m_targetObject->getObjectKey() == 29;
		m_tintGround = m_targetObject->getTintGround();
		m_showOpacity = m_targetObject->getObjectKey() == 744 || m_targetObject->getObjectKey() == 899 || m_targetObject->getObjectKey() == 915;
		m_isColorTrigger = m_targetObject->getObjectKey() == 899;
		m_duration = m_targetObject->getEffectDuration();
		m_color = m_targetObject->getTintColor();
		m_targetColorID = m_targetObject->getCustomColorIdx();
		m_targetOpacity = m_targetObject->getTargetOpacity();
		m_copyColorIdx = m_targetObject->getCopyColorIdx();
		m_copyOpacity = m_targetObject->getCopyOpacity();
		m_hsvValue = m_targetObject->getHSVValue();
	}
	else if (m_targetObjects) {
		if (m_targetObjects->count() != 0) {
			m_touchTriggered = true;
			m_hsvValue = ccHSVValueDefault;
			m_spawnedByTrigger = true;
			m_custom = -1;
			m_custom2 = 1;
			m_targetOpacity = 1.f;
			m_copyOpacity = true;
			m_isBGTrigger = true;
			m_tintGround = true;
			m_color = ccc3(255, 255, 255);
			m_targetColorID = -1;
			m_copyColorIdx = -1;

			bool firstHSV = true;
			bool hsvMixed = false;
			bool customMixed = false;
			float duration = -1.f;
			float opacity = -1.f;
			bool firstColor = true;
			bool colorMixed = false;

			for (unsigned int i = 0; i < m_targetObjects->count(); i++) {
				EffectGameObject* obj = (EffectGameObject*)m_targetObjects->objectAtIndex(i);

				if (!obj->getTouchTriggered())
					m_touchTriggered = false;
				if (!obj->getSpawnedByTrigger())
					m_spawnedByTrigger = false;
				if (!obj->getCopyOpacity())
					m_copyOpacity = false;

				if (!customMixed) {
					if (m_custom == -1) {
						if (obj->getCopyPlayerColor1())
							m_custom = 1;
						else
							m_custom = obj->getCopyPlayerColor2() ? 2 : 0;
					}
					else if ((obj->getCopyPlayerColor1() && m_custom != 1) || (obj->getCopyPlayerColor2() && m_custom != 2)) {
						m_custom = 0;
						customMixed = true;
					}
				}

				if (obj->getObjectKey() == 29) {
					if (m_tintGround)
						m_tintGround = obj->getTintGround();
				}
				else {
					m_isBGTrigger = false;
				}

				if (m_custom2 == 1)
					m_custom2 = obj->getCustomColorBlend();

				if (!m_showOpacity)
					m_showOpacity = obj->getObjectKey() == 744 || obj->getObjectKey() == 899 || obj->getObjectKey() == 915;
				if (!m_isColorTrigger)
					m_isColorTrigger = obj->getObjectKey() == 899;

				if (duration == -1.f)
					duration = obj->getEffectDuration();
				else if (duration != obj->getEffectDuration())
					duration = -2.f;

				if (opacity == -1.f)
					opacity = obj->getTargetOpacity();
				else if (opacity != obj->getTargetOpacity())
					opacity = -2.f;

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
							// -0.001 hue = mixed for ConfigureHSVWidget
							m_hsvValue.h = -0.001f;
							m_hsvValue.s = 0;
							m_hsvValue.v = 0;
							m_hsvValue.absoluteSaturation = false;
							m_hsvValue.absoluteBrightness = false;
							hsvMixed = true;
						}
					}
				}

				if (m_targetColorID == -1)
					m_targetColorID = obj->getCustomColorIdx();
				else if (m_targetColorID != obj->getCustomColorIdx())
					m_targetColorID = 0;

				if (m_copyColorIdx == -1)
					m_copyColorIdx = obj->getCopyColorIdx();
				else if (m_copyColorIdx != obj->getCopyColorIdx())
					m_copyColorIdx = 0;
			}

			if (duration > 0)
				m_duration = duration;
			if (opacity > 0)
				m_targetOpacity = opacity;
		}
	}
	else if (m_colorAction) {
		m_touchTriggered = false;
		m_isBGTrigger = false;
		m_custom = m_colorAction->getCustom();
		m_custom2 = m_colorAction->getBlend();
		m_targetOpacity = m_colorAction->getFromOpacity(); // 2.011 reads ColorAction 0x10c directly
		int index = m_colorAction->getIndex();
		m_showOpacity = (unsigned int)(index - 1) <= 998 || (unsigned int)(index - 1002) <= 1;
		m_color = m_colorAction->getFromColor(); // 2.011 reads ColorAction 0xf4 directly
		m_duration = 0;
		m_copyColorIdx = m_colorAction->getInheritColorIndex();
		m_copyOpacity = m_colorAction->getCopyOpacity();
		m_hsvValue = m_colorAction->getHSVValue();
	}

	m_copyColor = m_copyColorIdx != 0;
}

// 0x322720
CCMenuItemToggler* ColorSelectPopup::createToggleButton(std::string label, SEL_MenuHandler selector, bool toggled, CCMenu* menu, CCPoint pos) {
	CCSprite* onSpr = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
	CCSprite* offSpr = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");
	onSpr->setScale(0.7f);
	offSpr->setScale(0.7f);

	CCMenuItemToggler* toggler = CCMenuItemToggler::create(onSpr, offSpr, this, selector);
	toggler->toggle(toggled);
	menu->addChild(toggler);
	toggler->setPosition(menu->convertToNodeSpace(pos));
	toggler->setSizeMult(1.5f);

	CCLabelBMFont* text = CCLabelBMFont::create(label.c_str(), "bigFont.fnt");
	m_internalLayer->addChild(text, 2);
	text->setAnchorPoint(CCPoint(0, 0.5f));
	text->setPosition(pos + CCPoint(onSpr->getContentSize().width * 0.5f * 0.7f + 6.f, 0));
	text->limitLabelWidth(110.f, 0.35f, 0);

	return toggler;
}

// 0x323170
void ColorSelectPopup::show() {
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

// 0x323250 (the color argument is not read)
void ColorSelectPopup::colorValueChanged(ccColor3B color) {
	if (!m_currentColorSprite)
		return;
	m_color = getColorValue();
	m_currentColorSprite->setColor(m_color);
	m_originalColorSprite->setColor(m_originalColor);
	updateColorValue();
}

// 0x322fa0
void ColorSelectPopup::updateColorValue() {
	if (m_ignoreColorChange)
		return;
	if (m_targetObject) {
		m_targetObject->setTintColor(m_color);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setTintColor(m_color);
	}
	else if (m_colorAction) {
		m_colorAction->setFromColor(m_color); // 2.011 writes ColorAction 0xf4 directly
	}
}

// 0x3230a0
void ColorSelectPopup::selectColor(ccColor3B color) {
	m_colorPicker->setColorValue(color);
}

// 0x323130
ccColor3B ColorSelectPopup::getColorValue() {
	return m_colorPicker->getColorValue();
}

// 0x323300
void ColorSelectPopup::onCopy(CCObject* sender) {
	GameManager::sharedState()->setStoredColor(getColorValue());
}

// 0x3230d0
void ColorSelectPopup::onPaste(CCObject* sender) {
	selectColor(GameManager::sharedState()->getStoredColor());
}

// 0x322960
void ColorSelectPopup::updateTouchTriggered() {
	if (m_targetObject) {
		m_targetObject->setTouchTriggered(m_touchTriggered);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setTouchTriggered(m_touchTriggered);
	}
}

// 0x322a00
void ColorSelectPopup::updateSpawnedByTrigger() {
	if (m_targetObject) {
		m_targetObject->setSpawnedByTrigger(m_spawnedByTrigger);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setSpawnedByTrigger(m_spawnedByTrigger);
	}
}

// 0x322b20
void ColorSelectPopup::onTouchTriggered(CCObject* sender) {
	m_touchTriggered = !m_touchTriggered;
	if (m_touchTriggered && m_spawnedByTrigger) {
		m_spawnedByTrigger = false;
		updateSpawnedByTrigger();
		m_spawnTriggerToggle->toggle(!m_spawnedByTrigger);
	}
	updateTouchTriggered();
}

// 0x322aa0
void ColorSelectPopup::onSpawnedByTrigger(CCObject* sender) {
	m_spawnedByTrigger = !m_spawnedByTrigger;
	if (m_spawnedByTrigger && m_touchTriggered) {
		m_touchTriggered = false;
		updateTouchTriggered();
		m_touchTriggerToggle->toggle(!m_touchTriggered);
	}
	updateSpawnedByTrigger();
}

// 0x321ac0
void ColorSelectPopup::onTintGround(CCObject* sender) {
	m_tintGround = !m_tintGround;
	if (m_targetObject) {
		m_targetObject->setTintGround(m_tintGround);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setTintGround(m_tintGround);
	}
}

// 0x3219f0
void ColorSelectPopup::onToggleTintMode(CCObject* sender) {
	m_custom2 = m_custom2 != 1;
	if (m_targetObject) {
		m_targetObject->setCustomColorBlend(m_custom2);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setCustomColorBlend(m_custom2 != 0);
	}
	else if (m_colorAction) {
		m_colorAction->setBlend(m_custom2);
	}
}

// 0x321c90
void ColorSelectPopup::onPlayerColor1(CCObject* sender) {
	m_playerColor2Toggle->toggle(true);
	m_custom = m_custom != 1;
	if (m_targetObject) {
		m_targetObject->setCopyPlayerColor1(m_custom);
		m_targetObject->setCopyPlayerColor2(false);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++) {
			EffectGameObject* obj = (EffectGameObject*)m_targetObjects->objectAtIndex(i);
			obj->setCopyPlayerColor1(m_custom == 1);
			obj->setCopyPlayerColor2(false);
		}
	}
	else if (m_colorAction) {
		m_colorAction->setCustom(m_custom);
	}
}

// 0x321b70
void ColorSelectPopup::onPlayerColor2(CCObject* sender) {
	m_playerColor1Toggle->toggle(true);
	m_custom = (m_custom != 2) * 2;
	if (m_targetObject) {
		m_targetObject->setCopyPlayerColor2(m_custom == 2);
		m_targetObject->setCopyPlayerColor1(false);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++) {
			EffectGameObject* obj = (EffectGameObject*)m_targetObjects->objectAtIndex(i);
			obj->setCopyPlayerColor2(m_custom == 2);
			obj->setCopyPlayerColor1(false);
		}
	}
	else if (m_colorAction) {
		m_colorAction->setCustom(m_custom);
	}
}

// 0x321920
void ColorSelectPopup::onCopyOpacity(CCObject* sender) {
	m_copyOpacity = !m_copyOpacity;
	if (m_targetObject) {
		m_targetObject->setCopyOpacity(m_copyOpacity);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setCopyOpacity(m_copyOpacity);
	}
	else if (m_colorAction) {
		m_colorAction->setCopyOpacity(m_copyOpacity);
	}
}

// 0x322ba0
void ColorSelectPopup::updateDuration() {
	if (m_targetObject) {
		m_targetObject->setEffectDuration(m_duration);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setEffectDuration(m_duration);
	}
}

// 0x322c40
void ColorSelectPopup::updateOpacity() {
	if (m_targetObject) {
		m_targetObject->setTargetOpacity(m_targetOpacity);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setTargetOpacity(m_targetOpacity);
	}
	else if (m_colorAction) {
		m_colorAction->setFromOpacity(m_targetOpacity); // 2.011 writes ColorAction 0x10c directly
	}
}

// 0x322cf0
void ColorSelectPopup::updateDurLabel() {
	m_disableTextDelegate = true;
	const char* text;
	if (m_duration == -99999.f)
		text = "Mixed";
	else if (m_duration - (int)m_duration != 0)
		text = CCString::createWithFormat("%.02f", m_duration)->getCString();
	else
		text = CCString::createWithFormat("%i", (int)m_duration)->getCString();
	m_durInput->setString(text);
	m_disableTextDelegate = false;
}

// 0x322e20
void ColorSelectPopup::updateOpacityLabel() {
	m_opacityLabel->setString(CCString::createWithFormat("Opacity: %.02f", m_targetOpacity)->getCString());
}

// 0x322ea0 (thumb tag 1 = duration, 2 = opacity)
void ColorSelectPopup::sliderChanged(CCObject* sender) {
	float value = static_cast<SliderThumb*>(sender)->getValue();
	if (static_cast<CCNode*>(sender)->getTag() == 1) {
		m_duration = value * 10.f;
		updateDuration();
		updateDurLabel();
	}
	else if (static_cast<CCNode*>(sender)->getTag() == 2) {
		m_targetOpacity = CCString::createWithFormat("%.02f", value)->floatValue();
		if (m_targetOpacity <= 0.02f)
			m_targetOpacity = 0;
		else if (m_targetOpacity >= 0.98f)
			m_targetOpacity = 1.f;
		updateOpacity();
		updateOpacityLabel();
	}
}

// 0x323370 (1..999)
void ColorSelectPopup::updateCustomColorIdx() {
	int idx = m_targetColorID > 0 ? m_targetColorID : 1;
	if (idx > 999)
		idx = 999;
	m_targetColorID = idx;
	if (m_targetObject) {
		m_targetObject->setCustomColorIdx(idx);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setCustomColorIdx(m_targetColorID);
	}
}

// 0x323430 (the editor label is the trigger's child tagged 999)
void ColorSelectPopup::updateEditorLabel() {
	if (m_targetObject) {
		CCLabelBMFont* label = (CCLabelBMFont*)m_targetObject->getChildByTag(999);
		if (label)
			label->setString(CCString::createWithFormat("%i", m_targetObject->getCustomColorIdx())->getCString());
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++) {
			EffectGameObject* obj = (EffectGameObject*)m_targetObjects->objectAtIndex(i);
			CCLabelBMFont* label = (CCLabelBMFont*)obj->getChildByTag(999);
			if (label)
				label->setString(CCString::createWithFormat("%i", obj->getCustomColorIdx())->getCString());
		}
	}
}

// 0x323560
void ColorSelectPopup::updateTextInputLabel() {
	m_disableTextDelegate = true;
	m_customColorInput->setString(CCString::createWithFormat("%i", m_targetColorID)->getCString());
	m_disableTextDelegate = false;
}

// 0x323630 (tag 1 = next)
void ColorSelectPopup::onUpdateCustomColor(CCObject* sender) {
	if (static_cast<CCNode*>(sender)->getTag() == 1)
		m_targetColorID++;
	else
		m_targetColorID--;
	updateCustomColorIdx();
	updateEditorLabel();
	updateTextInputLabel();
}

// 0x3236a0
void ColorSelectPopup::updateHSVMode() {
	for (unsigned int i = 0; i < m_colorNodes->count(); i++)
		((CCNode*)m_colorNodes->objectAtIndex(i))->setVisible(!m_copyColor);
	for (unsigned int i = 0; i < m_copyColorNodes->count(); i++)
		((CCNode*)m_copyColorNodes->objectAtIndex(i))->setVisible(m_copyColor);
	m_copyColorInput->setTouchEnabled(m_copyColor);
}

// 0x323770 (copying the trigger's own target channel clears the copy)
void ColorSelectPopup::updateCopyColor() {
	if (m_targetObject) {
		int idx = m_copyColorIdx;
		if (idx == m_targetObject->getTargetColorIndex())
			idx = 0;
		m_targetObject->setCopyColorIdx(idx);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++) {
			EffectGameObject* obj = (EffectGameObject*)m_targetObjects->objectAtIndex(i);
			int idx = m_copyColorIdx;
			if (idx == obj->getTargetColorIndex())
				idx = 0;
			obj->setCopyColorIdx(idx);
		}
	}
	else if (m_colorAction) {
		int idx = m_copyColorIdx;
		if (idx == m_colorAction->getIndex())
			idx = 0;
		m_colorAction->setInheritColorIndex(idx);
	}
}

// 0x323c20 (special channels show their name, see GJSpecialColorSelect)
void ColorSelectPopup::updateCopyColorTextInputLabel() {
	m_disableTextDelegate = true;
	const char* text = CCString::createWithFormat("%i", m_copyColorIdx)->getCString();
	if (m_copyColorIdx >= 1000)
		text = "0";
	m_copyColorInput->setString(text);
	if (m_copyColorIdx > 999)
		m_copyColorInput->updateLabel(GJSpecialColorSelect::textForColorIdx(m_copyColorIdx));
	m_disableTextDelegate = false;
}

// 0x323d80
void ColorSelectPopup::onToggleHSVMode(CCObject* sender) {
	m_copyColor = !m_copyColor;
	m_copyColorIdx = 0;
	updateCopyColorTextInputLabel();
	updateCopyColor();
	updateHSVMode();
}

// 0x323de0 (tag 1 = previous; 0..999)
void ColorSelectPopup::onUpdateCopyColor(CCObject* sender) {
	if (m_copyColorIdx > 999)
		m_copyColorIdx = 0;
	int idx = static_cast<CCNode*>(sender)->getTag() == 1 ? m_copyColorIdx - 1 : m_copyColorIdx + 1;
	if (idx < 0)
		idx = 0;
	if (idx > 999)
		idx = 999;
	m_copyColorIdx = idx;
	updateCopyColor();
	updateCopyColorTextInputLabel();
}

// 0x321730
void ColorSelectPopup::onSelectSpecialColor(CCObject* sender) {
	GJSpecialColorSelect::create(m_copyColorIdx, this)->show();
}

// 0x323890 (only special channels are taken)
void ColorSelectPopup::colorSelectClosed(GJSpecialColorSelect* select, int colorID) {
	if (colorID <= 999)
		return;
	m_copyColorIdx = colorID;
	m_disableTextDelegate = true;
	m_copyColorInput->setString("0");
	m_copyColorInput->updateLabel(GJSpecialColorSelect::textForColorIdx(colorID));
	updateCopyColor();
	m_disableTextDelegate = false;
}

// 0x3239f0 (tag 3 = color ID, 4 = copy color, 5 = duration)
void ColorSelectPopup::textChanged(CCTextInputNode* input) {
	if (m_disableTextDelegate)
		return;
	switch (input->getTag()) {
	case 3:
		m_targetColorID = atoi(input->getString().c_str());
		updateCustomColorIdx();
		updateEditorLabel();
		break;
	case 5: {
		float value = strtod(input->getString().c_str(), NULL);
		m_duration = CCString::createWithFormat("%.02f", value)->floatValue();
		updateDuration();
		float sliderValue = m_duration / 10.f;
		m_durSlider->setValue(sliderValue < 1.f ? MAX(sliderValue, 0.f) : 1.f);
		break;
	}
	case 4:
		m_copyColorIdx = atoi(input->getString().c_str());
		updateCopyColor();
		break;
	}
}

// 0x3215f0
void ColorSelectPopup::textInputClosed(CCTextInputNode* input) {
	textChanged(input);
}

// 0x3216b0
void ColorSelectPopup::textInputShouldOffset(CCTextInputNode* input, float offset) {
	m_internalLayer->stopAllActions();
	m_internalLayer->runAction(CCMoveTo::create(0.2f, CCPoint(0, offset)));
}

// 0x321620
void ColorSelectPopup::textInputReturn(CCTextInputNode* input) {
	m_internalLayer->stopAllActions();
	m_internalLayer->runAction(CCMoveTo::create(0.2f, CCPoint(0, 0)));
}

// 0x326b90
void ColorSelectPopup::updateHSVValue() {
	if (m_targetObject) {
		m_targetObject->setHSVValue(m_hsvValue);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setHSVValue(m_hsvValue);
	}
	else if (m_colorAction) {
		m_colorAction->setHSVValue(m_hsvValue);
	}
}

// 0x326cb0
void ColorSelectPopup::closeColorSelect(CCObject* sender) {
	if (m_customColorInput) {
		m_customColorInput->setDelegate(NULL);
		m_customColorInput->onClickTrackNode(false);
	}
	if (m_durInput) {
		m_durInput->setDelegate(NULL);
		m_durInput->onClickTrackNode(false);
	}
	m_copyColorInput->setDelegate(NULL);
	m_copyColorInput->onClickTrackNode(false);

	if (!m_hsvWidget->getIsMixed()) {
		m_hsvValue = m_hsvWidget->getHSVVal();
		updateHSVValue();
	}

	CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(false);
	setKeypadEnabled(false);
	if (m_delegate)
		m_delegate->colorSelectClosed(this);
	removeFromParentAndCleanup(true);
}

// 0x326e50
void ColorSelectPopup::keyBackClicked() {
	closeColorSelect(NULL);
}
