// decompiled by ItzZyann
#include "FLAlertLayer.h"
#include "TextArea.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "PlatformToolbox.h"
#include "ScrollingLayer.h"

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
	m_showInstant = false;
	m_btn1 = nullptr;
	m_btn2 = nullptr;
	m_scrollingLayer = nullptr;
	m_scrollTouchID = -1;
	m_scrollable = false;
	m_noButton2 = false;
}

FLAlertLayer::~FLAlertLayer() {
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
}

FLAlertLayer* FLAlertLayer::create(FLAlertLayerProtocol* protocol, char const* title, std::string caption, char const* button1, char const* button2) {
	return FLAlertLayer::create(protocol, title, caption, button1, button2, 250.0f, false, 0.0f);
}

FLAlertLayer* FLAlertLayer::create(FLAlertLayerProtocol* protocol, char const* title, std::string caption, char const* button1, char const* button2, float width) {
	return FLAlertLayer::create(protocol, title, caption, button1, button2, width, false, 0.0f);
}

// 2.011 @0x1e6a00
FLAlertLayer* FLAlertLayer::create(FLAlertLayerProtocol* protocol, char const* title, std::string caption, char const* button1, char const* button2, float width, bool scrollable, float height) {
	FLAlertLayer* pRet = new FLAlertLayer();
	if (pRet && pRet->init(protocol, title, caption, button1, button2, width, scrollable, height)) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return nullptr;
}

// 2.011 @0x1e5d10
bool FLAlertLayer::init(FLAlertLayerProtocol* protocol, char const* title, std::string caption, char const* button1, char const* button2, float width, bool scrollable, float height) {
	if (!CCLayerColor::initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	m_scrollable = scrollable;
	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);

	this->setTouchEnabled(true);
	this->setKeypadEnabled(true);
	this->setKeyboardEnabled(true);

	m_reverseKeyBack = false;
	m_pParent = protocol;

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	this->addChild(m_internalLayer);

	TextArea* textArea = nullptr;
	if (!m_scrollable) {
		textArea = TextArea::create(caption, "chatFont.fnt", 1.0f, width - 60.0f, ccp(0.5f, 0.5f), 20.0f, false);
		m_internalLayer->addChild(textArea, 3);

		// binary reads CCSprite::m_obRect.size.height of the TextArea
		height = textArea->getTextureRect().size.height + 120.0f;
		if (height < 140.0f)
			height = 140.0f;
	}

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
	titleLabel->setPosition(ccp(winSize.width * 0.5f, (bgLayer->getPosition().y + height) - 15.0f));
	m_internalLayer->addChild(titleLabel, 3);
	titleLabel->setScale(0.9f);

	if (!m_scrollable) {
		textArea->setAnchorPoint(ccp(0.5f, 0.5f));
		textArea->setPosition(ccp(winSize.width * 0.5f, height * 0.5f + bgLayer->getPosition().y + 5.0f));
	}
	else {
		CCPoint center = ccp(winSize.width * 0.5f, winSize.height * 0.5f);
		TextArea* scrollText = TextArea::create(caption, "chatFont.fnt", 1.0f, (width - 75.0f) / 0.8f, ccp(0.5f, 1.0f), 20.0f, false);
		scrollText->setAnchorPoint(ccp(0.5f, 0.5f));
		scrollText->setScale(0.8f);
		scrollText->setPosition(center);

		m_scrollingLayer = ScrollingLayer::create(CCSize(370.0f, 180.0f), center, 145.0f);
		m_internalLayer->addChild(m_scrollingLayer, 10);
		m_scrollingLayer->setScaleParent(m_internalLayer);
		m_scrollingLayer->getInternalLayer()->addChild(scrollText);
		m_scrollingLayer->setStartOffset(ccp(0.0f, -60.0f));
	}

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 2);

	m_btn1 = ButtonSprite::create(button1, 90, 0, 1.0f, false);
	CCMenuItemSpriteExtra* btn1 = CCMenuItemSpriteExtra::create(m_btn1, nullptr, this, menu_selector(FLAlertLayer::onBtn1));
	float totalWidth = 0.0f + m_btn1->getContentSize().width;
	m_buttonMenu->addChild(btn1);

	CCMenuItemSpriteExtra* btn2 = nullptr;
	if (button2) {
		m_btn2 = ButtonSprite::create(button2, 90, 0, 1.0f, false);
		btn2 = CCMenuItemSpriteExtra::create(m_btn2, nullptr, this, menu_selector(FLAlertLayer::onBtn2));
		totalWidth += m_btn2->getContentSize().width;
		m_buttonMenu->addChild(btn2);
	}
	else {
		m_noButton2 = true;
	}

	if (m_buttonMenu->getChildren() && m_buttonMenu->getChildren()->count() > 1) {
		float padding = (width - totalWidth) * 0.5f;
		if (padding > 15.0f)
			padding = 15.0f;
		m_buttonMenu->alignItemsHorizontallyWithPadding(padding);
	}

	m_buttonMenu->setPosition(ccp(winSize.width * 0.5f, bgLayer->getPosition().y + 30.0f));

	if (PlatformToolbox::isControllerConnected()) {
		CCPoint center = m_internalLayer->convertToNodeSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

		CCSprite* bBtn = CCSprite::createWithSpriteFrameName("controllerBtn_B_001.png");
		m_internalLayer->addChild(bBtn, 10);
		CCPoint btnPos = m_internalLayer->convertToNodeSpace(m_buttonMenu->convertToWorldSpace(btn1->getPosition()));
		bBtn->setPosition(ccp(center.x - 116.0f, btnPos.y));

		if (btn2) {
			CCSprite* xBtn = CCSprite::createWithSpriteFrameName("controllerBtn_X_001.png");
			m_internalLayer->addChild(xBtn, 10);
			xBtn->setPosition(ccp(center.x + 116.0f, btnPos.y));
		}
	}

	m_controlTouchID = -1;
	return true;
}

