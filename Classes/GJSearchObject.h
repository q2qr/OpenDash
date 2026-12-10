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
	static GJSearchObject* create(SearchType type);
	static GJSearchObject* create(SearchType type, std::string string);
	static GJSearchObject* create(SearchType type, std::string string, std::string difficultyStr, std::string lengthStr, int page, bool star, bool uncompleted, bool featured, int song, bool original, bool twoP, bool customSong, bool songFilter, bool noStar, bool coins);
	static GJSearchObject* createFromKey(char const* key);
	bool init(SearchType type, std::string string, std::string difficultyStr, std::string lengthStr, int page, bool star, bool uncompleted, bool featured, int song, bool original, bool twoP, bool customSong, bool songFilter, bool noStar, bool coins);

	static char const* getSearchKey(SearchType type, std::string string, std::string difficultyStr, std::string lengthStr, int page, bool star, bool uncompleted, bool featured, int song, bool original, bool twoP, bool customSong, bool songFilter, bool noStar, bool coins);
	char const* getKey();
	char const* getNextPageKey();
	GJSearchObject* getNextPageObject();
	GJSearchObject* getPrevPageObject();

	CC_SYNTHESIZE(SearchType, m_type, Type); // 0xe8
	CC_SYNTHESIZE(std::string, m_string, String); // 0xec
	CC_SYNTHESIZE(std::string, m_difficultyStr, DifficultyStr); // 0xf0
	CC_SYNTHESIZE(std::string, m_lengthStr, LengthStr); // 0xf4
	CC_SYNTHESIZE(int, m_page, Page); // 0xf8
	CC_SYNTHESIZE(bool, m_star, Star); // 0xfc
	CC_SYNTHESIZE(bool, m_noStar, NoStar); // 0xfd, 1.93
	CC_SYNTHESIZE(int, m_total, Total); // 0x100
	CC_SYNTHESIZE(bool, m_uncompleted, Uncompleted); // 0x104
	CC_SYNTHESIZE(bool, m_featured, Featured); // 0x105
	CC_SYNTHESIZE(bool, m_original, Original); // 0x106
	CC_SYNTHESIZE(bool, m_twoP, TwoP); // 0x107
	CC_SYNTHESIZE(bool, m_coins, Coins); // 0x108, 2.011 (TODO: later offsets not remapped)
	CC_SYNTHESIZE(int, m_song, Song); // 0x108
	CC_SYNTHESIZE(bool, m_customSong, CustomSong); // 0x10c, 1.93
	CC_SYNTHESIZE(bool, m_songFilter, SongFilter); // 0x10d, 1.93


};

#endif
