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
	cocos2d::CCDictionary* getAchievementsWithID(char const* achID);
	void resetAchievement(char const* achID);
	void resetAchievements();
	void checkAchFromUnlock(char const* achID);

	cocos2d::CCDictionary* m_allAchievements; // 0xe8
	int unk_0xec; // 0xec
	CC_SYNTHESIZE_RETAIN(cocos2d::CCDictionary*, m_reportedAchievements, ReportedAchievements); // 0xf0
	CC_SYNTHESIZE(bool, m_dontNotifyAch, DontNotifyAch); // 0xf4
};


#endif