// 2.011 @0x1e5680
void FLAlertLayer::onEnter() {
	CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(true);
	CCLayer::onEnter();
}

// 2.011 @0x1e5740
void FLAlertLayer::show() {
	GLubyte opacity = 0;
	if (!m_showInstant) {
		opacity = this->getOpacity();

		m_internalLayer->setScale(0.1f);
		m_internalLayer->runAction(CCEaseElasticOut::create(CCScaleTo::create(0.5f, 1.0f), 0.6f));
	}

	CCNode* parent = m_targetScene;
	if (!parent) {
		CCScene* running = CCDirector::sharedDirector()->getRunningScene();
		if (running->getHighestChildZ() > 104)
			m_zOrderPriority = running->getHighestChildZ() + 1;
		else
			m_zOrderPriority = 105;
		parent = running;
	}
	else if (m_zOrderPriority == 0) {
		m_zOrderPriority = 105;
	}

	parent->addChild(this, m_zOrderPriority);
	if (!m_showInstant) {
		this->setOpacity(0);
		this->runAction(CCFadeTo::create(0.14f, opacity));
	}
	this->setVisible(true);
}

void FLAlertLayer::onBtn1(CCObject* sender) {
	if (m_pParent)
		m_pParent->FLAlert_Clicked(this, false);
	if (m_scrollable)
		CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(false);
	this->removeFromParentAndCleanup(true);
}

void FLAlertLayer::onBtn2(CCObject* sender) {
	if (m_pParent)
		m_pParent->FLAlert_Clicked(this, true);
	if (m_scrollable)
		CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(false);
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

void FLAlertLayer::keyDown(enumKeyCodes key) {
	if (key == 0x20) { // Space: only acts when there is no second button
		if (m_noButton2)
			this->onBtn2(nullptr);
	}
	else if (key == 0x3ec) // controller X (the hint init shows next to button 2)
		this->onBtn2(nullptr);
	else
		CCLayer::keyDown(key);
}

void FLAlertLayer::registerWithTouchDispatcher() {
	CCTouchDispatcher* dispatcher = CCDirector::sharedDirector()->getTouchDispatcher();
	int prio = -501;
	if (dispatcher->getForcePrio())
		prio = dispatcher->getTargetPrio() - 1;
	dispatcher->addTargetedDelegate(this, prio, true);
}

// 2.011 @0x1e5c60: touches go to the button menu first, then to the scrolling layer
bool FLAlertLayer::ccTouchBegan(CCTouch* touch, CCEvent* event) {
	if (m_controlTouchID == -1 && m_buttonMenu && m_buttonMenu->ccTouchBegan(touch, event))
		m_controlTouchID = touch->getID();
	else if (m_scrollingLayer && m_scrollTouchID == -1 && m_scrollingLayer->ccTouchBegan(touch, event))
		m_scrollTouchID = touch->getID();
	return true;
}

void FLAlertLayer::ccTouchMoved(CCTouch* touch, CCEvent* event) {
	if (m_controlTouchID == touch->getID())
		m_buttonMenu->ccTouchMoved(touch, event);
	else if (touch->getID() == m_scrollTouchID)
		m_scrollingLayer->ccTouchMoved(touch, event);
}

void FLAlertLayer::ccTouchEnded(CCTouch* touch, CCEvent* event) {
	if (m_controlTouchID == touch->getID()) {
		m_buttonMenu->ccTouchEnded(touch, event);
		m_controlTouchID = -1;
	}
	else if (touch->getID() == m_scrollTouchID) {
		m_scrollingLayer->ccTouchEnded(touch, event);
		m_scrollTouchID = -1;
	}
}

void FLAlertLayer::ccTouchCancelled(CCTouch* touch, CCEvent* event) {
	if (m_controlTouchID == touch->getID())
		m_buttonMenu->ccTouchCancelled(touch, event);
	else if (touch->getID() == m_scrollTouchID)
		m_scrollingLayer->ccTouchCancelled(touch, event);
}
