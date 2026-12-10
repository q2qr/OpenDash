#include "CCAnimatedSprite.h"
#include "CCPartAnimSprite.h"
#include "SpriteAnimationManager.h"
#include "ObjectManager.h"

USING_NS_CC;

// inlined into createWithType @0x1d6380
CCAnimatedSprite::CCAnimatedSprite()
{
	m_animManager = nullptr;
	m_sprite = nullptr;
	m_normalSprite = nullptr;
	m_animatedSprite = nullptr;
	m_activeSpriteMode = kSpriteModeNone;
	m_delegate = nullptr;
}

// @0x1d5770
CCAnimatedSprite::~CCAnimatedSprite()
{
	if (m_animatedSprite)
		m_animatedSprite->stopAllActions();
	if (m_normalSprite)
		m_normalSprite->stopAllActions();
	m_animManager->doCleanup();
	m_animManager = nullptr;
}

// @0x1d6380
CCAnimatedSprite* CCAnimatedSprite::createWithType(char const* type)
{
	CCAnimatedSprite* ret = new CCAnimatedSprite();
	if (ret->initWithType(type)) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return nullptr;
}

// @0x1d61b0
bool CCAnimatedSprite::initWithType(char const* type)
{
	CCDictionary* definition = ObjectManager::instance()->getDefinition(type);
	std::string sheet = definition->valueForKey("spriteSheet")->getCString();
	sheet += ".png";
	CCTexture2D* texture = CCTextureCache::sharedTextureCache()->addImage(sheet.c_str());
	if (!CCSprite::initWithTexture(texture, CCRect(0, 0, 0, 0)))
		return false;
	m_type = "";
	loadType(type);
	return true;
}

// @0x1d59e0
void CCAnimatedSprite::loadType(char const* type)
{
	// m_type is compared but never assigned here, so this only returns early for ""
	if (m_type == std::string(type))
		return;
	cleanupSprite();

	CCDictionary* definition = ObjectManager::instance()->getDefinition(type);
	std::string sheet = ((CCString*)definition->objectForKey("spriteSheet"))->getCString();
	sheet += ".png";
	CCTexture2D* texture = CCTextureCache::sharedTextureCache()->addImage(sheet.c_str());

	CCString* useFBF = (CCString*)definition->objectForKey("useFBF");
	CCString* usePA = (CCString*)definition->objectForKey("usePA");
	bool fbf = useFBF ? useFBF->boolValue() : false;
	bool pa = usePA ? usePA->boolValue() : false;

	m_defaultAnimation = ((CCString*)definition->objectForKey("defaultAnimation"))->getCString();

	if (fbf) {
		m_normalSprite = CCSprite::createWithTexture(texture, CCRect(0, 0, 0, 0));
		m_normalSprite->setPosition(CCPoint(getContentSize().width * 0.5f, getContentSize().height * 0.5f));
		addChild(m_normalSprite);
		m_activeSpriteMode = kSpriteModeNormal;
		m_sprite = m_normalSprite;
	}
	if (pa) {
		m_animatedSprite = CCPartAnimSprite::createWithAnimDesc(definition->valueForKey("animDesc")->getCString(), texture);
		m_animatedSprite->setPosition(CCPoint(getContentSize().width * 0.5f, getContentSize().height * 0.5f));
		addChild(m_animatedSprite);
		m_sprite = m_animatedSprite;
	}
	m_activeSpriteMode = kSpriteModeNone;

	m_animManager = SpriteAnimationManager::createWithOwner(this, type);
	m_animManager->retain();

	if (m_animatedSprite)
		m_animatedSprite->setVisible(false);
	if (m_normalSprite)
		m_normalSprite->setVisible(false);
	setVisible(true);

	m_animManager->runAnimation(m_defaultAnimation.c_str());
}

