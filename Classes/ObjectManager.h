#ifndef __OBJECTMANAGER_H__
#define __OBJECTMANAGER_H__

#include "cocos2d.h"

// size 0xf0 (operator new(0xf0) in instance)
class ObjectManager : public cocos2d::CCNode {
public:
	ObjectManager();
	virtual ~ObjectManager();

	static ObjectManager* instance();
	static void purgeObjectManager();
	static cocos2d::CCDictionary* replaceAllOccurencesOfString(cocos2d::CCString* find, cocos2d::CCString* replace, cocos2d::CCDictionary* dict);

	virtual bool init();

	void setup();
	cocos2d::CCDictionary* getGlobalAnimCopy(char const* name);
	void loadCopiedAnimations();
	void loadCopiedSets();
	cocos2d::CCDictionary* getDefinition(char const* name);
	void setLoaded(char const* name);
	bool animLoaded(char const* name);

	cocos2d::CCDictionary* m_objectDefinitions; // 0xe8
	cocos2d::CCDictionary* m_loadedAnimations; // 0xec
};

#endif // __OBJECTMANAGER_H__
