#ifndef _GAME_LEVEL_MANAGER_H
#define _GAME_LEVEL_MANAGER_H

#include "cocos2d.h"
#include "cocos-ext.h"
#include "GJGameLevel.h"
#include "GJSearchObject.h"
#include "GJUserScore.h"
#include "LevelManagerDelegate.h"
#include "LevelDownloadDelegate.h"
#include "LevelUploadDelegate.h"
#include "LevelUpdateDelegate.h"
#include "LevelDeleteDelegate.h"
#include "GJHttpResult.h"

class DS_Dictionary;
class GJMapPack;
class GJFriendRequest;
class GJUserMessage;
class LevelCommentDelegate;
class CommentUploadDelegate;
class LeaderboardManagerDelegate;
class UserInfoDelegate;
class UploadActionDelegate;
class UserListDelegate;
class FriendRequestDelegate;
class MessageListDelegate;
class DownloadMessageDelegate;
class UploadMessageDelegate;

// splits a string into a CCArray of CCStrings (unnamed local helper in the binary, 2.011 @0x2fb5a0)
cocos2d::CCArray* splitToCCArray(std::string str, char const* delim);
// 2.011 @0x2fbb70: len random chars from [0-9A-Za-z]
std::string gen_random(int len);

enum class LikeItemType {
	Unknown = 0,
	Level = 1,
	Comment = 2,
	AccountComment = 3 // TODO: name ours; 2.011 adds an accountID for this type (likeItem, getLikeAccountItemKey)
};

// 2.011, names ours (after the request keys)
enum class UserListType {
	Friends = 0, // "get_friends"
	Blocked = 1 // "get_blocked"
};

// 2.011, names ours: uploadComment/deleteComment use the level scripts for 0 and the account scripts otherwise
enum class CommentType {
	Level = 0,
	Account = 1
};

// 2.011: passed to the social delegates' *Failed callbacks; names ours, values from 2.011
enum class GJErrorCode {
	GenericError = -1, // request failed / bad response
	NotFound = -2 // negative response code: the pages show "Nothing found"
};

class GameLevelManager : public cocos2d::CCNode {
public:
	GameLevelManager();
	virtual ~GameLevelManager();
	static GameLevelManager* sharedState();
	bool init();
	void firstSetup();
	void dataLoaded(DS_Dictionary* dict);
	void encodeDataTo(DS_Dictionary* dict);

	// main / local / saved levels
	GJGameLevel* getMainLevel(int levelID, bool loaded);
	GJGameLevel* createNewLevel();
	void deleteLevel(GJGameLevel* level);
	GJGameLevel* getLocalLevel(int levelID);
	GJGameLevel* getSavedLevel(int levelID);
	cocos2d::CCArray* getSavedLevels();
	cocos2d::CCArray* getCompletedLevels();
	void saveLevel(GJGameLevel* level);
	void limitSavedLevels();
	void purgeUnusedLevels();
	void gotoLevelPage(GJGameLevel* level);
	void saveMapPack(GJMapPack* pack);
	GJMapPack* getSavedMapPack(int packID);
	void saveFetchedLevels(cocos2d::CCArray* levels);
	void saveFetchedMapPacks(cocos2d::CCArray* packs);
	void updateLevelRewards(GJGameLevel* level);
	void verifyLevelState(GJGameLevel* level);

