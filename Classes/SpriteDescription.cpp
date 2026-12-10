#include "SpriteDescription.h"

USING_NS_CC;

SpriteDescription::SpriteDescription()
{
	m_rotation = 0.0f;
	m_zValue = 0;
	m_tag = 0;
	m_usesCustomTag = false;
	m_texture = nullptr;
}

SpriteDescription::~SpriteDescription()
{
	if (m_texture)
		m_texture->release();
}

SpriteDescription* SpriteDescription::createDescription(DS_Dictionary* dict)
{
	SpriteDescription* ret = new SpriteDescription();
	if (ret->initDescription(dict)) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return nullptr;
}

SpriteDescription* SpriteDescription::createDescription(CCDictionary* dict)
{
	SpriteDescription* ret = new SpriteDescription();
	if (ret->initDescription(dict)) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return nullptr;
}

// @0x1d7120
bool SpriteDescription::initDescription(DS_Dictionary* dict)
{
	m_position = dict->getVec2ForKey("position");
	m_flipped = dict->getVec2ForKey("flipped");
	m_scale = dict->getVec2ForKey("scale");
	m_rotation = (float)atof(dict->getStringForKey("rotation").c_str());
	m_zValue = atoi(dict->getStringForKey("zValue").c_str());
	m_tag = atoi(dict->getStringForKey("tag").c_str());
	m_usesCustomTag = atoi(dict->getStringForKey("usesCustomTag").c_str()) != 0;
	if (m_usesCustomTag) {
		m_texture = CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(dict->getStringForKey("texture").c_str());
		m_texture->retain();
	}
	return true;
}

bool SpriteDescription::initDescription(CCDictionary* dict)
{
	m_position = CCPointFromString(((CCString*)dict->objectForKey("position"))->getCString());
	m_flipped = CCPointFromString(((CCString*)dict->objectForKey("flipped"))->getCString());
	m_scale = CCPointFromString(((CCString*)dict->objectForKey("scale"))->getCString());
	m_rotation = ((CCString*)dict->objectForKey("rotation"))->floatValue();
	m_zValue = ((CCString*)dict->objectForKey("zValue"))->intValue();
	m_tag = ((CCString*)dict->objectForKey("tag"))->intValue();
	m_usesCustomTag = ((CCString*)dict->objectForKey("usesCustomTag"))->boolValue();
	if (m_usesCustomTag) {
		std::string texture = ((CCString*)dict->objectForKey("texture"))->getCString();
		m_texture = CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(texture.c_str());
		m_texture->retain();
	}
	return true;
}

void SpriteDescription::getTransformValues(frameValues* values)
{
	values->position = m_position;
	values->scale = m_scale;
	values->flipped = m_flipped;
	values->rotation = m_rotation;
	values->zValue = m_zValue;
	values->tag = m_tag;
	values->usesCustomTag = m_usesCustomTag;
	values->texture = m_texture;
}
