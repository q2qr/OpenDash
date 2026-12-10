#include "AnimatedGameObject.h"
#include "CCAnimatedSprite.h"
#include "SpriteAnimationManager.h"
#include "CCPartAnimSprite.h"
#include "CCSpritePart.h"
#include "GameManager.h"
USING_NS_CC;

// inlined into create @0x32cc70
AnimatedGameObject::AnimatedGameObject() {
	m_animatedSprite = nullptr;
	m_childSprite = nullptr;
}

// @0x32a8f0
AnimatedGameObject::~AnimatedGameObject() {
}

// @0x32cc70
AnimatedGameObject* AnimatedGameObject::create(int key) {
	AnimatedGameObject* obj = new AnimatedGameObject();
	if (obj->init(key)) {
		obj->autorelease();
		return obj;
	}
	delete obj;
	return nullptr;
}

// @0x32cac0
bool AnimatedGameObject::init(int key) {
	m_objectKey = key;
	const char* type;
	switch (key) {
	case 918: type = "GJBeast01"; break;
	case 919: type = "BlackSludge"; break;
	case 1327: type = "GJBeast02"; break;
	case 1328: type = "GJBeast03"; break;
	default: return false;
	}
	m_animatedSprite = CCAnimatedSprite::createWithType(type);
	m_animatedSprite->getAnimManager()->stopAnimations();
	m_animatedSprite->setDelegate(this);
	if (!GameObject::initWithTexture(m_animatedSprite->getTexture()))
		return false;
	setupAnimatedSize(key);
	addChild(m_animatedSprite);
	CCSize size = getContentSize();
	m_animatedSprite->setPosition(CCPoint(size.width * 0.5f, size.height * 0.5f));
	m_isAnimated = true;
	setupChildSprites();
	return true;
}

// @0x32c900
void AnimatedGameObject::setupAnimatedSize(int key) {
	float width = 10.0f;
	float height = 10.0f;
	switch (key) {
	case 918:
		m_radius = 24.0f;
		m_useCustomEditorHitbox = true;
		m_customHitBox = CCSize(60.0f, 60.0f);
		width = 48.0f;
		height = 48.0f;
		break;
	case 919:
		width = 25.0f;
		height = 6.0f;
		break;
	case 1327:
		m_useCustomEditorHitbox = true;
		m_customHitBox = CCSize(30.0f, 25.0f);
		width = 8.0f;
		height = 8.0f;
		break;
	case 1328:
		m_useCustomEditorHitbox = true;
		m_customHitBox = CCSize(30.0f, 50.0f);
		width = 8.0f;
		height = 15.0f;
		break;
	}
	unk_0x230 = m_customScale * width;
	unk_0x234 = m_customScale * height;
	setContentSize(CCSize(width, height));
}

// @0x32c3a0
void AnimatedGameObject::setupChildSprites() {
	const char* glowFrame;
	switch (m_objectKey) {
	case 918: {
		m_childSprite = CCSprite::create();
		m_animatedSprite->addChild(m_childSprite, -1);
		CCArray* parts = m_animatedSprite->getAnimatedSprite()->getSpriteContainer();
		for (unsigned int i = 0; i < parts->count(); i++) {
			CCSpritePlus* part = (CCSpritePlus*)parts->objectAtIndex(i);
			CCSprite* glow = CCSprite::createWithSpriteFrameName(i == 1 ? "GJBeast01_01_glow_001.png" : "GJBeast01_02_glow_001.png");
			m_childSprite->addChild(glow, -1);
			part->addFollower(glow);
			glow->setRotation(part->getRotation());
			glow->setScaleX(part->getScaleX());
			glow->setScaleY(part->getScaleY());
			glow->setPosition(part->getPosition());
			if (i == 1) {
				m_lockColorAsChild = true;
				unk_0x27c = true;
				addCustomColorChild("GJBeast01_03_001.png");
				setDefaultSecondaryColorMode(1011);
				part->addChild(m_colorSprite, 1);
				CCSize size = part->getContentSize();
				m_colorSprite->setPosition(ccp(size.width * 0.5f, size.height * 0.5f));
				m_colorSprite->setPosition(CCPoint(size.width * 0.5f, size.height * 0.5f));
			}
		}
		return;
	}
	case 1327:
		glowFrame = "GJBeast02_01_glow_001.png";
		break;
	case 1328:
		glowFrame = "GJBeast03_01_glow_001.png";
		break;
	default:
		return;
	}

	m_childSprite = CCSprite::create();
	m_animatedSprite->addChild(m_childSprite, -1);
	CCArray* parts = m_animatedSprite->getAnimatedSprite()->getSpriteContainer();
	if (parts->count() <= 1)
		return;
	CCSpritePlus* part = (CCSpritePlus*)parts->objectAtIndex(1);
	CCSprite* glow = CCSprite::createWithSpriteFrameName(glowFrame);
	m_childSprite->addChild(glow, -1);
	part->addFollower(glow);
	part->setFollowScale(true);
	glow->setRotation(part->getRotation());
	glow->setScaleX(part->getScaleX());
	glow->setScaleY(part->getScaleY());
	glow->setPosition(part->getPosition());
	m_lockColorAsChild = true;
	unk_0x27c = true;
	m_colorSprite = (CCSprite*)parts->objectAtIndex(0);
	m_colorSprite->retain();
	createSpriteColor(2);
	setDefaultSecondaryColorMode(1011);
}

// @0x32c890
void AnimatedGameObject::updateChildSpriteColor(ccColor3B color) {
	if (!m_childSprite)
		return;
	CCArray* children = m_childSprite->getChildren();
	for (unsigned int i = 0; i < children->count(); i++)
		((CCSprite*)children->objectAtIndex(i))->setColor(color);
}

// @0x32ba80
void AnimatedGameObject::activateObject() {
	bool wasActive = m_isActive;
	GameObject::activateObject();
	if (m_isActive && !wasActive && !GameManager::sharedState()->getEditMode()) {
		m_animatedSprite->getAnimManager()->runAnimation(m_animatedSprite->getDefaultAnimation());
		m_animatedSprite->getAnimManager()->offsetCurrentAnimation(CCRANDOM_0_1());
	}
}

// @0x32b840
void AnimatedGameObject::deactivateObject(bool forceHide) {
	bool wasActive = m_isActive;
	GameObject::deactivateObject(forceHide);
	if (wasActive && !m_isActive && !GameManager::sharedState()->getEditMode())
		m_animatedSprite->getAnimManager()->stopAnimations();
}

// @0x32bbb0
void AnimatedGameObject::animationFinished(char const* animation) {
	float chance;
	switch (m_objectKey) {
	case 1327: chance = 0.75f; break;
	case 1328: chance = 0.9f; break;
	default: return;
	}
	if (std::string(animation) == "idle01" && CCRANDOM_0_1() > chance)
		m_animatedSprite->runAnimationForced("idle02");
	else
		m_animatedSprite->runAnimationForced("idle01");
}

// @0x32b560
void AnimatedGameObject::setObjectColor(ccColor3B const& color) {
	CCSprite::setColor(color);
	m_animatedSprite->setColor(color);
}

// @0x32b5d0
void AnimatedGameObject::setOpacity(GLubyte opacity) {
	GameObject::setOpacity(opacity);
	GLubyte op = getOpacity();
	m_animatedSprite->setOpacity(op);
	if (!m_childSprite)
		return;
	m_childSprite->setOpacity(op);
	CCArray* children = m_childSprite->getChildren();
	for (unsigned int i = 0; i < children->count(); i++)
		((CCSprite*)children->objectAtIndex(i))->setOpacity(op);
}
