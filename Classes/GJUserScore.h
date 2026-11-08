#ifndef _GJ_USER_SCORE_H
#define _GJ_USER_SCORE_H

#include "cocos2d.h"

// the binary only ever compares against 1 (GJScoreCell::loadFromScore: the creator layout)
enum class GJScoreType {
	Creator = 1
};

// size 0x120
class GJUserScore : public cocos2d::CCNode {
public:
	GJUserScore();
	virtual ~GJUserScore();
	static GJUserScore* create();
	static GJUserScore* create(cocos2d::CCDictionary* dict);
	bool init();

	CC_SYNTHESIZE(std::string, m_userName, UserName); // 0xe8
	CC_SYNTHESIZE(std::string, m_userUDID, UserUDID); // 0xec
	CC_SYNTHESIZE(GJScoreType, m_scoreType, ScoreType); // 0xf0
	CC_SYNTHESIZE(int, m_userID, UserID); // 0xf4
	CC_SYNTHESIZE(int, m_stars, Stars); // 0xf8
	CC_SYNTHESIZE(int, m_demons, Demons); // 0xfc
	CC_SYNTHESIZE(int, m_rank, Rank); // 0x100
	CC_SYNTHESIZE(int, m_levels, Levels); // 0x104
	CC_SYNTHESIZE(int, m_coins, Coins); // 0x108
	CC_SYNTHESIZE(int, m_icon, Icon); // 0x10c
	CC_SYNTHESIZE(int, m_color1, Color1); // 0x110
	CC_SYNTHESIZE(int, m_color2, Color2); // 0x114
	CC_SYNTHESIZE(int, m_special, Special); // 0x118
	CC_SYNTHESIZE(int, m_iconType, IconType); // 0x11c
};

#endif
