#include "SlideInLayer.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;

SlideInLayer::SlideInLayer() {
	m_mainLayer = NULL;
	m_buttonMenu = NULL;
	m_buttonSprite = NULL;
	m_button = NULL;
	m_delegate = NULL;
	m_removeOnExit = false;
}

SlideInLayer* SlideInLayer::create() {
	SlideInLayer* pRet = new SlideInLayer();

	if (pRet && pRet->init()) {
		pRet->autorelease();
		return pRet;
	}

	CC_SAFE_DELETE(pRet);
	return NULL;
}

bool SlideInLayer::init() {
	CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(true);
	CCDirector::sharedDirector()->getTouchDispatcher()->setTargetPrio((int)0x80000002);

	if (!CCLayerColor::initWithColor(ccc4(0, 0, 0, 0)))
		return false;

	this->setTouchEnabled(true);
	this->setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_mainLayer = CCLayer::create();
	this->addChild(m_mainLayer);

	CCSprite* bg = CCSprite::createWithSpriteFrameName("pauseBG_001.png");
	bg->setAnchorPoint(ccp(0.5f, 0));
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 240));
	m_mainLayer->addChild(bg, -2);
	// 1.3 binary: cocos2d-x 2.0.1 getOpenGLView()->getScreenScaleFactorW() / getOpenGLView()->getScreenScaleFactor()
	bg->setScaleX(CCDirector::sharedDirector()->getScreenScaleFactorW());

	// 1.3 binary: cocos2d-x 2.0.1 getOpenGLView()->getScreenScaleFactorMax() / getOpenGLView()->getScreenScaleFactor() != 1
	if (CCDirector::sharedDirector()->getScreenScaleFactorMax() != 1.0f) {
		float height = winSize.height - 320 + 4;

		if (height > 0) {
			CCLayerColor* fill = CCLayerColor::create(ccc4(0, 35, 90, 255), winSize.width, height);
			m_mainLayer->addChild(fill, -3);
			fill->setPosition(ccp(0, bg->getPosition().y - height + 2));
		}
	}

	m_buttonSprite = CCSprite::createWithSpriteFrameName("startBtn_001.png");
	m_button = CCMenuItemSpriteExtra::create(m_buttonSprite, NULL, this, menu_selector(SlideInLayer::exitLayer));
	m_button->setClickSound("");
	m_button->setScale(0.85f);
	m_button->setOriginalScale(0.85f);

	m_buttonMenu = CCMenu::create(m_button, NULL);
	m_buttonMenu->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 210));

	m_endPosition = ccp(0, (winSize.height * 0.5f - 240) - (winSize.height - 480) * 0.5f);
	m_startPosition = ccp(m_endPosition.x, m_endPosition.y - winSize.height);

	this->customSetup();

	m_mainLayer->addChild(m_buttonMenu, 10);
	this->hideLayer(true);

	return true;
}

void SlideInLayer::draw() {
	if (this->getOpacity())
		CCLayerColor::draw();
}

bool SlideInLayer::ccTouchBegan(CCTouch* pTouch, CCEvent* pEvent) {
	return true;
}

void SlideInLayer::ccTouchMoved(CCTouch* pTouch, CCEvent* pEvent) {}
void SlideInLayer::ccTouchEnded(CCTouch* pTouch, CCEvent* pEvent) {}
void SlideInLayer::ccTouchCancelled(CCTouch* pTouch, CCEvent* pEvent) {}

void SlideInLayer::registerWithTouchDispatcher() {
	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, (int)0x80000003, true);
}

void SlideInLayer::keyBackClicked() {
	this->exitLayer(NULL);
}

void SlideInLayer::customSetup() {}

void SlideInLayer::enterLayer() {
	this->enableUI();
	this->showLayer(false);
}

void SlideInLayer::exitLayer(CCObject*) {
	this->setKeypadEnabled(false);
	CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(false);

	if (m_delegate)
		m_delegate->slideInLayerWillClose(this);

	this->disableUI();
	this->hideLayer(false);
}

void SlideInLayer::showLayer(bool instant) {
	m_mainLayer->stopAllActions();
	this->layerVisible();

	if (instant) {
		m_mainLayer->setPosition(m_endPosition);
		this->setOpacity(125);
		this->enterAnimFinished();
		return;
	}

	CCEaseInOut* move = CCEaseInOut::create(CCMoveTo::create(0.5f, m_endPosition), 2.0f);
	CCCallFunc* callback = CCCallFunc::create(this, callfunc_selector(SlideInLayer::enterAnimFinished));
	m_mainLayer->runAction(CCSequence::create(move, callback, NULL));
	this->setOpacity(0);
	this->runAction(CCFadeTo::create(0.5f, 125));
}

void SlideInLayer::hideLayer(bool instant) {
	m_mainLayer->stopAllActions();

	if (instant) {
		m_mainLayer->setPosition(m_startPosition);
		this->setOpacity(0);
		this->layerHidden();
		return;
	}

	CCEaseInOut* move = CCEaseInOut::create(CCMoveTo::create(0.5f, m_startPosition), 2.0f);
	CCCallFunc* callback = CCCallFunc::create(this, callfunc_selector(SlideInLayer::layerHidden));
	m_mainLayer->runAction(CCSequence::create(move, callback, NULL));
	this->runAction(CCFadeTo::create(0.5f, 0));
}

void SlideInLayer::layerVisible() {
	this->setVisible(true);
}

void SlideInLayer::layerHidden() {
	this->setVisible(false);

	if (m_removeOnExit)
		this->removeFromParentAndCleanup(true);
}

void SlideInLayer::enterAnimFinished() {}

void SlideInLayer::disableUI() {
	m_buttonMenu->setTouchEnabled(false);
}

void SlideInLayer::enableUI() {
	m_buttonMenu->setTouchEnabled(true);
}
