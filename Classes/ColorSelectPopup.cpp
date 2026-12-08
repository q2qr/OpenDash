#include "ColorSelectPopup.h"
#include "ButtonSprite.h"
#include "GameManager.h"
#include "Slider.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"

USING_NS_CC;
USING_NS_CC_EXT;

// getDelegate/setDelegate/getDuration/getCustom/getCustom2: CC_SYNTHESIZE in the header

// inlined in create (0x2878d0)
ColorSelectPopup::ColorSelectPopup() {
	m_colorPicker = nullptr;
	m_unk1c4 = false;
	m_durLabel = nullptr;
	m_durSlider = nullptr;
	m_targetObject = nullptr;
	m_currentColorSprite = nullptr;
	m_originalColorSprite = nullptr;
	m_delegate = nullptr;
	m_duration = 0.0f;
	m_custom = 0;
	m_custom2 = 0;
}

// 0x2861c0
ColorSelectPopup::~ColorSelectPopup() {
	removeAllChildrenWithCleanup(true);
	CC_SAFE_RELEASE(m_targetObject);
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio();
}

// 0x287ae0
ColorSelectPopup* ColorSelectPopup::create(GameObject* obj) {
	return create(obj, 0, 0, 0);
}

// 0x287aa0
ColorSelectPopup* ColorSelectPopup::create(int tag, int custom, int custom2) {
	return create(nullptr, tag, custom, custom2);
}

