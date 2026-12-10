#include "SpriteAnimationManager.h"
#include "CCPartAnimSprite.h"
#include "ObjectManager.h"
#include "GameLevelManager.h"

USING_NS_CC;

// CCObjectType values 0/1/2 used below have no enumerator in the fork's CCObjectType:
// 0 = action, 1 = CCString frame name (part-anim), 2 = CCSpriteFrame / single frame

SpriteAnimationManager::SpriteAnimationManager()
{
	m_owner = nullptr;
	m_priorities = nullptr;
	m_animTypes = nullptr;
	m_sounds = nullptr;
	m_animateContainer = nullptr;
	m_animationContainer = nullptr;
}

SpriteAnimationManager::~SpriteAnimationManager()
{
	if (m_animationContainer)
		m_animationContainer->release();
	if (m_priorities)
		m_priorities->release();
	if (m_animTypes)
		m_animTypes->release();
	if (m_sounds)
		m_sounds->release();
	if (m_animateContainer)
		m_animateContainer->release();
}

SpriteAnimationManager* SpriteAnimationManager::createWithOwner(CCAnimatedSprite* owner, std::string type)
{
	SpriteAnimationManager* ret = new SpriteAnimationManager();
	if (ret->initWithOwner(owner, type)) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return nullptr;
}

bool SpriteAnimationManager::initWithOwner(CCAnimatedSprite* owner, std::string type)
{
	m_owner = owner;
	m_animationContainer = CCDictionary::create();
	m_animationContainer->retain();
	m_sounds = CCDictionary::create();
	m_sounds->retain();
	m_animateContainer = CCDictionary::create();
	m_animateContainer->retain();
	m_priorities = CCDictionary::create();
	m_priorities->retain();
	m_priorities->setObject(CCString::createWithFormat("%i", 99), "not_used");
	m_animTypes = CCDictionary::create();
	m_animTypes->retain();
	m_animTypes->setObject(CCString::createWithFormat("%i", 99), "not_used");
	m_queuedAnimation = "not_used";
	m_activeAnimation = "not_used";
	createAnimations(type);
	loadAnimations(type);
	return true;
}

void SpriteAnimationManager::doCleanup()
{
	m_animationContainer->removeAllObjects();
	release();
}

void SpriteAnimationManager::animationFinished()
{
	m_owner->animationFinished(m_activeAnimation.c_str());
}

int SpriteAnimationManager::getPrio(std::string name)
{
	CCString* prio = (CCString*)m_priorities->objectForKey(name);
	if (prio)
		return prio->intValue();
	return 99;
}

int SpriteAnimationManager::getAnimType(std::string name)
{
	return m_animTypes->valueForKey(name)->intValue();
}

void SpriteAnimationManager::overridePrio()
{
	m_activeAnimation = "not_used";
}

void SpriteAnimationManager::resetAnimState()
{
	m_activeAnimation = "not_used";
	m_queuedAnimation = "not_used";
}

void SpriteAnimationManager::playSound(std::string sound)
{
}

void SpriteAnimationManager::playSoundForAnimation(std::string name)
{
	CCString* sound = (CCString*)m_sounds->objectForKey(name);
	if (!sound)
		return;
	float delay = ((CCString*)m_sounds->objectForKey(CCString::createWithFormat("%s%s", name.c_str(), "delay")->getCString()))->floatValue();
	if (delay == 0.0f)
		playSound(sound->getCString());
}

void SpriteAnimationManager::storeSoundForAnimation(CCString* sound, std::string name, float delay)
{
	m_sounds->setObject(sound, name);
	// the binary stores the delay under the same key, replacing the sound
	m_sounds->setObject(CCString::createWithFormat("%f", delay), name);
}

// @0x1f4430
void SpriteAnimationManager::storeAnimation(CCAnimate* animation, CCAnimate* action, std::string name, int prio, spriteMode mode, CCSpriteFrame* firstFrame)
{
	m_animateContainer->setObject(animation, name);
	m_animationContainer->setObject(action, name);
	m_animationContainer->setObject(firstFrame, CCString::createWithFormat("%s_first", name.c_str())->getCString());
	m_animTypes->setObject(CCString::createWithFormat("%i", mode), name.c_str());
	m_priorities->setObject(CCString::createWithFormat("%i", prio), name.c_str());
}

void SpriteAnimationManager::queueAnimation(std::string name)
{
	if (getPrio(name) <= getPrio(m_queuedAnimation.c_str()))
		m_queuedAnimation = name;
}

void SpriteAnimationManager::runQueuedAnimation()
{
	if (m_queuedAnimation == "not_used")
		return;
	executeAnimation(m_queuedAnimation.c_str());
	m_queuedAnimation = "not_used";
}

