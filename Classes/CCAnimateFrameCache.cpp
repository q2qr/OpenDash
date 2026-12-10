#include "CCAnimateFrameCache.h"
#include "SpriteDescription.h"
#include "ObjectManager.h"
#include "GameLevelManager.h"

USING_NS_CC;

static CCAnimateFrameCache* s_sharedAnimateFrameCache = nullptr;

CCAnimateFrameCache::~CCAnimateFrameCache()
{
	if (m_spriteDescriptions)
		m_spriteDescriptions->release();
	if (unk_0x1c)
		unk_0x1c->release();
	if (m_loadedFiles)
		m_loadedFiles->release();
}

CCAnimateFrameCache* CCAnimateFrameCache::sharedSpriteFrameCache()
{
	if (!s_sharedAnimateFrameCache) {
		s_sharedAnimateFrameCache = new CCAnimateFrameCache();
		s_sharedAnimateFrameCache->init();
	}
	return s_sharedAnimateFrameCache;
}

void CCAnimateFrameCache::purgeSharedSpriteFrameCache()
{
	if (s_sharedAnimateFrameCache) {
		s_sharedAnimateFrameCache->release();
		s_sharedAnimateFrameCache = nullptr;
	}
}

bool CCAnimateFrameCache::init()
{
	m_spriteDescriptions = CCDictionary::create();
	m_spriteDescriptions->retain();
	unk_0x1c = CCDictionary::create();
	unk_0x1c->retain();
	m_loadedFiles = CCDictionary::create();
	m_loadedFiles->retain();
	return true;
}

void CCAnimateFrameCache::removeSpriteFrames()
{
	m_spriteDescriptions->removeAllObjects();
	unk_0x1c->removeAllObjects();
	m_loadedFiles->removeAllObjects();
}

CCArray* CCAnimateFrameCache::spriteFrameByName(char const* name)
{
	return (CCArray*)m_spriteDescriptions->objectForKey(name);
}

CCDictionary* CCAnimateFrameCache::addDict(DS_Dictionary* dict, char const* name)
{
	CCDictionary* ret = CCDictionary::create();
	m_loadedFiles->setObject(ret, name);

	dict->stepIntoSubDictWithKey("animationContainer");
	int animCount = dict->getNumKeys();
	for (int i = 0; i < animCount; i++) {
		std::string key = dict->getKey(i);
		dict->stepIntoSubDictWithKey(key.c_str());
		CCArray* descriptions = CCArray::create();
		m_spriteDescriptions->setObject(descriptions, key);
		int spriteCount = dict->getNumKeys();
		for (int j = 0; j < spriteCount; j++) {
			std::string spriteKey = CCString::createWithFormat("sprite_%i", j)->getCString();
			dict->stepIntoSubDictWithKey(spriteKey.c_str());
			descriptions->addObject(SpriteDescription::createDescription(dict));
			dict->stepOutOfSubDict();
		}
		dict->stepOutOfSubDict();
	}
	dict->stepBackToRootSubDict();

	if (dict->stepIntoSubDictWithKey("usedTextures")) {
		CCDictionary* usedTextures = CCDictionary::create();
		ret->setObject(usedTextures, "usedTextures");
		int texCount = dict->getNumKeys();
		for (int i = 0; i < texCount; i++) {
			std::string key = dict->getKey(i);
			CCDictionary* texture = CCDictionary::create();
			usedTextures->setObject(texture, key);
			dict->stepIntoSubDictWithKey(key.c_str());
			texture->setObject(CCString::create(dict->getStringForKey("texture")), "texture");
			texture->setObject(CCString::create(dict->getStringForKey("tag")), "tag");
			std::string customID = dict->getStringForKey("customID");
			if (customID.length() != 0)
				texture->setObject(CCString::create(customID), "customID");
			dict->stepOutOfSubDict();
		}
	}
	return ret;
}

CCDictionary* CCAnimateFrameCache::addDict(CCDictionary* dict, char const* name)
{
	m_loadedFiles->setObject(dict, name);
	CCDictionary* animations = (CCDictionary*)dict->objectForKey("animationContainer");
	CCArray* keys = animations->allKeys();
	for (unsigned int i = 0; i < keys->count(); i++) {
		const char* key = ((CCString*)keys->objectAtIndex(i))->getCString();
		CCDictionary* animation = (CCDictionary*)animations->objectForKey(key);
		CCArray* descriptions = CCArray::create();
		m_spriteDescriptions->setObject(descriptions, key);
		for (unsigned int j = 0; j < animation->count(); j++) {
			CCDictionary* sprite = (CCDictionary*)animation->objectForKey(CCString::createWithFormat("sprite_%i", j)->getCString());
			descriptions->addObject(SpriteDescription::createDescription(sprite));
		}
	}
	return dict;
}

CCDictionary* CCAnimateFrameCache::addSpriteFramesWithFile(char const* file)
{
	if (m_loadedFiles->objectForKey(file))
		return (CCDictionary*)m_loadedFiles->objectForKey(file);
	// the binary never deletes this DS_Dictionary
	DS_Dictionary* dict = new DS_Dictionary();
	dict->loadRootSubDictFromFile(file);
	return addDict(dict, file);
}

void CCAnimateFrameCache::addCustomSpriteFramesWithFile(char const* file)
{
	if (m_loadedFiles->objectForKey(file))
		return;
	m_loadedFiles->setObject(CCNode::create(), file);

	// the binary never deletes this DS_Dictionary
	DS_Dictionary* dict = new DS_Dictionary();
	dict->loadRootSubDictFromFile(file);
	CCDictionary* root = dict->getDictForKey(nullptr, false);
	CCString* copies = (CCString*)root->objectForKey("copies");
	if (!copies)
		return;

	CCArray* copyNames = splitToCCArray(copies->getCString(), " ");
	for (unsigned int i = 0; i < copyNames->count(); i++) {
		CCString* copy = (CCString*)copyNames->objectAtIndex(i);

		// inlined string replace (same pattern as CCSpritePart's replaceString)
		std::string str = file;
		std::string find = "xyz";
		std::string replace = copy->getCString();
		size_t pos = 0;
		while ((pos = str.find(find, pos)) != std::string::npos) {
			str.replace(pos, find.length(), replace);
			pos += replace.length();
		}
		const char* newName = CCString::create(std::string(str.c_str()))->getCString();

		addDict(ObjectManager::replaceAllOccurencesOfString(CCString::create(std::string("xyz")), copy, root), newName);
	}
}
