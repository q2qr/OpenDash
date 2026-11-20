#include "CCAnimatedSprite.h"
#include "CCPartAnimSprite.h"
#include "SpriteAnimationManager.h"
#include "ObjectManager.h"

USING_NS_CC;

CCAnimatedSprite::CCAnimatedSprite()
{
	m_animManager = nullptr;
	m_sprite = nullptr;
	m_normalSprite = nullptr;
	m_animatedSprite = nullptr;
	m_activeSpriteMode = kSpriteModeNone;
	m_delegate = nullptr;
}

CCAnimatedSprite::~CCAnimatedSprite()
{
	if (m_animatedSprite)
		m_animatedSprite->stopAllActions();
	if (m_normalSprite)
		m_normalSprite->stopAllActions();
	m_animManager->doCleanup();
	m_animManager = nullptr;
}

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

bool CCAnimatedSprite::initWithType(char const* type)
{
	CCDictionary* definition = ObjectManager::instance()->getDefinition(type);
	std::string sheet = ((CCString*)definition->objectForKey("spriteSheet"))->getCString();
	sheet += ".png";
	CCTexture2D* texture = CCTextureCache::sharedTextureCache()->addImage(sheet.c_str());
	if (!CCSprite::initWithTexture(texture, CCRect(0, 0, 0, 0)))
		return false;
	m_type = "";
	loadType(type);
	return true;
}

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

void CCAnimatedSprite::setOpacity(GLubyte opacity)
{
	if (m_normalSprite)
		m_normalSprite->setOpacity(opacity);
	CCSprite::setOpacity(opacity);
}

void CCAnimatedSprite::animationFinished(char const* animation)
{
	if (m_delegate)
		m_delegate->animationFinished(animation);
}

void CCAnimatedSprite::animationFinishedO(CCObject* animation)
{
	animationFinished(((CCString*)animation)->getCString());
}
