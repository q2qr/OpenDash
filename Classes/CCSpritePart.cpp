#include "CCSpritePart.h"
USING_NS_CC;

// file-local helper @0x169d40 (no symbol; same body as the GameObject.cpp one, called here with find = "_001.png")
static const char* replaceString(const char* str, const char* find, const char* rep) {
	std::string s = str;
	std::string f = find;
	std::string r = rep;
	size_t pos = 0;
	while ((pos = s.find(f, pos)) != std::string::npos) {
		s.replace(pos, f.length(), r);
		pos += r.length();
	}
	return CCString::create(std::string(s.c_str()))->getCString();
}

// 1.3 @0x1084b8 (an out-of-line constructor in 1.3)
CCSpritePart::CCSpritePart() {
	// TODO: the 1.3 constructor does not write m_beingUsed (0x26a) and operator new is not memset; kept false here
	// so hideInactive never reads an indeterminate value
	m_beingUsed = false;
	m_darkSprite = nullptr;
	m_lightSprite = nullptr;
	m_useColorMode = false;
}

// @0x169bb0
CCSpritePart::~CCSpritePart() {
}

// @0x16a3b0
CCSpritePart* CCSpritePart::create(CCTexture2D* texture) {
	CCSpritePart* pRet = new CCSpritePart();
	if (pRet->initWithTexture(texture)) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return nullptr;
}

// @0x16a2f0
CCSpritePart* CCSpritePart::createWithSpriteFrameName(char const* frame) {
	CCSpritePart* pRet = new CCSpritePart();
	if (pRet->initWithSpriteFrameName(frame)) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return nullptr;
}

// @0x16a470
void CCSpritePart::hideInactive() {
	if (m_beingUsed) {
		m_beingUsed = false;
		return;
	}
	setVisible(false);
}

// @0x16a4b0
bool CCSpritePart::getBeingUsed() {
	return m_beingUsed;
}

// 1.3 @0x108380 CCSpritePart::setBeingUsed(float)
void CCSpritePart::setBeingUsed(float used) {
	m_beingUsed = used != 0.0f;
}

// @0x16a820
void CCSpritePart::resetTextureRect() {
	setTextureRect(CCRectZero);
	if (m_useColorMode) {
		if (m_darkSprite) m_darkSprite->setTextureRect(CCRectZero);
		if (m_lightSprite) m_lightSprite->setTextureRect(CCRectZero);
	}
}

// @0x16a8a0
void CCSpritePart::updateColorFrames(char const* frame) {
	const char* darkFrame = replaceString(frame, "_001.png", "_dark_001.png");
	const char* lightFrame = replaceString(frame, "_001.png", "_light_001.png");

	if (!m_darkSprite) {
		m_darkSprite = CCSprite::createWithSpriteFrameName(darkFrame);
		addChild(m_darkSprite, 1);
	} else {
		m_darkSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(darkFrame));
	}

	if (!m_lightSprite) {
		m_lightSprite = CCSprite::createWithSpriteFrameName(lightFrame);
		addChild(m_lightSprite, 2);
	} else {
		m_lightSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(lightFrame));
	}

	CCSize size = getContentSize();
	CCPoint center = CCPoint(size.width * 0.5f, size.height * 0.5f);
	m_darkSprite->setPosition(center);
	m_lightSprite->setPosition(center);
}

// @0x16aa30
void CCSpritePart::useColorModeWithFrame(char const* frame) {
	m_useColorMode = true;
	updateColorFrames(frame);
}

// @0x16b180
void CCSpritePart::updateDisplayFrame(char const* frame) {
	setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(frame));
	if (m_useColorMode) updateColorFrames(frame);
}

// @0x16b2d0
void CCSpritePart::updateAllColors(ccColor3B color, ccColor3B darkColor, ccColor3B lightColor) {
	setColor(color);
	if (m_darkSprite) m_darkSprite->setColor(darkColor);
	if (m_lightSprite) m_lightSprite->setColor(lightColor);
}