	// keys
	char const* getLevelKey(int levelID);
	char const* getLikeKey(int levelID);
	char const* getRateKey(int levelID);
	char const* getRateStarsKey(int levelID);
	char const* getReportKey(int levelID);
	char const* getDiffKey(int diff);
	char const* getLenKey(int len);
	char const* getMapPackKey(int packID);
	char const* getCommentKey(int levelID, int page);
	char const* getPostCommentKey(int levelID);
	char const* getDeleteCommentKey(int id, int commentID, int type);
	char const* getLikeItemKey(LikeItemType type, int itemID, bool like);
	char const* getLikeAccountItemKey(LikeItemType type, int itemID, bool like, int accountID);
	char const* getUserInfoKey(int accountID);
	char const* getFriendRequestKey(bool sent, int page);
	char const* getMessageKey(int messageID);
	char const* getMessagesKey(bool sent, int page);
	char const* getDeleteMessageKey(int messageID, bool sent);
	char const* getUploadMessageKey(int accountID);
	char const* getDescKey(int levelID);
	char const* getAccountCommentKey(int accountID, int page);
	int itemIDFromLikeKey(char const* key);
	LikeItemType typeFromLikeKey(char const* key);
	int likeFromLikeKey(char const* key); // the binary returns atoi() unconverted
	int levelIDFromCommentKey(char const* key);
	int pageFromCommentKey(char const* key);
	int levelIDFromPostCommentKey(char const* key);
	int typeFromCommentKey(char const* key);
	int getSplitIntFromKey(char const* key, int index);

	// stored values
	bool getBoolForKey(char const* key);
	void setBoolForKey(bool value, char const* key);
	int getIntForKey(char const* key);
	void setIntForKey(int value, char const* key);
	bool getDiffVal(int diff);
	void setDiffVal(int diff, bool value);
	bool getLenVal(int len);
	void setLenVal(int len, bool value);
	std::string getDifficultyStr(bool na, bool easy, bool normal, bool hard, bool harder, bool insane, bool demon, bool autoDiff);
	std::string getLengthStr(bool tiny, bool shortLen, bool medium, bool longLen, bool xl);

	bool hasDownloadedLevel(int levelID);
	void markLevelAsDownloaded(int levelID);
	bool hasLikedLevel(int levelID);
	void markLevelAsLiked(int levelID);
	bool hasRatedLevel(int levelID);
	void markLevelAsRated(int levelID);
	bool hasRatedLevelStars(int levelID);
	void markLevelAsRatedStars(int levelID);
	bool hasReportedLevel(int levelID);
	void markLevelAsReported(int levelID);
	bool hasLikedItem(LikeItemType type, int itemID, bool like);
	bool hasLikedAccountItem(LikeItemType type, int itemID, bool like, int accountID);
	bool hasLikedItemFullCheck(LikeItemType type, int itemID, int accountID);
	void markItemAsLiked(LikeItemType type, int itemID, bool like, int accountID);

	// followed users (GLM_06)
	bool isFollowingUser(int accountID);
	void followUser(int accountID);
	void unfollowUser(int accountID);

	// downloads / timers
	bool isDLActive(char const* key);
	void addDLToActive(char const* key);
	void removeDLFromActive(char const* key);
	void makeTimeStamp(char const* key);
	int getTimeLeft(char const* key, float time);
	bool isTimeValid(char const* key, float time);
	void resetTimerForKey(char const* key);
	void resetAllTimers();
	bool isUpdateValid(int levelID);

	// search results
	cocos2d::CCArray* getStoredOnlineLevels(char const* key);
	cocos2d::CCArray* getStoredLevelComments(char const* key);
	void storeSearchResult(cocos2d::CCArray* levels, std::string pageInfo, char const* key);
	void storeCommentsResult(cocos2d::CCArray* comments, std::string pageInfo, char const* key);
	char const* getPageInfo(char const* key);
	std::string createPageInfo(int total, int offset, int count);
	cocos2d::CCScene* getSearchScene(char const* key);

