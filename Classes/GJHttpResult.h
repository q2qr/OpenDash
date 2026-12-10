#ifndef _GJ_HTTP_RESULT_H
#define _GJ_HTTP_RESULT_H

#include "cocos2d.h"

// values from the jump table in GameLevelManager::handleIt (1.8); names from the callback each one selects
// 2.011 numbering: the value each request passes to ProcessHttpRequest / the handleIt switch cases
// (GameLevelManager 1-18, 24, 25, 27-45; MusicDownloadManager 19; GJAccountManager 20-23, 26).
// Names ours, after the request scripts / their on...Completed handlers. 1.93's RateLevel (rateGJLevel) is gone.
enum class GJHttpType {
	Unknown = 0, // handleIt does nothing
	UploadLevel = 1,
	GetOnlineLevels = 2,
	GetMapPacks = 3,
	DownloadLevel = 4,
	UpdateLevel = 5,
	RateStars = 6,
	DeleteServerLevel = 7,
	SetLevelStars = 8,
	SetLevelFeatured = 9,
	UpdateUserScore = 10,
	GetLeaderboardScores = 11,
	GetLevelComments = 12,
	UploadComment = 13,
	DeleteComment = 14,
	LikeItem = 15,
	RestoreItems = 16,
	SubmitUserInfo = 17,
	ReportLevel = 18,
	GetSongInfo = 19,
	BackupAccount = 20,
	SyncAccount = 21,
	RegisterAccount = 22,
	LoginAccount = 23,
	UpdateDescription = 24,
	GetAccountComments = 25,
	UpdateAccountSettings = 26,
	GetGJUserInfo = 27,
	GetFriendRequests = 28,
	UploadFriendRequest = 29,
	DeleteFriendRequest = 30,
	AcceptFriendRequest = 31,
	ReadFriendRequest = 32,
	RemoveFriend = 33,
	BlockUser = 34,
	UnblockUser = 35,
	GetUserList = 36,
	GetUserMessages = 37,
	DownloadUserMessage = 38,
	DeleteUserMessages = 39,
	UploadUserMessage = 40,
	GetUsers = 41,
	BanUser = 42,
	RequestUserAccess = 43,
	GetLevelSaveData = 44,
	SuggestLevelStars = 45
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