// @0x1d5910
void CCAnimatedSprite::cleanupSprite()
{
	if (m_animatedSprite)
		m_animatedSprite->cleanup();
	if (m_normalSprite)
		m_normalSprite->cleanup();
	if (m_animManager)
		m_animManager->doCleanup();
	if (m_normalSprite)
		m_normalSprite->removeFromParentAndCleanup(true);
	if (m_animatedSprite)
		m_animatedSprite->removeFromParentAndCleanup(true);
	m_activeSpriteMode = kSpriteModeNone;
	m_animManager = nullptr;
	m_normalSprite = nullptr;
	m_animatedSprite = nullptr;
	m_sprite = nullptr;
}

// @0x1d6480
void CCAnimatedSprite::switchToMode(spriteMode mode)
{
	if (m_activeSpriteMode == mode)
		return;
	m_sprite->stopAllActions();
	m_sprite->setVisible(false);
	if (mode == kSpriteModeNormal) {
		if (m_normalSprite) {
			m_normalSprite->setColor(m_sprite->getColor());
			m_normalSprite->setFlipX(m_sprite->isFlipX());
			m_sprite = m_normalSprite;
		}
	} else {
		m_animatedSprite->setColor(m_sprite->getColor());
		m_animatedSprite->setFlipX(m_sprite->isFlipX());
		m_sprite = m_animatedSprite;
	}
	m_sprite->stopAllActions();
	m_sprite->setVisible(true);
	m_activeSpriteMode = mode;
}

// @0x1d55d0
void CCAnimatedSprite::setOpacity(GLubyte opacity)
{
	if (m_normalSprite)
		m_normalSprite->setOpacity(opacity);
	CCSprite::setOpacity(opacity);
}

// @0x1d5590
void CCAnimatedSprite::animationFinished(char const* animation)
{
	if (m_delegate)
		m_delegate->animationFinished(animation);
}

// @0x1d5650
void CCAnimatedSprite::animationFinishedO(CCObject* animation)
{
	animationFinished(((CCString*)animation)->getCString());
}

// @0x1d6600
void CCAnimatedSprite::runAnimation(std::string name)
{
	m_animManager->runAnimation(name);
}

// @0x1d6760
void CCAnimatedSprite::runAnimationForced(std::string name)
{
	m_animManager->overridePrio();
	m_animManager->runAnimation(name);
}

// @0x1d6810
void CCAnimatedSprite::willPlayAnimation()
{
	stopActionByTag(1);
	m_activeTween = "";
}

// @0x1d66a0
void CCAnimatedSprite::tweenToAnimationFinished()
{
	runAnimation(m_activeTween);
	m_activeTween = "";
}

// @0x1d6870
void CCAnimatedSprite::tweenToAnimation(std::string name, float duration)
{
	if (m_animManager->getAnimType(name) != kSpriteModeAnimated)
		return;
	if (std::string(name) == std::string(m_activeTween) && getActionByTag(1))
		return;
	m_animManager->stopAnimations();
	stopActionByTag(1);
	CCObject* animation = m_animManager->getAnimationContainer()->objectForKey(name);
	if (!animation)
		return;
	CCObject* frame = animation;
	if (animation->getObjType() == (CCObjectType)0)
		frame = m_animManager->getAnimationContainer()->objectForKey(CCString::createWithFormat("%s_first", name.c_str())->getCString());
	m_animatedSprite->tweenToFrame((CCSpriteFrame*)frame, duration);
	m_activeTween = name;
	CCSequence* seq = CCSequence::create(CCDelayTime::create(duration), CCCallFunc::create(this, callfunc_selector(CCAnimatedSprite::tweenToAnimationFinished)), NULL);
	seq->setTag(1);
	runAction(seq);
}

// @0x1d6c40
void CCAnimatedSprite::setColor(ccColor3B color)
{
	if (m_normalSprite)
		m_normalSprite->setColor(color);
	if (m_animatedSprite)
		m_animatedSprite->setColor(color);
	CCSprite::setColor(color);
}
