#include "ObjectManager.h"
#include "SpriteAnimationManager.h"

USING_NS_CC;

static ObjectManager* s_sharedObjectManager = nullptr;

ObjectManager::ObjectManager()
{
	m_objectDefinitions = nullptr;
	m_loadedAnimations = nullptr;
}

ObjectManager::~ObjectManager()
{
	if (m_loadedAnimations)
		m_loadedAnimations->release();
	if (m_objectDefinitions)
		m_objectDefinitions->release();
	s_sharedObjectManager = nullptr;
}

// 0x1f0ae0
void ObjectManager::purgeObjectManager()
{
	if (s_sharedObjectManager) {
		s_sharedObjectManager->release();
		s_sharedObjectManager = nullptr;
	}
}

ObjectManager* ObjectManager::instance()
{
	if (!s_sharedObjectManager) {
		s_sharedObjectManager = new ObjectManager();
		s_sharedObjectManager->init();
	}
	return s_sharedObjectManager;
}

bool ObjectManager::init()
{
	m_objectDefinitions = CCDictionary::createWithContentsOfFile("objectDefinitions.plist");
	m_objectDefinitions->retain();
	loadCopiedAnimations();
	loadCopiedSets();
	m_loadedAnimations = CCDictionary::create();
	m_loadedAnimations->retain();
	return true;
}

void ObjectManager::setup()
{
	CCArray* keys = m_objectDefinitions->allKeys();
	for (unsigned int i = 0; i < keys->count(); i++) {
		std::string key = ((CCString*)keys->objectAtIndex(i))->getCString();
		if (key != "GlobalAnimations" && key.find("xyz") == std::string::npos)
			SpriteAnimationManager::createAnimations(key);
	}
}

CCDictionary* ObjectManager::getGlobalAnimCopy(char const* name)
{
	return (CCDictionary*)((CCDictionary*)m_objectDefinitions->objectForKey("GlobalAnimations"))->objectForKey(name);
}

void ObjectManager::loadCopiedAnimations()
{
	CCArray* keys = m_objectDefinitions->allKeys();
	for (unsigned int i = 0; i < keys->count(); i++) {
		CCString* key = (CCString*)keys->objectAtIndex(i);
		CCDictionary* definition = (CCDictionary*)m_objectDefinitions->objectForKey(key->getCString());
		CCDictionary* animations = (CCDictionary*)definition->objectForKey("animations");
		if (!animations)
			continue;
		CCArray* animKeys = animations->allKeys();
		for (unsigned int j = 0; j < animKeys->count(); j++) {
			CCString* animKey = (CCString*)animKeys->objectAtIndex(j);
			CCDictionary* animation = (CCDictionary*)animations->objectForKey(animKey->getCString());
			CCString* copy = (CCString*)animation->objectForKey("copy");
			if (copy)
				animations->setObject(getGlobalAnimCopy(copy->getCString()), animKey->getCString());
		}
	}
}

void ObjectManager::loadCopiedSets()
{
	CCArray* keys = m_objectDefinitions->allKeys();
	for (unsigned int i = 0; i < keys->count(); i++) {
		CCString* key = (CCString*)keys->objectAtIndex(i);
		CCDictionary* definition = (CCDictionary*)m_objectDefinitions->objectForKey(key->getCString());
		CCString* copy = (CCString*)definition->objectForKey("copy");
		CCString* replaceTag = (CCString*)definition->objectForKey("replaceTag");
		if (!replaceTag)
			continue;
		if (copy)
			definition = (CCDictionary*)m_objectDefinitions->objectForKey(copy->getCString());
		m_objectDefinitions->setObject(replaceAllOccurencesOfString(CCString::create(std::string("xyz")), replaceTag, definition), key->getCString());
	}
}

CCDictionary* ObjectManager::replaceAllOccurencesOfString(CCString* find, CCString* replace, CCDictionary* dict)
{
	std::string findStr = find->getCString();
	std::string replaceStr = replace->getCString();

	// retained and never released by the binary
	CCDictionary* ret = CCDictionary::createWithDictionary(dict);
	ret->retain();

	CCArray* keys = ret->allKeys();
	for (unsigned int i = 0; i < keys->count(); i++) {
		const char* key = ((CCString*)keys->objectAtIndex(i))->getCString();

		// inlined string replace (same pattern as CCSpritePart's replaceString)
		std::string str = key;
		std::string f = find->getCString();
		std::string r = replace->getCString();
		size_t pos = 0;
		while ((pos = str.find(f, pos)) != std::string::npos) {
			str.replace(pos, f.length(), r);
			pos += r.length();
		}
		const char* newKey = CCString::create(std::string(str.c_str()))->getCString();

		if (std::string(newKey).compare(std::string(key)) != 0) {
			CCObject* obj = ret->objectForKey(key);
			ret->setObject(obj, newKey);
			ret->removeObjectForKey(key);
		}
	}

	CCArray* newKeys = ret->allKeys();
	for (unsigned int i = 0; i < newKeys->count(); i++) {
		CCString* key = (CCString*)newKeys->objectAtIndex(i);
		CCObject* obj = ret->objectForKey(key->getCString());
		if (!obj)
			continue;
		if (dynamic_cast<CCDictionary*>(obj)) {
			ret->setObject(replaceAllOccurencesOfString(find, replace, (CCDictionary*)obj), key->getCString());
		} else {
			std::string str = ((CCString*)obj)->getCString();
			size_t pos = 0;
			while ((pos = str.find(findStr, pos)) != std::string::npos) {
				str.replace(pos, findStr.length(), replaceStr);
				pos += replaceStr.length();
			}
			ret->setObject(CCString::create(str.c_str()), key->getCString());
		}
	}
	return ret;
}

CCDictionary* ObjectManager::getDefinition(char const* name)
{
	return (CCDictionary*)m_objectDefinitions->objectForKey(name);
}

void ObjectManager::setLoaded(char const* name)
{
	m_loadedAnimations->setObject(CCNode::create(), name);
}

bool ObjectManager::animLoaded(char const* name)
{
	return m_loadedAnimations->objectForKey(name) != nullptr;
}
