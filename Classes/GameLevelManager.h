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

class DS_Dictionary;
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
	GJGameLevel* getMainLevel(int levelID);
	GJGameLevel* createNewLevel();
	void deleteLevel(GJGameLevel* level);
	GJGameLevel* getLocalLevel(int levelID);
	GJGameLevel* getSavedLevel(int levelID);
	cocos2d::CCArray* getSavedLevels();
	void saveLevel(GJGameLevel* level);
	void gotoLevelPage(GJGameLevel* level);

	// keys
	char const* getLevelKey(int levelID);
	char const* getLikeKey(int levelID);
	char const* getRateKey(int levelID);
	char const* getDiffKey(int diff);
	char const* getLenKey(int len);
	char const* getCommentKey(int levelID, int page);
	char const* getPostCommentKey(int levelID);
	char const* getLikeItemKey(LikeItemType type, int itemID, bool like);
	int itemIDFromLikeKey(char const* key);
	LikeItemType typeFromLikeKey(char const* key);
	int likeFromLikeKey(char const* key); // the binary returns atoi() unconverted
	int levelIDFromCommentKey(char const* key);
	int pageFromCommentKey(char const* key);

	// stored values
	bool getBoolForKey(char const* key);
	void setBoolForKey(bool value, char const* key);
	bool getDiffVal(int diff);
	void setDiffVal(int diff, bool value);
	bool getLenVal(int len);
	void setLenVal(int len, bool value);
	std::string getDifficultyStr(bool na, bool easy, bool normal, bool hard, bool harder, bool insane, bool demon);
	std::string getLengthStr(bool tiny, bool shortLen, bool medium, bool longLen);

	bool hasDownloadedLevel(int levelID);
	void markLevelAsDownloaded(int levelID);
	bool hasLikedLevel(int levelID);
	void markLevelAsLiked(int levelID);
	bool hasRatedLevel(int levelID);
	void markLevelAsRated(int levelID);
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
	cocos2d::CCScene* getSearchScene(char const* key);
	void storeUserNames(std::string userNames);
	std::string userNameForID(char const* userID);

	// online
	cocos2d::CCArray* createAndGetLevels(std::string levels);
	cocos2d::CCArray* createAndGetComments(std::string comments);
	cocos2d::CCArray* createAndGetScores(std::string scores, GJScoreType type);
	// takes the string by value and returns nothing in the binary, so callers' strings are left unchanged
	void removeDelimiterChars(std::string str, bool tilde);

	void getOnlineLevels(GJSearchObject* searchObject);
	void downloadLevel(int levelID);
	void uploadLevel(GJGameLevel* level);
	void updateLevel(GJGameLevel* level);
	void likeLevel(int levelID);
	void likeItem(LikeItemType type, int itemID, bool like);
	void rateLevel(int levelID, int rating);
	void setLevelStars(int levelID, int stars);
	void getLevelComments(int levelID, int page);
	void uploadComment(int levelID, std::string comment);
	void getLeaderboardScores(char const* type);
	void updateUserScore();

	void onGetOnlineLevelsCompleted(cocos2d::CCNode* sender, void* data);
	void onDownloadLevelCompleted(cocos2d::CCNode* sender, void* data);
	void onUploadLevelCompleted(cocos2d::CCNode* sender, void* data);
	void onUpdateLevelCompleted(cocos2d::CCNode* sender, void* data);
	void onLikeLevelCompleted(cocos2d::CCNode* sender, void* data);
	void onLikeItemCompleted(cocos2d::CCNode* sender, void* data);
	void onRateLevelCompleted(cocos2d::CCNode* sender, void* data);
	void onSetLevelStarsCompleted(cocos2d::CCNode* sender, void* data);
	void onGetLevelCommentsCompleted(cocos2d::CCNode* sender, void* data);
	void onUploadCommentCompleted(cocos2d::CCNode* sender, void* data);
	void onGetLeaderboardScoresCompleted(cocos2d::CCNode* sender, void* data);
	void onUpdateUserScoreCompleted(cocos2d::CCNode* sender, void* data);

	static cocos2d::CCDictionary* responseToDict(std::string response, bool p0);

	cocos2d::CCDictionary* m_mainLevels; // (GLM_01)
	cocos2d::CCDictionary* m_valueDict; // (GLM_04: downloaded/liked/rated flags, search filters)
	cocos2d::CCDictionary* m_timerDict;
	cocos2d::CCDictionary* m_knownUsers;
	cocos2d::CCDictionary* m_storedLevels;
	cocos2d::CCDictionary* m_pageInfo;
	cocos2d::CCDictionary* unk_0x100;
	cocos2d::CCDictionary* m_onlineLevels; // (GLM_03: saved levels)
	cocos2d::CCDictionary* m_downloadsActive;
	cocos2d::CCDictionary* m_uploadsActive;

	CC_SYNTHESIZE_READONLY(cocos2d::CCArray*, m_localLevels, LocalLevels); // (GLM_02)
	CC_SYNTHESIZE(std::string, m_lastSearchKey, LastSearchKey);
	CC_SYNTHESIZE(int, m_lastLeaderboard, LastLeaderboard);
	CC_SYNTHESIZE(LevelManagerDelegate*, m_delegate, Delegate);
	CC_SYNTHESIZE(LevelDownloadDelegate*, m_dlDelegate, DlDelegate);
	CC_SYNTHESIZE(LevelCommentDelegate*, m_commentDelegate, CommentDelegate);
	CC_SYNTHESIZE(CommentUploadDelegate*, m_commentUpDelegate, CommentUpDelegate);
	CC_SYNTHESIZE(LevelUploadDelegate*, m_upDelegate, UpDelegate);
	CC_SYNTHESIZE(LevelUpdateDelegate*, m_updateDelegate, UpdateDelegate);
	CC_SYNTHESIZE(LeaderboardManagerDelegate*, m_leaderboardDelegate, LeaderboardDelegate);
};

#endif
