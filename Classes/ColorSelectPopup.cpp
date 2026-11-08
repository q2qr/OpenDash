#include "ColorSelectPopup.h"
#include "ButtonSprite.h"
#include "GameManager.h"
#include "Slider.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"

USING_NS_CC;
USING_NS_CC_EXT;

// 0x213350 getDelegate, 0x213360 setDelegate, 0x213380 getDuration: CC_SYNTHESIZE in the header

// inlined in create (0x214900)
ColorSelectPopup::ColorSelectPopup() {
	m_colorPicker = nullptr;
	m_unk1a8 = false;
	m_durLabel = nullptr;
	m_durSlider = nullptr;
	m_targetObject = nullptr;
	m_delegate = nullptr;
	m_duration = 0.0f;
}

// 0x213460
ColorSelectPopup::~ColorSelectPopup() {
	removeAllChildrenWithCleanup(true);
	CC_SAFE_RELEASE(m_targetObject);
}

// 0x214900
ColorSelectPopup* ColorSelectPopup::create(GameObject* obj) {
	ColorSelectPopup* pRet = new ColorSelectPopup();
	if (pRet->init(obj)) {
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

// 0x213b70
bool ColorSelectPopup::init(GameObject* obj) {
	if (!CCLayerColor::initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(true);
	CCDirector::sharedDirector()->getTouchDispatcher()->setTargetPrio((int)0x80000000);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("square02_001.png", CCRect(0.0f, 0.0f, 80.0f, 80.0f));
	bg->setOpacity(150);
	bg->setContentSize(CCSize(300.0f, 300.0f));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	m_colorPicker = CCControlColourPicker::create();
	addChild(m_colorPicker);
	m_colorPicker->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 30.0f));

	CCLabelBMFont* title = CCLabelBMFont::create("Select Color", "goldFont.fnt");
	addChild(title);
	title->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 130.0f));

	CCMenuItemSpriteExtra* okBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("OK"), nullptr, this, menu_selector(ColorSelectPopup::closeColorSelect));
	m_buttonMenu = CCMenu::create(okBtn, nullptr);
	m_internalLayer->addChild(m_buttonMenu, 10);
	m_buttonMenu->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 130.0f));
	m_controlTouchID = -1;

	m_durLabel = CCLabelBMFont::create(" ", "goldFont.fnt");
	addChild(m_durLabel);
	m_durLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 71.0f));

	m_durSlider = Slider::create(this, menu_selector(ColorSelectPopup::sliderChanged));
	m_durSlider->setBarVisibility(false);
	addChild(m_durSlider);
	m_durSlider->setPosition(m_durLabel->getPosition() + ccp(0.0f, -25.0f));

	m_targetObject = obj;
	obj->retain();

	selectColor(m_targetObject->getTintColor());
	m_duration = m_targetObject->getTintDuration();
	updateDurLabel();
	m_durSlider->setValue(m_duration / 10.0f);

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

	createToggleButton("Touch\nTriggered", menu_selector(ColorSelectPopup::onTouchTriggered), !m_targetObject->getTouchTriggered(), m_buttonMenu, touchPos);
	m_playerColor1Toggle = createToggleButton("Player\nColor 1", menu_selector(ColorSelectPopup::onPlayerColor1), !m_targetObject->getCopyPlayerColor1(), m_buttonMenu, leftPos);
	m_playerColor2Toggle = createToggleButton("Player\nColor 2", menu_selector(ColorSelectPopup::onPlayerColor2), !m_targetObject->getCopyPlayerColor2(), m_buttonMenu, leftPos + ccp(0.0f, -40.0f));

	if (m_targetObject->getObjectKey() == 29) {
		createToggleButton("Tint\nGround", menu_selector(ColorSelectPopup::onTintGround), !m_targetObject->getTintGround(), m_buttonMenu, ccp(winSize.width * 0.5f - 100.0f, winSize.height * 0.5f - 130.0f));
	} else if (m_targetObject->getObjectKey() == 221) {
		createToggleButton("Use Blending", menu_selector(ColorSelectPopup::onToggleTintMode), !m_targetObject->getTintObjectsUseBlend(), m_buttonMenu, leftPos + ccp(0.0f, 40.0f));
	}

	return true;
}

// 0x2135f0
void ColorSelectPopup::show() {
	CCNode* parent = m_targetScene;
	if (!parent)
		parent = CCDirector::sharedDirector()->getRunningScene();

	if (m_zOrderPriority == 0)
		m_zOrderPriority = 105;

	parent->addChild(this, m_zOrderPriority);
}

// 0x213760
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

// 0x213a00
void ColorSelectPopup::updateDurLabel() {
	m_durLabel->setString(CCString::createWithFormat("FadeTime: %.01f", m_duration)->getCString());
}

// 0x213a80
void ColorSelectPopup::sliderChanged(CCObject* sender) {
	m_duration = static_cast<SliderThumb*>(sender)->getValue() * 10.0f;
	updateDurLabel();
}

// 0x213ae0
void ColorSelectPopup::selectColor(ccColor3B color) {
	// TODO(CCControlColourPicker::setColorValue): binary calls vtable 0x280 setColorValue(ccColor3B const&), which the fork lacks; setColor is the fork's equivalent
	m_colorPicker->setColor(color);
}

// 0x214a50
ccColor3B ColorSelectPopup::getColorValue() {
	// TODO(CCControlColourPicker::getColorValue): binary calls vtable 0x27c getColorValue() const, which the fork lacks; getColor is the fork's equivalent
	return m_colorPicker->getColor();
}

// 0x214ba0
void ColorSelectPopup::onCopy(CCObject* sender) {
	GameManager::sharedState()->setStoredColor(getColorValue());
}

// 0x213b10
void ColorSelectPopup::onPaste(CCObject* sender) {
	selectColor(GameManager::sharedState()->getStoredColor());
}

// 0x213390
void ColorSelectPopup::onTouchTriggered(CCObject* sender) {
	m_targetObject->setTouchTriggered(!m_targetObject->getTouchTriggered());
}

// 0x2133d0
void ColorSelectPopup::onTintGround(CCObject* sender) {
	m_targetObject->setTintGround(!m_targetObject->getTintGround());
}

// 0x213410
void ColorSelectPopup::onToggleTintMode(CCObject* sender) {
	m_targetObject->setTintObjectsUseBlend(!m_targetObject->getTintObjectsUseBlend());
}

// 0x2136e0
void ColorSelectPopup::onPlayerColor1(CCObject* sender) {
	m_playerColor2Toggle->toggle(true);
	m_targetObject->setCopyPlayerColor1(!m_targetObject->getCopyPlayerColor1());
	m_targetObject->setCopyPlayerColor2(false);
}

// 0x213660
void ColorSelectPopup::onPlayerColor2(CCObject* sender) {
	m_playerColor1Toggle->toggle(true);
	m_targetObject->setCopyPlayerColor2(!m_targetObject->getCopyPlayerColor2());
	m_targetObject->setCopyPlayerColor1(false);
}

// 0x214a90
void ColorSelectPopup::closeColorSelect(CCObject* sender) {
	CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(false);
	setKeypadEnabled(false);
	m_targetObject->setTintColor(getColorValue());
	m_targetObject->setTintDuration(m_duration);
	// the binary does not call m_delegate here (no delegate call anywhere in ColorSelectPopup)
	removeFromParentAndCleanup(true);
}

// 0x214b70
void ColorSelectPopup::keyBackClicked() {
	closeColorSelect(nullptr);
}
