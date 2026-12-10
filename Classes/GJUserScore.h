#ifndef _GJ_USER_SCORE_H
#define _GJ_USER_SCORE_H

#include "cocos2d.h"

// the binary only ever compares against 1 (GJScoreCell::loadFromScore: the creator layout)
enum class GJScoreType {
	Creator = 1
};

// 2.011: GJUserScore::friendStatus (create(CCDictionary*) stores key "31" as-is); names ours, values from 2.011
enum class GJFriendStatus {
	None = 0,
	Friend = 1,
	Blocked = 2,
	IncomingRequest = 3,
	OutgoingRequest = 4
};

// size 0x170 (2.011)
class GJUserScore : public cocos2d::CCNode {
public:
	GJUserScore();
	virtual ~GJUserScore();
	static GJUserScore* create();
	static GJUserScore* create(cocos2d::CCDictionary* dict);
	bool init();
	bool isCurrentUser();
	void mergeWithScore(GJUserScore* other); // 2.011

	CC_SYNTHESIZE(std::string, m_userName, UserName); // 0xe8
	CC_SYNTHESIZE(std::string, m_userUDID, UserUDID); // 0xec
	CC_SYNTHESIZE(GJScoreType, m_scoreType, ScoreType); // 0xf0
	CC_SYNTHESIZE(int, m_userID, UserID); // 0xf4
	CC_SYNTHESIZE(int, m_accountID, AccountID); // 0xf8, 1.93
	CC_SYNTHESIZE(int, m_stars, Stars); // 0xfc
	CC_SYNTHESIZE(int, m_demons, Demons); // 0x100
	CC_SYNTHESIZE(int, m_rank, Rank); // 0x104
	CC_SYNTHESIZE(int, m_levels, Levels); // 0x108
	CC_SYNTHESIZE(int, m_coins, Coins); // 0x10c
	CC_SYNTHESIZE(int, m_userCoins, UserCoins); // 0x110, 2.011
	CC_SYNTHESIZE(int, m_icon, Icon); // 0x114
	CC_SYNTHESIZE(int, m_color1, Color1); // 0x118
	CC_SYNTHESIZE(int, m_color2, Color2); // 0x11c
	CC_SYNTHESIZE(int, m_special, Special); // 0x120
	CC_SYNTHESIZE(int, m_iconType, IconType); // 0x124
	// 2.011
	CC_SYNTHESIZE(int, m_messageSetting, MessageSetting); // 0x128
	CC_SYNTHESIZE(int, m_friendReqSetting, FriendReqSetting); // 0x12c
	CC_SYNTHESIZE(std::string, m_ytUsername, YtUsername); // 0x130
	CC_SYNTHESIZE(int, m_accIcon, AccIcon); // 0x134
	CC_SYNTHESIZE(int, m_ship, Ship); // 0x138
	CC_SYNTHESIZE(int, m_ball, Ball); // 0x13c
	CC_SYNTHESIZE(int, m_bird, Bird); // 0x140
	CC_SYNTHESIZE(int, m_dart, Dart); // 0x144
	CC_SYNTHESIZE(int, m_robot, Robot); // 0x148
	CC_SYNTHESIZE(int, m_streak, Streak); // 0x14c
	CC_SYNTHESIZE(bool, m_glow, Glow); // 0x150
	CC_SYNTHESIZE(int, m_globalRank, GlobalRank); // 0x154
	CC_SYNTHESIZE(GJFriendStatus, m_friendStatus, FriendStatus); // 0x158
	CC_SYNTHESIZE(int, m_newMessages, NewMessages); // 0x15c
	CC_SYNTHESIZE(int, m_newRequests, NewRequests); // 0x160
	CC_SYNTHESIZE(int, m_newFriends, NewFriends); // 0x164
	CC_SYNTHESIZE(bool, m_isNewRelation, IsNewRelation); // 0x168
	CC_SYNTHESIZE(bool, m_isToggled, IsToggled); // 0x169
	CC_SYNTHESIZE(std::string, m_dateString, DateString); // 0x16c
};

#endif
