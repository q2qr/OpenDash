#ifndef __GeometryDash__GJGameLevel__
#define __GeometryDash__GJGameLevel__

#include "cocos2d.h"
#include <stdio.h>

enum class GJLevelType {
    Default = 0,
    MainLevel = 1,
    LocalLevel = 2,
	SavedLevel = 3,
	// set by create(CCDictionary*) when the level string is empty (name from geode's GJLevelType)
	SearchResult = 4
};

class GJGameLevel : public cocos2d::CCNode {
public:
    GJGameLevel();
    virtual ~GJGameLevel();
    static GJGameLevel* create();
    static GJGameLevel* create(cocos2d::CCDictionary* dict);
    static GJGameLevel* createWithCoder(DS_Dictionary* dict);
    virtual bool init();

	virtual void encodeWithCoder(DS_Dictionary* dict);
	virtual bool canEncode();
	void dataLoaded(DS_Dictionary* dict);

	char const* getCoinKey(int coinNumber);
	void savePercentage(int percent, bool practiceMode);
	int getAverageDifficulty();
	static int getLengthKey(int length);
	static std::string lengthKeyToString(int key);
	void levelWasSubmitted();
	void levelWasAltered();
	// 1.93
	std::string getAudioFileName();
	std::string getSongName();
	std::string getExtraString();
	void parseExtraString(std::string str);
	void handleStatsConflict(GJGameLevel* other);
	int getLastBuildPageForTab(int tab);
	void setLastBuildPageForTab(int page, int tab);

