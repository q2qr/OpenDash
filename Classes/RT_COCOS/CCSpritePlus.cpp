// Decompiled by CallocGD: https://github.com/CallocGD/GD-2.205-Decompiled/blob/main/GD/code/src/CCSpritePlus.cpp
#include "CCSpritePlus.h"
USING_NS_CC;

// inlined into createWithSpriteFrame @0x1959b0
CCSpritePlus::CCSpritePlus() {
	m_followers = nullptr;
	m_followingSprite = nullptr;
	m_hasFollower = false;
	m_followScale = false;
}

// @0x20ca40
CCSpritePlus::~CCSpritePlus() {
	if (m_followers) m_followers->release();
}

// @0x20cfc0
void CCSpritePlus::addFollower(CCNode* sprite) {
	m_hasFollower = true;
	if (m_followers == nullptr) {
		m_followers = CCArray::create();
		m_followers->retain();
	}
	m_followers->addObject(sprite);
}

// @0x20ceb0
CCSpritePlus* CCSpritePlus::createWithSpriteFrame(CCSpriteFrame* frame) {
	CCSpritePlus* sprite = new CCSpritePlus();
	if (frame && sprite->initWithSpriteFrame(frame)) {
		sprite->autorelease();
		return sprite;
	}
	CC_SAFE_DELETE(sprite);
	return nullptr;
}

// @0x20cf80
CCSpritePlus* CCSpritePlus::createWithSpriteFrameName(const char* name) {
	return createWithSpriteFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(name));
}

// @0x20d0a0
void CCSpritePlus::followSprite(CCSpritePlus* sprite) {
	m_followingSprite = sprite;
	sprite->addFollower(this);
}

// @0x20c9c0
bool CCSpritePlus::initWithTexture(CCTexture2D* texture) {
	m_objType = CCObjectType::GameObject;
	// the binary passes a zero rect from .bss (ebx+0xbd60, no symbol)
	return CCSprite::initWithTexture(texture, CCRectZero);
}

// @0x20ca00
bool CCSpritePlus::initWithSpriteFrameName(char const* name) {
	m_objType = CCObjectType::GameObject;
	return CCSprite::initWithSpriteFrameName(name);
}

// @0x20d030
void CCSpritePlus::removeFollower(CCNode* sprite) {
	if (m_followers != nullptr) {
		m_followers->removeObject(sprite, true);
		if (m_followers->count() == 0) {
			m_hasFollower = false;
		}
	}
}

// @0x20ce30
void CCSpritePlus::setFlipX(bool value) {
	CCSprite::setFlipX(value);
	if (m_hasFollower) {
		for (unsigned int i = 0; i < m_followers->count(); i++) {
			static_cast<CCSprite*>(m_followers->objectAtIndex(i))->CCSprite::setFlipX(value);
		}
	}
}

// @0x20cdb0
void CCSpritePlus::setFlipY(bool value) {
	CCSprite::setFlipY(value);
	if (m_hasFollower) {
		for (unsigned int i = 0; i < m_followers->count(); i++) {
			static_cast<CCSprite*>(m_followers->objectAtIndex(i))->CCSprite::setFlipY(value);
		}
	}
}

// @0x20cd30
void CCSpritePlus::setPosition(CCPoint const& pos) {
	CCSprite::setPosition(pos);
	if (m_hasFollower) {
		for (unsigned int i = 0; i < m_followers->count(); i++) {
			static_cast<CCSprite*>(m_followers->objectAtIndex(i))->setPosition(pos);
		}
	}
}

// @0x20ccb0
void CCSpritePlus::setRotation(float fRotation) {
	CCSprite::setRotation(fRotation);
	if (m_hasFollower) {
		for (unsigned int i = 0; i < m_followers->count(); i++) {
			static_cast<CCSprite*>(m_followers->objectAtIndex(i))->setRotation(fRotation);
		}
	}
}

// @0x20cb00
void CCSpritePlus::setScale(float fScale) {
	CCSprite::setScale(fScale);
	if (m_hasFollower && m_followScale) {
		for (unsigned int i = 0; i < m_followers->count(); i++)
			((CCNode*)m_followers->objectAtIndex(i))->setScale(fScale);
	}
}

// @0x20cc20
void CCSpritePlus::setScaleX(float fScaleX) {
	CCSprite::setScaleX(fScaleX);
	if (m_hasFollower && m_followScale) {
		for (unsigned int i = 0; i < m_followers->count(); i++)
			((CCNode*)m_followers->objectAtIndex(i))->setScaleX(fScaleX);
	}
}

// @0x20cb90
void CCSpritePlus::setScaleY(float fScaleY) {
	CCSprite::setScaleY(fScaleY);
	if (m_hasFollower && m_followScale) {
		for (unsigned int i = 0; i < m_followers->count(); i++)
			((CCNode*)m_followers->objectAtIndex(i))->setScaleY(fScaleY);
	}
}

// @0x20d0d0
void CCSpritePlus::stopFollow() {
	if (m_followingSprite != nullptr) {
		m_followingSprite->removeFollower(this);
	}
}
