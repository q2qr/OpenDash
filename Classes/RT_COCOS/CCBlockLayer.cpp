#include "CCBlockLayer.h"
USING_NS_CC;

CCBlockLayer* CCBlockLayer::create() {
	CCBlockLayer* pRet = new CCBlockLayer();

	if (pRet && pRet->init()) {
		pRet->autorelease();
		return pRet;
	}

	CC_SAFE_DELETE(pRet);
	return NULL;
}

bool CCBlockLayer::init() {
	CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(true);
	CCDirector::sharedDirector()->getTouchDispatcher()->setTargetPrio((int)0x80000002);

	if (!CCLayerColor::initWithColor(ccc4(0, 0, 0, 125)))
		return false;

	this->setTouchEnabled(true);
	this->setKeypadEnabled(true);
	this->setKeyboardEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize(); // unused in the binary

	this->customSetup();
	m_removeOnExit = true;

	return true;
}

void CCBlockLayer::draw() {
	if (this->getOpacity())
		CCLayerColor::draw();
}

bool CCBlockLayer::ccTouchBegan(CCTouch* pTouch, CCEvent* pEvent) {
	return true;
}

void CCBlockLayer::ccTouchMoved(CCTouch* pTouch, CCEvent* pEvent) {}
void CCBlockLayer::ccTouchEnded(CCTouch* pTouch, CCEvent* pEvent) {}
void CCBlockLayer::ccTouchCancelled(CCTouch* pTouch, CCEvent* pEvent) {}

void CCBlockLayer::registerWithTouchDispatcher() {
	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, (int)0x80000003, true);
}

void CCBlockLayer::keyBackClicked() {
	this->exitLayer();
}

void CCBlockLayer::keyDown(int key) {
	if (key == 0x35) // the 1.8 key code for Escape
		this->keyBackClicked();
}

void CCBlockLayer::keyUp(int key) {}

void CCBlockLayer::customSetup() {}

void CCBlockLayer::enterLayer() {
	this->enableUI();
	this->showLayer(false);
}

void CCBlockLayer::exitLayer() {
	this->setKeypadEnabled(false);
	CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(false);
	this->disableUI();
	this->hideLayer(false);
}

void CCBlockLayer::showLayer(bool instant) {
	this->layerVisible();
}

void CCBlockLayer::hideLayer(bool instant) {
	this->layerHidden();
}

void CCBlockLayer::layerVisible() {
	this->setVisible(true);
}

void CCBlockLayer::layerHidden() {
	this->setVisible(false);

	if (m_removeOnExit)
		this->removeFromParentAndCleanup(true);
}

void CCBlockLayer::enterAnimFinished() {}
void CCBlockLayer::disableUI() {}
void CCBlockLayer::enableUI() {}