// 0x2878d0
ColorSelectPopup* ColorSelectPopup::create(GameObject* obj, int tag, int custom, int custom2) {
	ColorSelectPopup* pRet = new ColorSelectPopup();
	if (pRet->init(obj, tag, custom, custom2)) {
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

// 0x2868c0
bool ColorSelectPopup::init(GameObject* obj, int tag, int custom, int custom2) {
	if (!CCLayerColor::initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	if (obj) {
		m_targetObject = obj;
		obj->retain();
	} else {
		m_custom = custom;
		m_custom2 = custom2;
		setTag(tag);
	}

	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio();
	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("square02_001.png", CCRect(0.0f, 0.0f, 80.0f, 80.0f));
	bg->setOpacity(m_targetObject ? 150 : 255);
	bg->setContentSize(CCSize(300.0f, 300.0f));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	m_colorPicker = CCControlColourPicker::create();
	m_colorPicker->setDelegate(this);
	addChild(m_colorPicker);
	m_colorPicker->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + (m_targetObject ? 30.0f : 0.0f)));

	CCLabelBMFont* title = CCLabelBMFont::create("Select Color", "goldFont.fnt");
	addChild(title);
	title->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 130.0f));

	CCMenuItemSpriteExtra* okBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("OK"), nullptr, this, menu_selector(ColorSelectPopup::closeColorSelect));
	m_buttonMenu = CCMenu::create(okBtn, nullptr);
	m_internalLayer->addChild(m_buttonMenu, 10);
	m_buttonMenu->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 130.0f));
	m_controlTouchID = -1;

	if (m_targetObject) {
		m_durLabel = CCLabelBMFont::create(" ", "goldFont.fnt");
		addChild(m_durLabel);
		m_durLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 71.0f));

		m_durSlider = Slider::create(this, menu_selector(ColorSelectPopup::sliderChanged));
		m_durSlider->setBarVisibility(false);
		addChild(m_durSlider);
		m_durSlider->setPosition(m_durLabel->getPosition() + ccp(0.0f, -25.0f));

		selectColor(m_targetObject->getTintColor());
		m_duration = m_targetObject->getTintDuration();
		updateDurLabel();
		m_durSlider->setValue(m_duration / 10.0f);
	}

	ButtonSprite* copySpr = ButtonSprite::create("Copy", 40, 0, 0.6f, true, "goldFont.fnt", "GJ_button_04.png", 30.0f);
	ButtonSprite* pasteSpr = ButtonSprite::create("Paste", 40, 0, 0.6f, true, "goldFont.fnt", "GJ_button_04.png", 30.0f);

	CCMenuItemSpriteExtra* copyBtn = CCMenuItemSpriteExtra::create(copySpr, nullptr, this, menu_selector(ColorSelectPopup::onCopy));
	m_buttonMenu->addChild(copyBtn);
	CCMenuItemSpriteExtra* pasteBtn = CCMenuItemSpriteExtra::create(pasteSpr, nullptr, this, menu_selector(ColorSelectPopup::onPaste));
	m_buttonMenu->addChild(pasteBtn);

	float top = CCDirector::sharedDirector()->getScreenTop();
	float right = CCDirector::sharedDirector()->getScreenRight();
	copyBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(right - 50.0f, top - 30.0f)));
	pasteBtn->setPosition(copyBtn->getPosition() + ccp(0.0f, -40.0f));

	CCPoint touchPos = ccp(winSize.width * 0.5f + 64.0f, winSize.height * 0.5f - 130.0f);
	CCPoint leftPos = ccp(CCDirector::sharedDirector()->getScreenLeft() + 30.0f, winSize.height * 0.5f - 90.0f);

	if (m_targetObject)
		createToggleButton("Touch\nTriggered", menu_selector(ColorSelectPopup::onTouchTriggered), !m_targetObject->getTouchTriggered(), m_buttonMenu, touchPos);
	m_playerColor1Toggle = createToggleButton("Player\nColor 1", menu_selector(ColorSelectPopup::onPlayerColor1),
		m_targetObject ? !m_targetObject->getCopyPlayerColor1() : m_custom != 1, m_buttonMenu, leftPos);
	m_playerColor2Toggle = createToggleButton("Player\nColor 2", menu_selector(ColorSelectPopup::onPlayerColor2),
		m_targetObject ? !m_targetObject->getCopyPlayerColor2() : m_custom != 2, m_buttonMenu, leftPos + ccp(0.0f, -40.0f));

	bool useBlending;
	if (m_targetObject) {
		int key = m_targetObject->getObjectKey();
		if (key == 29) {
			createToggleButton("Tint\nGround", menu_selector(ColorSelectPopup::onTintGround), !m_targetObject->getTintGround(), m_buttonMenu, ccp(winSize.width * 0.5f - 100.0f, winSize.height * 0.5f - 130.0f));
			useBlending = false;
		} else {
			// 1.93: the colour 1-4 / 3DL triggers too
			useBlending = key == 717 || key == 221 || key == 743 || key == 718 || key == 744;
		}
	} else {
		// level colours: tags 4..8 are colour 1-4 and 3DL
		useBlending = (unsigned int)(tag - 4) <= 4;
	}
	if (useBlending)
		createToggleButton("Use Blending", menu_selector(ColorSelectPopup::onToggleTintMode),
			m_targetObject ? !m_targetObject->getCustomColorBlend() : m_custom2 != 1, m_buttonMenu, leftPos + ccp(0.0f, 40.0f));

	// 1.93: current / original colour preview in the top left corner
	m_currentColorSprite = CCSprite::createWithSpriteFrameName("whiteSquare60_001.png");
	m_currentColorSprite->setScale(1.0f);
	m_internalLayer->addChild(m_currentColorSprite, 5);
	m_currentColorSprite->setPosition(ccp(CCDirector::sharedDirector()->getScreenLeft() + 30.0f, CCDirector::sharedDirector()->getScreenTop() - 30.0f));

	m_originalColorSprite = CCSprite::createWithSpriteFrameName("whiteSquare60_001.png");
	m_originalColorSprite->setScale(1.0f);
	m_internalLayer->addChild(m_originalColorSprite, 5);
	m_originalColorSprite->setPosition(m_currentColorSprite->getPosition() + ccp(0.0f, -30.0f));

	return true;
}

// 0x287b60
void ColorSelectPopup::show() {
	m_originalColor = getColorValue();
	colorValueChanged(m_originalColor);
	CCNode* parent = m_targetScene;
	if (!parent)
		parent = CCDirector::sharedDirector()->getRunningScene();
	if (m_zOrderPriority == 0)
		m_zOrderPriority = 105;
	parent->addChild(this, m_zOrderPriority);
}

// 0x287c30 (the colour argument is not read)
void ColorSelectPopup::colorValueChanged(ccColor3B color) {
	if (!m_currentColorSprite)
		return;
	m_currentColorSprite->setColor(getColorValue());
	m_originalColorSprite->setColor(m_originalColor);
}