    // le wall of CC_SYNTHESIZE
    // declaration order = vtable order = member order, don't shuffle
	CC_SYNTHESIZE_RETAIN(cocos2d::CCDictionary*, m_lastBuildSave, LastBuildSave); // 0xe8
    CC_SYNTHESIZE(int, m_levelID, LevelID); // 0xec
    CC_SYNTHESIZE(std::string, m_levelName, LevelName); // 0xf0
    CC_SYNTHESIZE(std::string, m_levelDesc, LevelDesc); // 0xf4
    CC_SYNTHESIZE(std::string, m_levelString, LevelString); // 0xf8
	CC_SYNTHESIZE(std::string, m_userName, UserName); // 0xfc
	CC_SYNTHESIZE(std::string, m_recordString, RecordString); // 0x100
	CC_SYNTHESIZE(std::string, m_uploadDate, UploadDate); // 0x104
	CC_SYNTHESIZE(std::string, m_updateDate, UpdateDate); // 0x108
	CC_SYNTHESIZE(int, m_userID, UserID); // 0x10c
    CC_SYNTHESIZE(int, m_difficulty, Difficulty); // 0x110
    CC_SYNTHESIZE(int, m_audioTrack, AudioTrack); // 0x114
	CC_SYNTHESIZE(int, m_songID, SongID); // 0x118, 1.93
	CC_SYNTHESIZE(int, m_levelRev, LevelRev); // 0x11c, 1.93
	CC_SYNTHESIZE(int, m_objectCount, ObjectCount); // 0x120, 1.93
	CC_SYNTHESIZE(int, m_order, Order); // 0x124, 1.93
	CC_SYNTHESIZE(int, m_ratings, Ratings); // 0x128
	CC_SYNTHESIZE(int, m_ratingsSum, RatingsSum); // 0x12c
    CC_SYNTHESIZE(int, m_downloads, Downloads); // 0x130
	CC_SYNTHESIZE(int, m_completes, Completes); // 0x134
	CC_SYNTHESIZE(bool, m_isEditable, IsEditable); // 0x138
	CC_SYNTHESIZE(bool, m_isVerified, IsVerified); // 0x139
	CC_SYNTHESIZE(bool, m_isUploaded, IsUploaded); // 0x13a
	CC_SYNTHESIZE(bool, m_hasBeenModified, HasBeenModified); // 0x13b, 1.93
	CC_SYNTHESIZE(int, m_levelVersion, LevelVersion); // 0x13c
	CC_SYNTHESIZE(int, m_gameVersion, GameVersion); // 0x140
	CC_SYNTHESIZE(int, m_attempts, Attempts); // 0x144
	CC_SYNTHESIZE(int, m_jumps, Jumps); // 0x148
    CC_SYNTHESIZE(int, m_normalPercent, NormalPercent); // 0x14c
	CC_SYNTHESIZE(int, m_practicePercent, PracticePercent); // 0x150
	CC_SYNTHESIZE(int, m_likes, Likes); // 0x154
	CC_SYNTHESIZE(int, m_dislikes, Dislikes); // 0x158
	CC_SYNTHESIZE(int, m_levelLength, LevelLength); // 0x15c
	CC_SYNTHESIZE(int, m_featured, Featured); // 0x160
	CC_SYNTHESIZE(bool, m_demon, Demon); // 0x164
    CC_SYNTHESIZE(int, m_stars, Stars); // 0x168
    CC_SYNTHESIZE(bool, m_autoLevel, AutoLevel); // 0x16c
    CC_SYNTHESIZE(int, m_coins, Coins); // 0x170
	CC_SYNTHESIZE(int, m_password, Password); // 0x174
	CC_SYNTHESIZE(int, m_originalLevel, OriginalLevel); // 0x178
	CC_SYNTHESIZE(bool, m_twoPlayerMode, TwoPlayerMode); // 0x17c
	CC_SYNTHESIZE(int, m_failedPasswordAttempts, FailedPasswordAttempts); // 0x180
	CC_SYNTHESIZE(bool, m_showedSongWarning, ShowedSongWarning); // 0x184, 1.93
	CC_SYNTHESIZE(int, m_starRatings, StarRatings); // 0x188
	CC_SYNTHESIZE(int, m_starRatingsSum, StarRatingsSum); // 0x18c
	CC_SYNTHESIZE(int, m_maxStarRatings, MaxStarRatings); // 0x190
	CC_SYNTHESIZE(int, m_minStarRatings, MinStarRatings); // 0x194
	CC_SYNTHESIZE(int, m_demonVotes, DemonVotes); // 0x198
	CC_SYNTHESIZE(int, m_rateStars, RateStars); // 0x19c, 1.93
	CC_SYNTHESIZE(bool, m_rateFeature, RateFeature); // 0x1a0, 1.93
	CC_SYNTHESIZE(std::string, m_rateUser, RateUser); // 0x1a4, 1.93
	CC_SYNTHESIZE(bool, m_dontSave, DontSave); // 0x1a8
	CC_SYNTHESIZE(bool, m_isHidden, IsHidden); // 0x1a9
	CC_SYNTHESIZE(int, m_requiredCoins, RequiredCoins); // 0x1ac
	CC_SYNTHESIZE(bool, m_isUnlocked, IsUnlocked); // 0x1b0
	CC_SYNTHESIZE(cocos2d::CCPoint, m_lastCameraPos, LastCameraPos); // 0x1b4
	CC_SYNTHESIZE(float, m_lastEditorZoom, LastEditorZoom); // 0x1bc
	CC_SYNTHESIZE(int, m_lastBuildTab, LastBuildTab); // 0x1c0
	CC_SYNTHESIZE(int, m_lastBuildPage, LastBuildPage); // 0x1c4
	CC_SYNTHESIZE(int, m_lastBuildGroupID, LastBuildGroupID); // 0x1c8, 1.93
	CC_SYNTHESIZE(GJLevelType, m_levelType, LevelType); // 0x1cc
	CC_SYNTHESIZE_READONLY(int, m_M_ID, M_ID); // 0x1d0
	CC_SYNTHESIZE(std::string, m_tempName, TempName); // 0x1d4, 1.93
	CC_SYNTHESIZE(int, m_capacity001, Capacity001); // 0x1d8, 1.93 (the four are the "extra string")
	CC_SYNTHESIZE(int, m_capacity002, Capacity002); // 0x1dc
	CC_SYNTHESIZE(int, m_capacity003, Capacity003); // 0x1e0
	CC_SYNTHESIZE(int, m_capacity004, Capacity004); // 0x1e4
};

#endif /* defined(__GeometryDash__GJGameLevel__) */
