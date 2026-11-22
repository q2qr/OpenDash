#ifndef __GeometryDash__FileSaveManager__
#define __GeometryDash__FileSaveManager__

#include "cocos2d.h"
#include "GManager.h"

// size 0xf4 (FileSaveManager::sharedState 0x171750). Nothing in 1.71 calls sharedState, so this manager is never created.
class FileSaveManager : public GManager {
public:
	FileSaveManager();
	virtual ~FileSaveManager();
	static FileSaveManager* sharedState();
	virtual bool init();
	virtual void firstLoad();
	void loadDataFromFile(char const* file);
	cocos2d::CCDictionary* getStoreData();

	CC_SYNTHESIZE_READONLY(cocos2d::CCDictionary*, m_shopItems, ShopItems); // 0xf0
};

#endif /* defined(__GeometryDash__FileSaveManager__) */
