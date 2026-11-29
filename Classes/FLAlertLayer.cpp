// decompiled by ItzZyann
#include "FLAlertLayer.h"
#include "TextArea.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"

USING_NS_CC;

void FLAlertLayerProtocol::FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked) { }

FLAlertLayer::FLAlertLayer() {
	m_buttonMenu = nullptr;
	m_controlTouchID = -1;
	m_zOrderPriority = 0;
	m_pParent = nullptr;
	m_targetScene = nullptr;
	m_reverseKeyBack = false;
	m_internalLayer = nullptr;
}

FLAlertLayer* FLAlertLayer::create(FLAlertLayerProtocol* protocol, char const* title, char const* caption, char const* button1, char const* button2) {
	return FLAlertLayer::create(protocol, title, caption, button1, button2, 250.0f);
}

FLAlertLayer* FLAlertLayer::create(FLAlertLayerProtocol* protocol, char const* title, char const* caption, char const* button1, char const* button2, float width) {
	FLAlertLayer* pRet = new FLAlertLayer();
	if (pRet && pRet->init(protocol, title, caption, button1, button2, width)) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return nullptr;
}

bool FLAlertLayer::init(FLAlertLayerProtocol* protocol, char const* title, char const* caption, char const* button1, char const* button2, float width) {
	if (!CCLayerColor::initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	this->setTouchEnabled(true);
	this->setKeypadEnabled(true);
	this->setKeyboardEnabled(true);

	m_reverseKeyBack = false;
	m_pParent = protocol;

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	this->addChild(m_internalLayer);

	TextArea* textArea = TextArea::create(caption, width - 60.0f, 0, ccp(0.5f, 0.5f), "chatFont.fnt");
	m_internalLayer->addChild(textArea, 3);

	// binary reads CCSprite::m_obRect.size.height (0x13c) of the TextArea
	float height = textArea->getTextureRect().size.height + 120.0f;
	if (height < 140.0f)
		height = 140.0f;

	CCLayerColor* bgLayer = CCLayerColor::create(ccc4(0, 0, 0, 255), width, height);
	bgLayer->setPosition(ccp((winSize.width - width) * 0.5f, (winSize.height - height) * 0.5f));
	bgLayer->setVisible(false);

	CCLayerColor* borderLayer = CCLayerColor::create(ccc4(150, 150, 150, 255), width + 16.0f, height + 16.0f);
	borderLayer->setPosition(ccp(bgLayer->getPosition().x - 8.0f, bgLayer->getPosition().y - 8.0f));
	borderLayer->setVisible(false);

	extension::CCScale9Sprite* bg = extension::CCScale9Sprite::create("square01_001.png", CCRect(0.0f, 0.0f, 94.0f, 94.0f));
	bg->setContentSize(CCSize(width, height));
	m_internalLayer->addChild(bg, 1);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	CCLabelBMFont* titleLabel = CCLabelBMFont::create(title, "goldFont.fnt");
	titleLabel->setAnchorPoint(ccp(0.5f, 1.0f));
	titleLabel->setPosition(ccp(winSize.width * 0.5f, (bgLayer->getPosition().y + height) - 20.0f));
	m_internalLayer->addChild(titleLabel, 3);
	titleLabel->setScale(0.9f);

	textArea->setAnchorPoint(ccp(0.5f, 0.5f));
	textArea->setPosition(ccp(winSize.width * 0.5f, height * 0.5f + bgLayer->getPosition().y + 5.0f));

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 2);

	ButtonSprite* btnSprite1 = ButtonSprite::create(button1, 90, 0, 1.0f, false);
	CCMenuItemSpriteExtra* btn1 = CCMenuItemSpriteExtra::create(btnSprite1, nullptr, this, menu_selector(FLAlertLayer::onBtn1));
	float totalWidth = 0.0f + btnSprite1->getContentSize().width;
	m_buttonMenu->addChild(btn1);

	if (button2) {
		ButtonSprite* btnSprite2 = ButtonSprite::create(button2, 90, 0, 1.0f, false);
		CCMenuItemSpriteExtra* btn2 = CCMenuItemSpriteExtra::create(btnSprite2, nullptr, this, menu_selector(FLAlertLayer::onBtn2));
		totalWidth += btnSprite2->getContentSize().width;
		m_buttonMenu->addChild(btn2);
	}

	if (m_buttonMenu->getChildren() && m_buttonMenu->getChildren()->count() > 1) {
		float padding = (width - totalWidth) * 0.5f;
		if (padding > 15.0f)
			padding = 15.0f;
		m_buttonMenu->alignItemsHorizontallyWithPadding(padding);
	}

	m_buttonMenu->setPosition(ccp(winSize.width * 0.5f, bgLayer->getPosition().y + 30.0f));

	m_controlTouchID = -1;
	return true;
}

void FLAlertLayer::show() {
	GLubyte opacity = this->getOpacity();

	m_internalLayer->setScale(0.1f);
	m_internalLayer->runAction(CCEaseElasticOut::create(CCScaleTo::create(0.5f, 1.0f), 0.6f));

	CCNode* parent = m_targetScene;
	if (!parent)
		parent = CCDirector::sharedDirector()->getRunningScene();

	if (m_zOrderPriority == 0)
		m_zOrderPriority = 105;

	parent->addChild(this, m_zOrderPriority);
	this->setOpacity(0);
	this->runAction(CCFadeTo::create(0.14f, opacity));
	this->setVisible(true);
}

void FLAlertLayer::onBtn1(CCObject* sender) {
	if (m_pParent)
		m_pParent->FLAlert_Clicked(this, false);
	this->removeFromParentAndCleanup(true);
}

void FLAlertLayer::onBtn2(CCObject* sender) {
	if (m_pParent)
		m_pParent->FLAlert_Clicked(this, true);
	this->removeFromParentAndCleanup(true);
}

void FLAlertLayer::keyBackClicked() {
	this->setKeypadEnabled(false);
	this->setKeyboardEnabled(false);
	if (m_reverseKeyBack)
		this->onBtn2(nullptr);
	else
		this->onBtn1(nullptr);
}

void FLAlertLayer::keyDown(int key) {
	if (key == 0x35) // the 1.8 key code for Escape
		this->keyBackClicked();
}

void FLAlertLayer::keyUp(int key) {
}

void FLAlertLayer::registerWithTouchDispatcher() {
	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, (int)0x80000001, true);
}

bool FLAlertLayer::ccTouchBegan(CCTouch* touch, CCEvent* event) {
	if (m_controlTouchID == -1 && m_buttonMenu && m_buttonMenu->ccTouchBegan(touch, event))
		m_controlTouchID = touch->getID();
	return true;
}

void FLAlertLayer::ccTouchMoved(CCTouch* touch, CCEvent* event) {
	if (m_controlTouchID == touch->getID())
		m_buttonMenu->ccTouchMoved(touch, event);
}

void FLAlertLayer::ccTouchEnded(CCTouch* touch, CCEvent* event) {
	if (m_controlTouchID == touch->getID()) {
		m_buttonMenu->ccTouchEnded(touch, event);
		m_controlTouchID = -1;
	}
}

void FLAlertLayer::ccTouchCancelled(CCTouch* touch, CCEvent* event) {
	if (m_controlTouchID == touch->getID())
		m_buttonMenu->ccTouchCancelled(touch, event);
}
