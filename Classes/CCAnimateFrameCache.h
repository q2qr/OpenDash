#ifndef __CCANIMATEFRAMECACHE_H__
#define __CCANIMATEFRAMECACHE_H__

#include "cocos2d.h"

// size 0x24 (operator new(0x24) in sharedSpriteFrameCache)
class CCAnimateFrameCache : public cocos2d::CCObject {
public:
	// inlined in sharedSpriteFrameCache
	CCAnimateFrameCache() : m_spriteDescriptions(nullptr), unk_0x1c(nullptr), m_loadedFiles(nullptr) {}
	virtual ~CCAnimateFrameCache();

	static CCAnimateFrameCache* sharedSpriteFrameCache();
	static void purgeSharedSpriteFrameCache();

	bool init();
	void removeSpriteFrames();
	cocos2d::CCArray* spriteFrameByName(char const* name);
	cocos2d::CCDictionary* addDict(DS_Dictionary* dict, char const* name);
	cocos2d::CCDictionary* addDict(cocos2d::CCDictionary* dict, char const* name);
	cocos2d::CCDictionary* addSpriteFramesWithFile(char const* file);
	void addCustomSpriteFramesWithFile(char const* file);

	cocos2d::CCDictionary* m_spriteDescriptions; // 0x18 animation name -> CCArray of SpriteDescription
	cocos2d::CCDictionary* unk_0x1c; // 0x1c only created/cleared/released
	cocos2d::CCDictionary* m_loadedFiles; // 0x20 file name -> anim desc dictionary
};

#endif // __CCANIMATEFRAMECACHE_H__
