#include "CCPartAnimSprite.h"
#include "CCSpritePart.h"
#include "CCAnimateFrameCache.h"

USING_NS_CC;

CCPartAnimSprite::CCPartAnimSprite()
{
	m_spritePartIDs = nullptr;
	m_spriteFrame = nullptr;
	m_hasChanged = false;
	m_spriteParts = nullptr;
}

CCPartAnimSprite::~CCPartAnimSprite()
{
	if (m_spriteParts)
		m_spriteParts->release();
	if (m_spritePartIDs)
		m_spritePartIDs->release();
	if (m_spriteFrame)
		m_spriteFrame->release();
}

CCPartAnimSprite* CCPartAnimSprite::createWithAnimDesc(char const* file, CCTexture2D* texture)
{
	CCPartAnimSprite* ret = new CCPartAnimSprite();
	if (ret->initWithAnimDesc(file, texture)) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return nullptr;
}

bool CCPartAnimSprite::initWithAnimDesc(char const* file, CCTexture2D* texture)
{
	if (!CCSprite::initWithTexture(texture, CCRectZero))
		return false;

	m_spriteParts = CCArray::create();
	m_spriteParts->retain();
	m_spritePartIDs = CCDictionary::create();
	m_spritePartIDs->retain();

	CCDictionary* animDesc = CCAnimateFrameCache::sharedSpriteFrameCache()->addSpriteFramesWithFile(file);
	m_hasChanged = true;

	CCDictionary* usedTextures = (CCDictionary*)animDesc->objectForKey("usedTextures");
	for (unsigned int i = 0; i < usedTextures->count(); i++) {
		CCDictionary* textureDict = (CCDictionary*)usedTextures->objectForKey(CCString::createWithFormat("texture_%i", i)->getCString());
		CCString* textureName = (CCString*)textureDict->objectForKey("texture");
		int tag = ((CCString*)textureDict->objectForKey("tag"))->intValue();

		CCSpritePart* part;
		if (textureName->isEqual(CCString::create("0")))
			part = CCSpritePart::create(texture);
		else
			part = CCSpritePart::createWithSpriteFrameName(textureName->getCString());
		part->setTag(tag);

		if (textureDict->objectForKey("customID"))
			m_spritePartIDs->setObject(part, ((CCString*)textureDict->objectForKey("customID"))->getCString());

		m_spriteParts->addObject(part);
		addChild(part, 0, tag);
		part->setVisible(false);
	}
	return true;
}

void CCPartAnimSprite::setScaleX(float scaleX)
{
	CCSprite::setScaleX(scaleX);
	m_hasChanged = true;
}

void CCPartAnimSprite::setScaleY(float scaleY)
{
	CCSprite::setScaleY(scaleY);
	m_hasChanged = true;
}

void CCPartAnimSprite::setScale(float scale)
{
	CCSprite::setScale(scale);
	m_hasChanged = true;
}

void CCPartAnimSprite::setBlendFunc(ccBlendFunc blendFunc)
{
	m_sBlendFunc = blendFunc;
	CCObject* obj;
	CCARRAY_FOREACH(getChildren(), obj) {
		((CCSprite*)obj)->setBlendFunc(blendFunc);
	}
}

void CCPartAnimSprite::setDisplayFrame(CCSpriteFrame* frame)
{
	if (frame == m_spriteFrame)
		return;
	if (m_spriteFrame)
		m_spriteFrame->release();
	m_spriteFrame = frame;
	frame->retain();

	// the "frame" is really a CCString holding the frame name (see SpriteAnimationManager::createAnimations)
	CCArray* descriptions = CCAnimateFrameCache::sharedSpriteFrameCache()->spriteFrameByName(((CCString*)frame)->getCString());
	if (descriptions) {
		ccArray* data = descriptions->data;
		int count = data->num;
		for (int i = 0; i < count; i++) {
			frameValues values;
			((SpriteDescription*)data->arr[i])->getTransformValues(&values);
			transformSprite(values);
		}
		if (m_spriteParts && m_spriteParts->count()) {
			CCObject* obj;
			CCARRAY_FOREACH(m_spriteParts, obj) {
				((CCSpritePart*)obj)->hideInactive();
			}
		}
	}
	m_hasChanged = true;
}

bool CCPartAnimSprite::isFrameDisplayed(CCSpriteFrame* frame)
{
	return frame->isEqual(m_spriteFrame);
}

CCSpriteFrame* CCPartAnimSprite::displayFrame()
{
	return m_spriteFrame;
}

// @0x1dcc50
CCArray* CCPartAnimSprite::getSpriteContainer() const
{
	return m_spriteParts;
}

