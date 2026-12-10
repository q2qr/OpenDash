#ifndef __GeometryDash__LocalLevelManager__
#define __GeometryDash__LocalLevelManager__

#include "cocos2d.h"
#include "GManager.h"
#include <stdio.h>

class GJGameLevel;
class LocalLevelManager : public GManager {
public:
	LocalLevelManager();
	virtual ~LocalLevelManager();
	static LocalLevelManager* sharedState();
	virtual bool init();
	virtual void firstLoad();
	virtual void dataLoaded(DS_Dictionary* dict);
	virtual void encodeDataTo(DS_Dictionary* dict);
	std::string getMainLevelString(int level);
	// 2.011
	std::string getLoadString(int key);
	void moveLevelToTop(GJGameLevel* level);
	// 1.93
	cocos2d::CCDictionary* getAllLevelsInDict();
	cocos2d::CCArray* getAllLevelsWithName(std::string name);
	cocos2d::CCDictionary* getLevelsInNameGroups();
	void markLevelsAsUnmodified();
	void reorderLevels();
	int updateLevelOrder();
	void updateLevelRevision();

	cocos2d::CCDictionary* m_loadData; // 0xf0 (2.011: LoadData.plist)
	cocos2d::CCDictionary* m_mainLevels; // 0xf4
	CC_SYNTHESIZE_RETAIN(cocos2d::CCArray*, m_localLevels, LocalLevels); // 0xf8
};

#endif /* defined(__GeometryDash__LocalLevelManager__) */
