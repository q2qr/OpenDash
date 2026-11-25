#include "ColorSelectPopup.h"
#include "ButtonSprite.h"
#include "GameManager.h"
#include "Slider.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"

USING_NS_CC;
USING_NS_CC_EXT;

// 0x16dca0 getDelegate, 0x16dca8 setDelegate, 0x16dcb0 getDuration: CC_SYNTHESIZE in the header

// inlined in create (0x16e758, a memset of the whole object)
ColorSelectPopup::ColorSelectPopup() {
	m_colorPicker = nullptr;
	m_unk1a8 = false;
	m_durLabel = nullptr;
	m_durSlider = nullptr;
	m_targetObject = nullptr;
	m_delegate = nullptr;
	m_duration = 0.0f;
}

// 0x16dd24
ColorSelectPopup::~ColorSelectPopup() {
	removeAllChildrenWithCleanup(true);
	CC_SAFE_RELEASE(m_targetObject);
}

// 0x16e758
ColorSelectPopup* ColorSelectPopup::create(GameObject* obj) {
	ColorSelectPopup* pRet = new ColorSelectPopup();
	if (pRet->init(obj)) {
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

// 0x16e0f0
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

	m_durSlider = Slider::create(this, menu_selector_t(ColorSelectPopup, sliderChanged));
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

	return true;
}

// 0x16deb4
void ColorSelectPopup::show() {
	CCNode* parent = m_targetScene;
	if (!parent)
		parent = CCDirector::sharedDirector()->getRunningScene();

	if (m_zOrderPriority == 0)
		m_zOrderPriority = 105;

	parent->addChild(this, m_zOrderPriority);
}

// 0x16df74
void ColorSelectPopup::updateDurLabel() {
	m_durLabel->setString(CCString::createWithFormat("FadeTime: %.01f", m_duration)->getCString());
}

// 0x16dfac
void ColorSelectPopup::sliderChanged(SliderThumb* thumb) {
	m_duration = thumb->getValue() * 10.0f;
	updateDurLabel();
}

// 0x16dcb8
void ColorSelectPopup::selectColor(ccColor3B color) {
	m_colorPicker->setColorValue(color);
}

// 0x16dcd4
ccColor3B ColorSelectPopup::getColorValue() {
	return m_colorPicker->getColorValue();
}

// 0x16e00c
void ColorSelectPopup::onCopy(CCObject*) {
	GameManager::sharedState()->setStoredColor(getColorValue());
}

// 0x16dfd0
void ColorSelectPopup::onPaste(CCObject*) {
	selectColor(GameManager::sharedState()->getStoredColor());
}

// 0x16dee4
void ColorSelectPopup::closeColorSelect(CCObject*) {
	CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(false);
	setKeypadEnabled(false);
	m_targetObject->setTintColor(getColorValue());
	m_targetObject->setTintDuration(m_duration);
	// the binary does not call m_delegate here (no delegate call anywhere in ColorSelectPopup)
	removeFromParentAndCleanup(true);
}

// 0x16df6c
void ColorSelectPopup::keyBackClicked() {
	closeColorSelect();
}
