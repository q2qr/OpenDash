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
	// 1.93
	bool isUniqueItem(std::string key);
	bool isUniqueValid(std::string key);
	void resetPreSync();
	void restorePostSync();
	// 2.011: user coins
	bool hasUserCoin(char const* key);
	void storeUserCoin(char const* key);
	bool hasPendingUserCoin(char const* key);
	void storePendingUserCoin(char const* key);
	void checkCoinsForLevel(GJGameLevel* level);
	void resetUserCoins();
	void recountUserCoins(bool reset);
	void verifyUserCoins();
	void logCoins();
	int getCollectedCoinsForLevel(GJGameLevel* level);
	void checkCoinAchievement(GJGameLevel* level);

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
	void uncompleteLevel(int levelID);
	bool hasCompletedMapPack(int packID);
	void completedMapPack(GJMapPack* pack);
	cocos2d::CCArray* getCompletedMapPacks();
	int starsForMapPack(int packID);
	void setStarsForMapPack(int packID, int stars);

	// not in gd_sigs.txt (std::string by-value params are omitted there), exists in the binary
	bool isLiteUnlockable(std::string achID);
	cocos2d::CCArray* getLiteAchievements();
protected:
	cocos2d::CCString* m_trueString; // 0xe8, "1", set on the dicts as the "has" marker
	CC_SYNTHESIZE_RETAIN(cocos2d::CCDictionary*, m_valueDict, ValueDict); // 0xec
	CC_SYNTHESIZE_RETAIN(cocos2d::CCDictionary*, m_completedLevels, CompletedLevels); // 0xf0
	CC_SYNTHESIZE_RETAIN(cocos2d::CCDictionary*, m_userCoinsDict, UserCoinsDict); // 0xf4 ("GS_3")
	CC_SYNTHESIZE_RETAIN(cocos2d::CCDictionary*, m_pendingUserCoinsDict, PendingUserCoinsDict); // 0xf8 ("GS_4")
	CC_SYNTHESIZE_RETAIN(cocos2d::CCDictionary*, m_randomContainer, RandomContainer); // 0xfc ("GS_5", map pack stars)
	cocos2d::CCDictionary* m_liteAchievementsDict; // 0x100
};

#endif /* defined(__GeometryDash__GameStatsManager__) */