void SpriteAnimationManager::finishAnimation(std::string name)
{
	if (m_queuedAnimation == name)
		m_queuedAnimation = "not_used";
	if (m_activeAnimation == name)
		runQueuedAnimation();
}

void SpriteAnimationManager::runAnimation(std::string name)
{
	if (m_activeAnimation == name)
		return;
	if (getPrio(name) > getPrio(m_activeAnimation.c_str())) {
		queueAnimation(name);
	} else {
		queueAnimation(m_activeAnimation.c_str());
		executeAnimation(name);
	}
}

void SpriteAnimationManager::executeAnimation(std::string name)
{
	if (m_activeAnimation == name)
		return;
	m_owner->getSprite()->stopAllActions();
	m_activeAnimation = name;
	playSoundForAnimation(name);

	CCObject* animation = m_animationContainer->objectForKey(name);
	if (animation->getObjType() != (CCObjectType)0) {
		// single frame: the stored object is a CCSpriteFrame or a CCString frame name
		int mode = getAnimType(name);
		m_owner->willPlayAnimation();
		m_owner->switchToMode((spriteMode)mode);
		m_owner->getSprite()->setDisplayFrame((CCSpriteFrame*)animation);
		return;
	}

	spriteMode previousMode = m_owner->getActiveSpriteMode();
	int mode = getAnimType(name);
	m_owner->willPlayAnimation();
	m_owner->switchToMode((spriteMode)mode);
	if (previousMode != m_owner->getActiveSpriteMode() || name == "spawn") {
		CCObject* firstFrame = m_animationContainer->objectForKey(CCString::createWithFormat("%s_first", name.c_str())->getCString());
		if (firstFrame->getObjType() == (CCObjectType)2 || firstFrame->getObjType() == (CCObjectType)1)
			m_owner->getSprite()->setDisplayFrame((CCSpriteFrame*)firstFrame);
	}
	((CCAction*)animation)->setTag(1);
	m_owner->getSprite()->runAction((CCAction*)animation);
}

// @0x1f5510
void SpriteAnimationManager::stopAnimations()
{
	overridePrio();
	if (m_owner->getAnimatedSprite())
		m_owner->getAnimatedSprite()->stopAllActions();
	if (m_owner->getNormalSprite())
		m_owner->getNormalSprite()->stopAllActions();
}

// @0x1f63c0
void SpriteAnimationManager::offsetCurrentAnimation(float offset)
{
	CCActionInterval* action = (CCActionInterval*)m_owner->getSprite()->getActionByTag(1);
	if (!action)
		return;
	if (action->getM_bFirstTick())
		action->step(0.0f);
	action->step(offset);
}

// @0x1f43c0
void SpriteAnimationManager::updateAnimationSpeed(float speed)
{
	m_speed = speed;
	if (!m_animateContainer)
		return;
	CCDictElement* element;
	CCDICT_FOREACH(m_animateContainer, element) {
		CCObject* obj = element->getObject();
		if (obj->getObjType() == (CCObjectType)0)
			((CCAction*)obj)->setSpeedMod(speed);
	}
}

void SpriteAnimationManager::loadAnimations(std::string type)
{
	CCAnimationCache* cache = CCAnimationCache::sharedAnimationCache();
	CCDictionary* animations = (CCDictionary*)ObjectManager::instance()->getDefinition(type.c_str())->objectForKey("animations");
	CCArray* keys = animations->allKeys();
	for (unsigned int i = 0; i < keys->count(); i++) {
		CCString* key = (CCString*)keys->objectAtIndex(i);
		CCDictionary* animDict = (CCDictionary*)animations->objectForKey(key->getCString());
		int prio = animDict->valueForKey("prio")->intValue();
		bool looped = animDict->valueForKey("looped")->boolValue();
		bool usesParts = animDict->valueForKey("usesParts")->boolValue();
		bool dontPlayNext = animDict->valueForKey("dontPlayNext")->boolValue();
		CCString* sound = (CCString*)animDict->objectForKey("sound");
		if (sound && std::string(sound->getCString()) != std::string("0"))
			storeSoundForAnimation(sound, key->getCString(), ((CCString*)animDict->objectForKey("soundDelay"))->floatValue());

		spriteMode mode = usesParts ? kSpriteModeAnimated : kSpriteModeNormal;
		CCAnimation* animation = cache->animationByName(CCString::createWithFormat("%s_%s", type.c_str(), key->getCString())->getCString());

		CCObject* animate;
		CCObject* action;
		CCSpriteFrame* firstFrame;
		if (animDict->objectForKey("singleFrame")) {
			// createAnimations stored the frame itself under this name, not a CCAnimation
			animation->setObjType((CCObjectType)2);
			firstFrame = (CCSpriteFrame*)animation;
			animate = animation;
			action = animation;
		} else {
			CCSpriteFrame* frame = (CCSpriteFrame*)animation->getFrames()->objectAtIndex(0);
			if (frame && dynamic_cast<CCAnimationFrame*>(frame))
				frame = ((CCAnimationFrame*)frame)->getSpriteFrame();
			firstFrame = frame;

			CCAnimate* anim = CCAnimate::create(animation);
			anim->setObjType((CCObjectType)0);
			CCActionInterval* run = anim;
			if (looped)
				run = CCRepeatForever::create(anim);
			else if (!dontPlayNext)
				run = CCSequence::create(anim, CCCallFunc::create(this, callfunc_selector(SpriteAnimationManager::animationFinished)), NULL);
			run->setObjType((CCObjectType)0);
			animate = anim;
			action = run;
		}
		storeAnimation((CCAnimate*)animate, (CCAnimate*)action, key->getCString(), prio, mode, firstFrame);
	}
}

