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

	CC_SYNTHESIZE(std::string, m_userName, UserName);
	CC_SYNTHESIZE(std::string, m_userUDID, UserUDID);
	CC_SYNTHESIZE(GJScoreType, m_scoreType, ScoreType);
	CC_SYNTHESIZE(int, m_userID, UserID);
	CC_SYNTHESIZE(int, m_stars, Stars);
	CC_SYNTHESIZE(int, m_demons, Demons);
	CC_SYNTHESIZE(int, m_rank, Rank);
	CC_SYNTHESIZE(int, m_levels, Levels);
	CC_SYNTHESIZE(int, m_icon, Icon);
	CC_SYNTHESIZE(int, m_color1, Color1);
	CC_SYNTHESIZE(int, m_color2, Color2);
	CC_SYNTHESIZE(unsigned long long, m_context, Context);
};

#endif
