#ifndef _ACHIEVEMENT_MANAGER_H_
#define _ACHIEVEMENT_MANAGER_H_

#include "cocos2d.h"

class AchievementManager : public cocos2d::CCNode {
public:
	AchievementManager();
	virtual ~AchievementManager();
    static AchievementManager* sharedState();
	virtual bool init();
	void setup();
	void notifyAchievementWithID(char const* achID);
	void reportAchievementWithID(char const* achID, int percentage, bool dontNotify);
	void reportPlatformAchievementWithID(char const* achID, int percentage);
	bool isAchievementEarned(char const* achID);
	bool areAchievementsEarned(cocos2d::CCArray* achSet);
	int percentForAchievement(char const* achID);
	int percentageForCount(int count, int total);
	cocos2d::CCArray* getAllAchievements();
	// 1.93
	cocos2d::CCArray* getAllAchievementsSorted();
	// 2.011
	cocos2d::CCDictionary* getAchievementRewardDict();
	void firstSetup();
	void dataLoaded(DS_Dictionary* dict);
	void encodeDataTo(DS_Dictionary* dict);
	cocos2d::CCDictionary* getAchievementsWithID(char const* achID);
	void resetAchievement(char const* achID);
	void resetAchievements();
	void checkAchFromUnlock(char const* achID);

	cocos2d::CCArray* m_allAchievementsSorted; // 0xe8, 1.93: built once by init
	cocos2d::CCDictionary* m_allAchievements; // 0xec
	int unk_0xf0; // 0xf0
	CC_SYNTHESIZE_RETAIN(cocos2d::CCDictionary*, m_reportedAchievements, ReportedAchievements); // 0xf4
	CC_SYNTHESIZE(bool, m_dontNotifyAch, DontNotifyAch); // 0xf8
};


#endif