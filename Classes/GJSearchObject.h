#ifndef _GJ_SEARCHOBJECT_H
#define _GJ_SEARCHOBJECT_H

#include "cocos2d.h"
#include <stdio.h>

// values seen in the 1.71 binary (LevelSearchLayer / CreatorLayer), names from geode's SearchType
enum class SearchType {
	Search = 0,
	MostDownloaded = 1,
	MostLiked = 2,
	Trending = 3,
	Recent = 4,
	Featured = 6,
	Magic = 7,
	StarAward = 8, // LevelSearchLayer::onStarAward
	MapPack = 9,
	MyLevels = 98,
	SavedLevels = 99
};


class GJSearchObject : public cocos2d::CCNode {
public:
	GJSearchObject();
	static GJSearchObject* create(SearchType type, std::string string, std::string difficultyStr, std::string lengthStr, int page, bool star);
	static GJSearchObject* createFromKey(char const* key);
	bool init(SearchType type, std::string string, std::string difficultyStr, std::string lengthStr, int page, bool star);

	static char const* getSearchKey(SearchType type, std::string string, std::string difficultyStr, std::string lengthStr, int page, bool star);
	char const* getKey();
	char const* getNextPageKey();
	GJSearchObject* getNextPageObject();
	GJSearchObject* getPrevPageObject();

	CC_SYNTHESIZE(SearchType, m_type, Type);
	CC_SYNTHESIZE(std::string, m_string, String);
	CC_SYNTHESIZE(std::string, m_difficultyStr, DifficultyStr);
	CC_SYNTHESIZE(std::string, m_lengthStr, LengthStr);
	CC_SYNTHESIZE(int, m_page, Page);
	CC_SYNTHESIZE(bool, m_star, Star);

};

#endif
