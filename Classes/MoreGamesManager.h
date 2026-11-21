#ifndef __MORE_GAMES_MANAGER_H__
#define __MORE_GAMES_MANAGER_H__

#include "cocos2d.h"
#include <string>

class MoreGamesManager : public cocos2d::CCNode {
public:
	MoreGamesManager() : m_lastMonth(0), m_lastDay(0), m_hasNewGames(false) {} // inlined into sharedState (0x182010)
	~MoreGamesManager();
	static MoreGamesManager* sharedState();
	bool init();
	void firstLoad();

	void dataLoaded(DS_Dictionary* dict);
	void encodeDataTo(DS_Dictionary* dict);

	bool shouldCheckMoreGames();
	void checkMoreGames();
	void onCheckMoreGamesCompleted(cocos2d::CCNode* sender, void* data);
	void handleMoreGamesResponse(std::string response);
	void promoImageDownloaded(std::string fileName);
	cocos2d::CCArray* getMoreGamesList();

	int m_lastMonth; // 0xe8
	int m_lastDay; // 0xec
	CC_SYNTHESIZE(std::string, m_moreGamesString, MoreGamesString); // 0xf0
	CC_SYNTHESIZE(bool, m_hasNewGames, HasNewGames); // 0xf4
};

#endif /* defined(__MORE_GAMES_MANAGER_H__) */
