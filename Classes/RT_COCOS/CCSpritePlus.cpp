// Decompiled by CallocGD: https://github.com/CallocGD/GD-2.205-Decompiled/blob/main/GD/code/src/CCSpritePlus.cpp
#include "CCSpritePlus.h"
USING_NS_CC;

// inlined into createWithSpriteFrame @0x1959b0
CCSpritePlus::CCSpritePlus() {
	m_followers = nullptr;
	m_followingSprite = nullptr;
	m_hasFollower = false;
}

// @0x1956f0
CCSpritePlus::~CCSpritePlus() {
	if (m_followers) m_followers->release();
}

// @0x195ac0
void CCSpritePlus::addFollower(CCNode* sprite) {
	m_hasFollower = true;
	if (m_followers == nullptr) {
		m_followers = CCArray::create();
		m_followers->retain();
	}
	m_followers->addObject(sprite);
}

// @0x1959b0
CCSpritePlus* CCSpritePlus::createWithSpriteFrame(CCSpriteFrame* frame) {
	CCSpritePlus* sprite = new CCSpritePlus();
	if (frame && sprite->initWithSpriteFrame(frame)) {
		sprite->autorelease();
		return sprite;
	}
	CC_SAFE_DELETE(sprite);
	return nullptr;
}

// @0x195a80
CCSpritePlus* CCSpritePlus::createWithSpriteFrameName(const char* name) {
	return createWithSpriteFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(name));
}

// @0x195ba0
void CCSpritePlus::followSprite(CCSpritePlus* sprite) {
	m_followingSprite = sprite;
	sprite->addFollower(this);
}

// @0x1956b0
bool CCSpritePlus::initWithSpriteFrameName(char const* name) {
	m_objType = CCObjectType::GameObject;
	return CCSprite::initWithSpriteFrameName(name);
}

// @0x195b30
void CCSpritePlus::removeFollower(CCNode* sprite) {
	if (m_followers != nullptr) {
		m_followers->removeObject(sprite, true);
		if (m_followers->count() == 0) {
			m_hasFollower = false;
		}
	}
}

// @0x195830
void CCSpritePlus::setFlipX(bool value) {
	CCSprite::setFlipX(value);
	if (m_hasFollower) {
		for (unsigned int i = 0; i < m_followers->count(); i++) {
			static_cast<CCSprite*>(m_followers->objectAtIndex(i))->CCSprite::setFlipX(value);
		}
	}
}

// @0x1957b0
void CCSpritePlus::setFlipY(bool value) {
	CCSprite::setFlipY(value);
	if (m_hasFollower) {
		for (unsigned int i = 0; i < m_followers->count(); i++) {
			static_cast<CCSprite*>(m_followers->objectAtIndex(i))->CCSprite::setFlipY(value);
		}
	}
}

// @0x195930
void CCSpritePlus::setPosition(CCPoint const& pos) {
	CCSprite::setPosition(pos);
	if (m_hasFollower) {
		for (unsigned int i = 0; i < m_followers->count(); i++) {
			static_cast<CCSprite*>(m_followers->objectAtIndex(i))->setPosition(pos);
		}
	}
}

// @0x1958b0
void CCSpritePlus::setRotation(float fRotation) {
	CCSprite::setRotation(fRotation);
	if (m_hasFollower) {
		for (unsigned int i = 0; i < m_followers->count(); i++) {
			static_cast<CCSprite*>(m_followers->objectAtIndex(i))->setRotation(fRotation);
		}
	}
}

// @0x195620
void CCSpritePlus::setScale(float fScale) {
	CCSprite::setScale(fScale);
}

// @0x195680
void CCSpritePlus::setScaleX(float fScaleX) {
	CCSprite::setScaleX(fScaleX);
}

// @0x195650
void CCSpritePlus::setScaleY(float fScaleY) {
	CCSprite::setScaleY(fScaleY);
}

// @0x195bd0
void CCSpritePlus::stopFollow() {
	if (m_followingSprite != nullptr) {
		m_followingSprite->removeFollower(this);
	}
}