// 0x2864b0
CCMenuItemToggler* ColorSelectPopup::createToggleButton(std::string label, SEL_MenuHandler selector, bool toggled, CCMenu* menu, CCPoint pos) {
	CCSprite* onSpr = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
	CCSprite* offSpr = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");
	onSpr->setScale(0.8f);
	offSpr->setScale(0.8f);

	CCMenuItemToggler* toggler = CCMenuItemToggler::create(onSpr, offSpr, this, selector);
	toggler->toggle(toggled);
	menu->addChild(toggler);
	toggler->setPosition(menu->convertToNodeSpace(pos));
	toggler->setSizeMult(1.5f);

	CCLabelBMFont* text = CCLabelBMFont::create(label.c_str(), "bigFont.fnt");
	addChild(text);
	text->setAnchorPoint(ccp(0.0f, 0.5f));
	text->setPosition(pos + ccp(onSpr->getContentSize().width * 0.5f * 0.8f + 6.0f, 0.0f));

	if (text->getContentSize().width > 110.0f)
		text->setScale(110.0f / text->getContentSize().width);
	text->setScale(MIN(text->getScale(), 0.5f));
	text->setScale(0.35f);

	return toggler;
}

// 0x286750
void ColorSelectPopup::updateDurLabel() {
	m_durLabel->setString(CCString::createWithFormat("FadeTime: %.01f", m_duration)->getCString());
}

// 0x2867d0
void ColorSelectPopup::sliderChanged(CCObject* sender) {
	m_duration = static_cast<SliderThumb*>(sender)->getValue() * 10.0f;
	updateDurLabel();
}

// 0x286830
void ColorSelectPopup::selectColor(ccColor3B color) {
	m_colorPicker->setColorValue(color);
}

// 0x287b20
ccColor3B ColorSelectPopup::getColorValue() {
	return m_colorPicker->getColorValue();
}

// 0x287de0
void ColorSelectPopup::onCopy(CCObject* sender) {
	GameManager::sharedState()->setStoredColor(getColorValue());
}

// 0x286860
void ColorSelectPopup::onPaste(CCObject* sender) {
	selectColor(GameManager::sharedState()->getStoredColor());
}

// 0x286130
void ColorSelectPopup::onTouchTriggered(CCObject* sender) {
	m_targetObject->setTouchTriggered(!m_targetObject->getTouchTriggered());
}

// 0x286170
void ColorSelectPopup::onTintGround(CCObject* sender) {
	m_targetObject->setTintGround(!m_targetObject->getTintGround());
}

// 0x2862f0
void ColorSelectPopup::onToggleTintMode(CCObject* sender) {
	if (m_targetObject)
		m_targetObject->setCustomColorBlend(!m_targetObject->getCustomColorBlend());
	else
		m_custom2 = m_custom2 != 1 ? 1 : 0;
}

// 0x286400
void ColorSelectPopup::onPlayerColor1(CCObject* sender) {
	m_playerColor2Toggle->toggle(true);
	if (m_targetObject) {
		m_targetObject->setCopyPlayerColor1(!m_targetObject->getCopyPlayerColor1());
		m_targetObject->setCopyPlayerColor2(false);
	} else {
		m_custom = m_custom != 1 ? 1 : 0;
	}
}

// 0x286350
void ColorSelectPopup::onPlayerColor2(CCObject* sender) {
	m_playerColor1Toggle->toggle(true);
	if (m_targetObject) {
		m_targetObject->setCopyPlayerColor2(!m_targetObject->getCopyPlayerColor2());
		m_targetObject->setCopyPlayerColor1(false);
	} else {
		m_custom = m_custom != 2 ? 2 : 0;
	}
}

// 0x287cc0
void ColorSelectPopup::closeColorSelect(CCObject* sender) {
	CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(false);
	setKeypadEnabled(false);
	if (m_targetObject) {
		m_targetObject->setTintColor(getColorValue());
		m_targetObject->setTintDuration(m_duration);
	}
	if (m_delegate)
		m_delegate->colorSelectClosed(this);
	removeFromParentAndCleanup(true);
}
// 0x287db0
void ColorSelectPopup::keyBackClicked() {
	closeColorSelect(nullptr);
}
