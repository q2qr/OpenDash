#ifndef __GeometryDash__LocalLevelManager__
#define __GeometryDash__LocalLevelManager__

#include "cocos2d.h"
#include "GManager.h"
#include <stdio.h>

class LocalLevelManager : public GManager {
public:
	LocalLevelManager();
	virtual ~LocalLevelManager();
	static LocalLevelManager* sharedState();
	virtual bool init();
	void setup();
	virtual void firstLoad();
	virtual void dataLoaded(DS_Dictionary* dict);
	virtual void encodeDataTo(DS_Dictionary* dict);
	std::string getMainLevelString(int level);

	cocos2d::CCDictionary* m_mainLevels; // 0xf0
	CC_SYNTHESIZE_READONLY(cocos2d::CCArray*, m_localLevels, LocalLevels); // 0xf4
};

#endif /* defined(__GeometryDash__LocalLevelManager__) */
