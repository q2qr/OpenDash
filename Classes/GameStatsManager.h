#ifndef __GeometryDash__GameStatsManager__
#define __GeometryDash__GameStatsManager__

#include "cocos2d.h"

class GJGameLevel;

class GameStatsManager : cocos2d::CCNode {
public:
    static GameStatsManager* sharedState();
    virtual ~GameStatsManager();
    virtual bool init();

	void firstSetup();
	void dataLoaded(DS_Dictionary* dict);
	void encodeDataTo(DS_Dictionary* dict);
	 
    int getStat(char const* stat);
	void incrementStat(char const* stat);
	void incrementStat(char const* stat, int amount);
	void checkAchievement(char const* stat);

	char const* getLevelKey(GJGameLevel* level);
	char const* getDemonLevelKey(GJGameLevel* level);
	char const* getStarLevelKey(GJGameLevel* level);

	bool hasCompletedLevel(GJGameLevel* level);
	void completedLevel(GJGameLevel* level);
	bool hasCompletedDemonLevel(GJGameLevel* level);
	void completedDemonLevel(GJGameLevel* level);
	bool hasCompletedStarLevel(GJGameLevel* level);
	void completedStarLevel(GJGameLevel* level);
protected:
	cocos2d::CCDictionary* m_valueDict;
	cocos2d::CCDictionary* m_completedLevels;
};

#endif /* defined(__GeometryDash__GameStatsManager__) */