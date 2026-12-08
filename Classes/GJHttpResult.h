#ifndef _GJ_HTTP_RESULT_H
#define _GJ_HTTP_RESULT_H

#include "cocos2d.h"

// values from the jump table in GameLevelManager::handleIt (1.8); names from the callback each one selects
enum class GJHttpType {
	Unknown = 0, // handleIt does nothing
	UploadLevel = 1,
	GetOnlineLevels = 2,
	GetMapPacks = 3,
	DownloadLevel = 4,
	UpdateLevel = 5,
	RateLevel = 6,
	RateStars = 7,
	DeleteServerLevel = 8,
	SetLevelStars = 9,
	SetLevelFeatured = 10,
	UpdateUserScore = 11,
	GetLeaderboardScores = 12,
	GetLevelComments = 13,
	UploadComment = 14,
	DeleteComment = 15,
	LikeItem = 16,
	RestoreItems = 17,
	SubmitUserInfo = 18,
	ReportLevel = 19,
	// 1.93 (names ours, after the request tags / scripts)
	GetSongInfo = 20,
	BackupAccount = 21,
	SyncAccount = 22,
	RegisterAccount = 23,
	LoginAccount = 24
};

class GJHttpResult : public cocos2d::CCNode {
public:
	GJHttpResult();
	virtual ~GJHttpResult();
	static GJHttpResult* create(bool success, std::string result, std::string requestTag, GJHttpType type);
	bool init(bool success, std::string result, std::string requestTag, GJHttpType type);

	CC_SYNTHESIZE(bool, m_success, Success); // 0xe8
	CC_SYNTHESIZE(std::string, m_result, Result); // 0xec
	CC_SYNTHESIZE(std::string, m_requestTag, RequestTag); // 0xf0
	CC_SYNTHESIZE(GJHttpType, m_type, Type); // 0xf4
};

#endif
