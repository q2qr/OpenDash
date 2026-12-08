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
class LevelCommentDelegate;
class CommentUploadDelegate;
class LeaderboardManagerDelegate;

// splits a string into a CCArray of CCStrings (unnamed local helper in the binary, 0x1fe780)
cocos2d::CCArray* splitToCCArray(std::string str, char const* delim);

enum class LikeItemType {
	Unknown = 0,
	Level = 1,
	Comment = 2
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
	void gotoLevelPage(GJGameLevel* level);
	void saveMapPack(GJMapPack* pack);
	GJMapPack* getSavedMapPack(int packID);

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
	char const* getDeleteCommentKey(int levelID, long commentID);
	char const* getLikeItemKey(LikeItemType type, int itemID, bool like);
	int itemIDFromLikeKey(char const* key);
	LikeItemType typeFromLikeKey(char const* key);
	int likeFromLikeKey(char const* key); // the binary returns atoi() unconverted
	int levelIDFromCommentKey(char const* key);
	int pageFromCommentKey(char const* key);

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
	std::string getLengthStr(bool tiny, bool shortLen, bool medium, bool longLen);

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
	bool hasLikedItem(LikeItemType type, int itemID);
	bool hasLikedItem(LikeItemType type, int itemID, bool like);
	void markItemAsLiked(LikeItemType type, int itemID, bool like);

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
	void storeUserNames(std::string userNames);
	std::string userNameForID(int userID);
	// 1.93
	int accountIDForID(int userID);
	char const* accountIDKey(int userID);
	void updateLevelRewards(GJGameLevel* level);
	void doVerifyMapPacks(cocos2d::CCArray* packs);
	void verifyMapPackUnlocks();

	// online
	cocos2d::CCArray* createAndGetLevels(std::string levels);
	cocos2d::CCArray* createAndGetMapPacks(std::string packs, bool verify);
	cocos2d::CCArray* createAndGetComments(std::string comments, int levelID);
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
	void downloadLevel(int levelID);
	void uploadLevel(GJGameLevel* level);
	void updateLevel(GJGameLevel* level);
	void deleteServerLevel(int levelID);
	void likeItem(LikeItemType type, int itemID, bool like);
	void rateLevel(int levelID, int rating);
	void rateStars(int levelID, int stars);
	void reportLevel(int levelID);
	void setLevelFeatured(int levelID, int featured);
	void setLevelStars(int levelID, int stars);
	void getLevelComments(int levelID, int page, int total);
	void uploadComment(int levelID, std::string comment);
	void deleteComment(int levelID, long commentID);
	void getLeaderboardScores(char const* type);
	void updateUserScore();
	void submitUserInfo();
	void restoreItems();

	void onGetOnlineLevelsCompleted(std::string response, std::string tag);
	void onGetMapPacksCompleted(std::string response, std::string tag);
	void onDownloadLevelCompleted(std::string response, std::string tag);
	void onUploadLevelCompleted(std::string response, std::string tag);
	void onUpdateLevelCompleted(std::string response, std::string tag);
	void onDeleteServerLevelCompleted(std::string response, std::string tag);
	void onLikeItemCompleted(std::string response, std::string tag);
	void onRateLevelCompleted(std::string response, std::string tag);
	void onRateStarsCompleted(std::string response, std::string tag);
	void onReportLevelCompleted(std::string response, std::string tag);
	void onSetLevelFeaturedCompleted(std::string response, std::string tag);
	void onSetLevelStarsCompleted(std::string response, std::string tag);
	void onGetLevelCommentsCompleted(std::string response, std::string tag);
	void onUploadCommentCompleted(std::string response, std::string tag);
	void onDeleteCommentCompleted(std::string response, std::string tag);
	void onGetLeaderboardScoresCompleted(std::string response, std::string tag);
	void onUpdateUserScoreCompleted(std::string response, std::string tag);
	void onSubmitUserInfoCompleted(std::string response, std::string tag);
	void onRestoreItemsCompleted(std::string response, std::string tag);

	static cocos2d::CCDictionary* responseToDict(std::string response, bool p0);

	// 1.93: GLM_02 (local levels) is gone, the saved levels moved to 0xf0
	CC_SYNTHESIZE_RETAIN(cocos2d::CCDictionary*, m_mainLevels, MainLevels); // 0xe8 (GLM_01)
	CC_SYNTHESIZE_RETAIN(cocos2d::CCDictionary*, m_valueDict, ValueDict); // 0xec (GLM_04: downloaded/liked/rated flags, search filters)
	CC_SYNTHESIZE_RETAIN(cocos2d::CCDictionary*, m_onlineLevels, SavedLevelsDict); // 0xf0 (GLM_03: saved levels)
	cocos2d::CCDictionary* m_timerDict; // 0xf4
	cocos2d::CCDictionary* m_knownUsers; // 0xf8
	cocos2d::CCDictionary* m_storedLevels; // 0xfc
	cocos2d::CCDictionary* m_pageInfo; // 0x100
	cocos2d::CCDictionary* unk_0x104; // 0x104
	cocos2d::CCDictionary* m_mapPacks; // 0x108
	cocos2d::CCDictionary* m_downloadsActive; // 0x10c
	cocos2d::CCDictionary* m_uploadsActive; // 0x110

	CC_SYNTHESIZE(std::string, m_lastSearchKey, LastSearchKey); // 0x114
	CC_SYNTHESIZE(std::string, m_lastSearchKey2, LastSearchKey2); // 0x118
	CC_SYNTHESIZE(int, m_lastLeaderboard, LastLeaderboard); // 0x11c
	CC_SYNTHESIZE(bool, m_createdNewLevel, CreatedNewLevel); // 0x120
	CC_SYNTHESIZE(LevelManagerDelegate*, m_delegate, Delegate); // 0x124
	CC_SYNTHESIZE(LevelDownloadDelegate*, m_dlDelegate, DlDelegate); // 0x128
	CC_SYNTHESIZE(LevelCommentDelegate*, m_commentDelegate, CommentDelegate); // 0x12c
	CC_SYNTHESIZE(CommentUploadDelegate*, m_commentUpDelegate, CommentUpDelegate); // 0x130
	CC_SYNTHESIZE(LevelUploadDelegate*, m_upDelegate, UpDelegate); // 0x134
	CC_SYNTHESIZE(LevelUpdateDelegate*, m_updateDelegate, UpdateDelegate); // 0x138
	CC_SYNTHESIZE(LeaderboardManagerDelegate*, m_leaderboardDelegate, LeaderboardDelegate); // 0x13c
	CC_SYNTHESIZE(LevelDeleteDelegate*, m_lvlDelDelegate, LvlDelDelegate); // 0x140
	CC_SYNTHESIZE(SearchType, m_lastSearchType, LastSearchType); // 0x144
	CC_SYNTHESIZE(int, m_lastMapPackID, LastMapPackID); // 0x148
	CC_SYNTHESIZE(std::string, m_tempSave, TempSave); // 0x14c, 1.93
};

#endif
