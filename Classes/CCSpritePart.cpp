#include "CCSpritePart.h"
USING_NS_CC;

// inlined into create @0x1dd650 / createWithSpriteFrameName @0x1dd500
CCSpritePart::CCSpritePart() {
	m_beingUsed = false;
}

// @0x1dd060
CCSpritePart::~CCSpritePart() {
}

// @0x1dd650
CCSpritePart* CCSpritePart::create(CCTexture2D* texture) {
	CCSpritePart* pRet = new CCSpritePart();
	if (pRet->CCSpritePlus::initWithTexture(texture)) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return nullptr;
}

// @0x1dd500
CCSpritePart* CCSpritePart::createWithSpriteFrameName(char const* frame) {
	CCSpritePart* pRet = new CCSpritePart();
	if (pRet->CCSpritePlus::initWithSpriteFrameName(frame)) {
		pRet->setActiveFrame(frame);
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return nullptr;
}

// @0x1ddd60
void CCSpritePart::hideInactive() {
	if (m_beingUsed) {
		m_beingUsed = false;
		return;
	}
	setVisible(false);
}

// @0x1ddda0
bool CCSpritePart::getBeingUsed() {
	return m_beingUsed;
}

// @0x1dddb0
void CCSpritePart::setBeingUsed(bool used) {
	m_beingUsed = used;
}

// @0x1de4a0
void CCSpritePart::resetTextureRect() {
	setTextureRect(CCRectZero);
}

// @0x1de4d0
void CCSpritePart::updateDisplayFrame(char const* frame) {
	m_activeFrame = frame;
	setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(frame));
}