	// user names / info (2.011)
	void storeUserNames(std::string userNames);
	void storeUserName(int userID, int accountID, std::string userName);
	std::string userNameForUserID(int userID);
	int accountIDForUserID(int userID);
	int userIDForAccountID(int accountID);
	void updateUsernames();
	void storeUserInfo(GJUserScore* score);
	void resetStoredUserInfo(int accountID);
	GJUserScore* userInfoForAccountID(int accountID);
	void storeFriendRequest(GJFriendRequest* request);
	GJFriendRequest* friendRequestFromAccountID(int accountID);
	void storeUserMessage(GJUserMessage* message);
	GJUserMessage* getStoredUserMessage(int messageID);
	void storeUserMessageReply(int messageID, GJUserMessage* message);
	GJUserMessage* getStoredUserMessageReply(int messageID);
	cocos2d::CCArray* getStoredUserList(UserListType type);
	void resetStoredUserList(UserListType type);
	void removeUserFromList(int accountID, UserListType type);
	void invalidateUserList(UserListType type, bool notify);
	void invalidateMessages(bool sent, bool notify);
	void messageWasRemoved(int messageID, bool sent);
	void invalidateRequests(bool sent, bool notify);
	void friendRequestWasRemoved(int accountID, bool sent);
	void resetAccountComments(int accountID);

	// online
	cocos2d::CCArray* createAndGetLevels(std::string levels);
	cocos2d::CCArray* createAndGetMapPacks(std::string packs);
	cocos2d::CCArray* createAndGetCommentsFull(std::string comments, int id, bool accountComments);
	cocos2d::CCArray* createAndGetLevelComments(std::string comments, int levelID);
	cocos2d::CCArray* createAndGetAccountComments(std::string comments, int accountID);
	cocos2d::CCArray* createAndGetScores(std::string scores, GJScoreType type);
	void parseRestoreData(std::string data);
	// takes the string by value and returns nothing in the binary, so callers' strings are left unchanged
	void removeDelimiterChars(std::string str, bool tilde);

	void ProcessHttpRequest(std::string url, std::string postData, std::string tag, GJHttpType type);
	void onProcessHttpRequestCompleted(cocos2d::extension::CCHttpClient* client, cocos2d::extension::CCHttpResponse* response);
	void handleIt(bool success, std::string response, std::string tag, GJHttpType type);
	void handleItDelayed(bool success, std::string response, std::string tag, GJHttpType type);
	void handleItND(cocos2d::CCNode* sender, void* data);

	void getOnlineLevels(GJSearchObject* searchObject);
	void getMapPacks(GJSearchObject* searchObject);
	void getUsers(GJSearchObject* searchObject);
	void downloadLevel(int levelID);
	void uploadLevel(GJGameLevel* level);
	std::string getBasePostString(bool addAccount); // 2.011
	cocos2d::CCDictionary* getAllUsedSongIDs(); // 2.011: songID -> CCNode for every saved/local level using a custom song
	void updateLevel(GJGameLevel* level);
	void deleteServerLevel(int levelID);
	void likeItem(LikeItemType type, int itemID, bool like, int accountID);
	void rateStars(int levelID, int stars);
	bool suggestLevelStars(int levelID, int stars, bool feature);
	void reportLevel(int levelID);
	void setLevelFeatured(int levelID, int featured);
	void setLevelStars(int levelID, int stars, bool feature);
	void banUser(int userID);
	bool requestUserAccess();
	bool updateDescription(int levelID, std::string description);
	void getLevelSaveData();
	void getLevelComments(int levelID, int page, int total);
	void getAccountComments(int accountID, int page, int total);
	void uploadComment(std::string comment, CommentType type, int id);
	void uploadLevelComment(int levelID, std::string comment);
	void uploadAccountComment(std::string comment);
	void deleteComment(int commentID, CommentType type, int id);
	void deleteLevelComment(int levelID, int commentID);
	void deleteAccountComment(int commentID);
	void getLeaderboardScores(char const* key);
	void updateUserScore();
	void submitUserInfo();
	void restoreItems();
	void getGJUserInfo(int accountID);
	void getFriendRequests(bool sent, int page, int total);
	bool uploadFriendRequest(int accountID, std::string comment);
	bool deleteFriendRequests(int accountID, cocos2d::CCArray* users, bool isSender);
	bool deleteSentFriendRequest(int accountID);
	bool acceptFriendRequest(int accountID, int requestID);
	void readFriendRequest(int requestID);
	bool removeFriend(int accountID);
	bool blockUser(int accountID);
	bool unblockUser(int accountID);
	void getUserList(UserListType type);
	void getUserMessages(bool sent, int page, int total);
	void downloadUserMessage(int messageID, bool isSender);
	void uploadUserMessage(int accountID, std::string subject, std::string body);
	bool deleteUserMessages(GJUserMessage* message, cocos2d::CCArray* messages, bool isSender);