void CCPartAnimSprite::setColor(ccColor3B color)
{
	CCSprite::setColor(color);
	CCObject* obj;
	CCARRAY_FOREACH(getChildren(), obj) {
		((CCSprite*)obj)->setColor(color);
	}
}

void CCPartAnimSprite::setFlipX(bool flipX)
{
	// the binary converts the bool through unsigned int -> float, so the scale becomes 0 or 1
	if (isFlipX() != flipX)
		setScaleX((float)(unsigned int)!isFlipX());
	CCSprite::setFlipX(flipX);
	m_hasChanged = true;
}

void CCPartAnimSprite::setFlipY(bool flipY)
{
	// unconditional, unlike setFlipX; same unsigned int -> float conversions as the binary
	setScaleY((float)(unsigned int)!(float)(unsigned int)isFlipY());
	CCSprite::setFlipY(flipY);
	m_hasChanged = true;
}

CCSprite* CCPartAnimSprite::getSpriteForKey(char const* key)
{
	return (CCSprite*)m_spritePartIDs->objectForKey(key);
}

void CCPartAnimSprite::changeTextureOfID(char const* id, char const* frame)
{
	CCSpritePart* part = (CCSpritePart*)m_spritePartIDs->objectForKey(id);
	if (part) {
		if (frame)
			part->updateDisplayFrame(frame);
		else
			part->resetTextureRect();
	}
}

int CCPartAnimSprite::countParts()
{
	return getChildren()->count();
}

void CCPartAnimSprite::dirtify()
{
	CCObject* obj;
	CCARRAY_FOREACH(getChildren(), obj) {
		((CCSprite*)obj)->setDirty(true);
	}
}

void CCPartAnimSprite::transformSprite(frameValues values)
{
	CCSpritePart* part = (CCSpritePart*)m_spriteParts->objectAtIndex(values.tag);
	part->stopAllActions();
	part->setPosition(values.position * 1.0f);
	part->setScaleX(values.scale.x);
	part->setScaleY(values.scale.y);
	part->setRotation(values.rotation);
	part->setFlipX(values.flipped.x != 0.0f);
	part->setFlipY(values.flipped.y != 0.0f);
	if (values.usesCustomTag)
		part->setDisplayFrame(values.texture);
	if (part->getZOrder() != values.zValue)
		reorderChild(part, values.zValue);
	part->setVisible(true);
	part->setBeingUsed(true);
}

// @0x1dcfa0
void CCPartAnimSprite::setOpacity(GLubyte opacity)
{
	CCSprite::setOpacity(opacity);
	if (getChildren() && getChildren()->count()) {
		CCObject* obj;
		CCARRAY_FOREACH(getChildren(), obj) {
			((CCSprite*)obj)->setOpacity(opacity);
		}
	}
}

// @0x1dddd0
void CCPartAnimSprite::tweenSpriteTo(frameValues values, float duration)
{
	CCSpritePart* part = (CCSpritePart*)m_spriteParts->objectAtIndex(values.tag);
	part->stopAllActions();
	CCMoveTo* move = CCMoveTo::create(duration, values.position);
	CCScaleTo* scale = CCScaleTo::create(duration, values.scale.x, values.scale.y);
	CCRotateTo* rotate = CCRotateTo::create(duration, values.rotation);
	part->runAction(move);
	part->runAction(scale);
	part->runAction(rotate);
	part->setFlipX(values.flipped.x != 0.0f);
	part->setFlipY(values.flipped.y != 0.0f);
	if (values.usesCustomTag)
		part->setDisplayFrame(values.texture);
	if (part->getZOrder() != values.zValue)
		reorderChild(part, values.zValue);
	part->setVisible(true);
	part->setBeingUsed(true);
}

// @0x1ddf40
void CCPartAnimSprite::tweenToFrame(CCSpriteFrame* frame, float duration)
{
	if (!m_spriteFrame) {
		setDisplayFrame(frame);
		return;
	}
	// the "frame" is really a CCString holding the frame name (see setDisplayFrame)
	std::string name = ((CCString*)frame)->getCString();
	CCArray* descriptions = CCAnimateFrameCache::sharedSpriteFrameCache()->spriteFrameByName(name.c_str());
	if (descriptions) {
		ccArray* data = descriptions->data;
		for (int i = 0; i < (int)data->num; i++) {
			frameValues values;
			((SpriteDescription*)data->arr[i])->getTransformValues(&values);
			tweenSpriteTo(values, duration);
		}
		if (m_spriteParts && m_spriteParts->count()) {
			CCObject* obj;
			CCARRAY_FOREACH(m_spriteParts, obj) {
				((CCSpritePart*)obj)->hideInactive();
			}
		}
	}
	m_hasChanged = true;
}