void SpriteAnimationManager::createAnimations(std::string type)
{
	if (ObjectManager::instance()->animLoaded(type.c_str()))
		return;
	ObjectManager::instance()->setLoaded(type.c_str());

	CCAnimationCache* cache = CCAnimationCache::sharedAnimationCache();
	CCDictionary* animations = (CCDictionary*)ObjectManager::instance()->getDefinition(type.c_str())->objectForKey("animations");
	CCArray* keys = animations->allKeys();
	for (unsigned int i = 0; i < keys->count(); i++) {
		std::string key = ((CCString*)keys->objectAtIndex(i))->getCString();
		CCDictionary* animDict = (CCDictionary*)animations->objectForKey(key);
		CCString* delayStr = (CCString*)animDict->objectForKey("delay");
		float delay = delayStr ? delayStr->floatValue() : 0.0f;
		CCArray* frames = CCArray::create();
		CCString* usesPartsStr = (CCString*)animDict->objectForKey("usesParts");
		bool usesParts = usesPartsStr ? usesPartsStr->boolValue() : false;

		CCString* animFrameName = (CCString*)animDict->objectForKey("animFrameName");
		std::string frameName;
		if (animFrameName)
			frameName = animFrameName->getCString();
		else
			frameName = CCString::createWithFormat("%s_%s", type.c_str(), key.c_str())->getCString();

		if (animDict->objectForKey("singleFrame")) {
			std::string single = ((CCString*)animDict->objectForKey("singleFrame"))->getCString();
			CCObject* frame;
			if (!usesParts) {
				frame = CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(single.c_str());
				frame->setObjType((CCObjectType)2);
			} else {
				frame = CCString::create(single.c_str());
				frame->setObjType((CCObjectType)1);
			}
			// the frame itself is stored in the animation cache, not a CCAnimation
			cache->addAnimation((CCAnimation*)frame, CCString::createWithFormat("%s_%s", type.c_str(), key.c_str())->getCString());
			continue;
		}

		// the binary has separate copies of each loop for usesParts / !usesParts
		if (!((CCString*)animDict->objectForKey("other"))->boolValue()) {
			int frameCount = ((CCString*)animDict->objectForKey("frames"))->intValue();
			for (int j = 1; j <= frameCount; j++) {
				if (usesParts) {
					CCString* frame = CCString::createWithFormat("%s_%03d.png", frameName.c_str(), j);
					frame->setObjType((CCObjectType)1);
					frames->addObject(frame);
				} else {
					CCSpriteFrame* frame = CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(CCString::createWithFormat("%s_%03d.png", frameName.c_str(), j)->getCString());
					frame->setObjType((CCObjectType)2);
					frames->addObject(frame);
				}
			}
		} else {
			std::string framesStr = ((CCString*)animDict->objectForKey("frames"))->getCString();
			CCArray* frameIDs = splitToCCArray(framesStr.c_str(), " ");
			for (unsigned int j = 0; j < frameIDs->count(); j++) {
				int id = ((CCString*)frameIDs->objectAtIndex(j))->intValue();
				if (usesParts) {
					CCString* frame = CCString::createWithFormat("%s_%03d.png", frameName.c_str(), id);
					frame->setObjType((CCObjectType)1);
					frames->addObject(frame);
				} else {
					CCSpriteFrame* frame = CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(CCString::createWithFormat("%s_%03d.png", frameName.c_str(), id)->getCString());
					frame->setObjType((CCObjectType)2);
					frames->addObject(frame);
				}
			}
		}
		cache->addAnimation(CCAnimation::createWithSpriteFrames(frames, delay), CCString::createWithFormat("%s_%s", type.c_str(), key.c_str())->getCString());
	}
}