	void onGetOnlineLevelsCompleted(std::string response, std::string tag);
	void onGetMapPacksCompleted(std::string response, std::string tag);
	void onGetUsersCompleted(std::string response, std::string tag);
	void onDownloadLevelCompleted(std::string response, std::string tag);
	void onUploadLevelCompleted(std::string response, std::string tag);
	void onUpdateLevelCompleted(std::string response, std::string tag);
	void onDeleteServerLevelCompleted(std::string response, std::string tag);
	void onLikeItemCompleted(std::string response, std::string tag);
	void onRateStarsCompleted(std::string response, std::string tag);
	void onSuggestLevelStarsCompleted(std::string response, std::string tag);
	void onReportLevelCompleted(std::string response, std::string tag);
	void onSetLevelFeaturedCompleted(std::string response, std::string tag);
	void onSetLevelStarsCompleted(std::string response, std::string tag);
	void onBanUserCompleted(std::string response, std::string tag);
	void onRequestUserAccessCompleted(std::string response, std::string tag);
	void onUpdateDescriptionCompleted(std::string response, std::string tag);
	void onGetLevelSaveDataCompleted(std::string response, std::string tag);
	void onGetLevelCommentsCompleted(std::string response, std::string tag);
	void onGetAccountCommentsCompleted(std::string response, std::string tag);
	void onUploadCommentCompleted(std::string response, std::string tag);
	void onDeleteCommentCompleted(std::string response, std::string tag);
	void onGetLeaderboardScoresCompleted(std::string response, std::string tag);
	void onUpdateUserScoreCompleted(std::string response, std::string tag);
	void onSubmitUserInfoCompleted(std::string response, std::string tag);
	void onRestoreItemsCompleted(std::string response, std::string tag);
	void onGetGJUserInfoCompleted(std::string response, std::string tag);
	void onGetFriendRequestsCompleted(std::string response, std::string tag);
	void onUploadFriendRequestCompleted(std::string response, std::string tag);
	void onDeleteFriendRequestCompleted(std::string response, std::string tag);
	void onAcceptFriendRequestCompleted(std::string response, std::string tag);
	void onReadFriendRequestCompleted(std::string response, std::string tag);
	void onRemoveFriendCompleted(std::string response, std::string tag);
	void onBlockUserCompleted(std::string response, std::string tag);
	void onUnblockUserCompleted(std::string response, std::string tag);
	void onGetUserListCompleted(std::string response, std::string tag);
	void onGetUserMessagesCompleted(std::string response, std::string tag);
	void onDownloadUserMessageCompleted(std::string response, std::string tag);
	void onUploadUserMessageCompleted(std::string response, std::string tag);
	void onDeleteUserMessagesCompleted(std::string response, std::string tag);

	static cocos2d::CCDictionary* responseToDict(std::string response, bool p0);

