#ifndef __GeometryDash__GameStatsManager__
#define __GeometryDash__GameStatsManager__

#include "cocos2d.h"

class GJGameLevel;
class GJMapPack;

class GameStatsManager : cocos2d::CCNode {
public:
    static GameStatsManager* sharedState();
    virtual ~GameStatsManager();
    virtual bool init();

	void firstSetup();
	void dataLoaded(DS_Dictionary* dict);
	void encodeDataTo(DS_Dictionary* dict);
	 
    int getStat(char const* stat);
	void setStat(char const* stat, int value);
	void setStatIfHigher(char const* stat, int value);
	void incrementStat(char const* stat);
	void incrementStat(char const* stat, int amount);
	void checkAchievement(char const* stat);

	char const* getUniqueItemKey(char const* itemKey);
	bool hasUniqueItem(char const* itemKey);
	void storeUniqueItem(char const* itemKey);
	void tempClear();

	char const* getLevelKey(int levelID, bool notMainLevel);
	char const* getLevelKey(GJGameLevel* level);
	char const* getDemonLevelKey(int levelID);
	char const* getStarLevelKey(int levelID);
	char const* getMapPackKey(int packID);

	bool hasCompletedLevel(GJGameLevel* level);
	void completedLevel(GJGameLevel* level);
	bool hasCompletedDemonLevel(GJGameLevel* level);
	void completedDemonLevel(GJGameLevel* level);
	bool hasCompletedStarLevel(GJGameLevel* level);
	void completedStarLevel(GJGameLevel* level);
	bool hasCompletedOnlineLevel(int levelID);
	void markLevelAsCompletedAndClaimed(int levelID);
	bool hasCompletedMapPack(int packID);
	void completedMapPack(GJMapPack* pack);

	// not in gd_sigs.txt (std::string by-value params are omitted there), exists in the binary
	bool isLiteUnlockable(std::string achID);
	cocos2d::CCArray* getLiteAchievements();
protected:
	cocos2d::CCDictionary* m_valueDict; // 0xe8
	cocos2d::CCDictionary* m_completedLevels; // 0xec
	cocos2d::CCDictionary* m_liteAchievementsDict; // 0xf0
};

#endif /* defined(__GeometryDash__GameStatsManager__) */