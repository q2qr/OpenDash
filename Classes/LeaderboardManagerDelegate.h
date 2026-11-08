#ifndef _LEADERBOARD_MANAGER_DELEGATE_H
#define _LEADERBOARD_MANAGER_DELEGATE_H

#include "cocos2d.h"

class LeaderboardManagerDelegate {
public:
	virtual void updateUserScoreFinished() {}
	virtual void updateUserScoreFailed() {}
	virtual void loadLeaderboardFinished(cocos2d::CCArray* scores, char const* key) {}
	virtual void loadLeaderboardFailed(char const* key) {}
};

#endif