	// 2.011 layout
	CC_SYNTHESIZE_RETAIN(cocos2d::CCDictionary*, m_mainLevels, MainLevels); // 0xe8 (GLM_01)
	CC_SYNTHESIZE_RETAIN(cocos2d::CCDictionary*, m_valueDict, ValueDict); // 0xec (GLM_04: downloaded/liked/rated flags, search filters)
	CC_SYNTHESIZE_RETAIN(cocos2d::CCDictionary*, m_onlineLevels, SavedLevelsDict); // 0xf0 (GLM_03: saved levels)
	CC_SYNTHESIZE_RETAIN(cocos2d::CCDictionary*, m_storedLevelData, StoredLevelDataDict); // 0xf4 (not saved or released by GLM)
	CC_SYNTHESIZE_RETAIN(cocos2d::CCDictionary*, m_followedUsers, FollowedUsersDict); // 0xf8 (GLM_06)
	cocos2d::CCDictionary* m_timerDict; // 0xfc
	cocos2d::CCDictionary* m_userNames; // 0x100: userID -> name
	cocos2d::CCDictionary* m_accountIDtoUserID; // 0x104
	cocos2d::CCDictionary* m_userIDtoAccountID; // 0x108
	cocos2d::CCDictionary* m_storedLevels; // 0x10c
	cocos2d::CCDictionary* m_pageInfo; // 0x110
	cocos2d::CCDictionary* unk_0x114; // 0x114 (only created and released)
	cocos2d::CCDictionary* m_mapPacks; // 0x118
	cocos2d::CCDictionary* m_downloadsActive; // 0x11c
	cocos2d::CCDictionary* m_uploadsActive; // 0x120
	cocos2d::CCDictionary* m_storedUserInfo; // 0x124: accountID -> GJUserScore
	cocos2d::CCDictionary* m_friendRequests; // 0x128: fromAccountID -> GJFriendRequest
	cocos2d::CCDictionary* m_userMessages; // 0x12c: messageID -> GJUserMessage
	cocos2d::CCDictionary* m_userMessageReplies; // 0x130: messageID -> GJUserMessage

	CC_SYNTHESIZE(std::string, m_lastSearchKey, LastSearchKey); // 0x134
	CC_SYNTHESIZE(std::string, m_lastSearchKey2, LastSearchKey2); // 0x138
	CC_SYNTHESIZE(int, m_lastLeaderboard, LastLeaderboard); // 0x13c
	CC_SYNTHESIZE(bool, m_createdNewLevel, CreatedNewLevel); // 0x140
	CC_SYNTHESIZE(LevelManagerDelegate*, m_delegate, Delegate); // 0x144
	CC_SYNTHESIZE(LevelDownloadDelegate*, m_dlDelegate, DlDelegate); // 0x148
	CC_SYNTHESIZE(LevelCommentDelegate*, m_commentDelegate, CommentDelegate); // 0x14c
	CC_SYNTHESIZE(CommentUploadDelegate*, m_commentUpDelegate, CommentUpDelegate); // 0x150
	CC_SYNTHESIZE(LevelUploadDelegate*, m_upDelegate, UpDelegate); // 0x154
	CC_SYNTHESIZE(LevelUpdateDelegate*, m_updateDelegate, UpdateDelegate); // 0x158
	CC_SYNTHESIZE(LeaderboardManagerDelegate*, m_leaderboardDelegate, LeaderboardDelegate); // 0x15c
	CC_SYNTHESIZE(LevelDeleteDelegate*, m_lvlDelDelegate, LvlDelDelegate); // 0x160
	CC_SYNTHESIZE(UserInfoDelegate*, m_userDelegate, UserDelegate); // 0x164
	CC_SYNTHESIZE(UploadActionDelegate*, m_uActionDelegate, UActionDelegate); // 0x168
	CC_SYNTHESIZE(UserListDelegate*, m_ulDelegate, ULDelegate); // 0x16c
	CC_SYNTHESIZE(FriendRequestDelegate*, m_fRequestDelegate, FRequestDelegate); // 0x170
	CC_SYNTHESIZE(MessageListDelegate*, m_mListDelegate, MListDelegate); // 0x174
	CC_SYNTHESIZE(DownloadMessageDelegate*, m_dlMessageDelegate, DLMessageDelegate); // 0x178
	CC_SYNTHESIZE(UploadMessageDelegate*, m_msgUDelegate, MsgUDelegate); // 0x17c
	CC_SYNTHESIZE(SearchType, m_lastSearchType, LastSearchType); // 0x180
	CC_SYNTHESIZE(int, m_lastMapPackID, LastMapPackID); // 0x184
	CC_SYNTHESIZE(std::string, m_tempSave, TempSave); // 0x188
};

#endif
