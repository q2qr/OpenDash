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
    static GJGameLevel* create(cocos2d::CCDictionary* dict, bool decodePassword); // 2.011: arg 2 = key "27" is base64Enc'd (TODO: real name unknown)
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
	void handleStatsConflict(GJGameLevel* other);
	int getLastBuildPageForTab(int tab);
	void setLastBuildPageForTab(int page, int tab);
	// 2.011
	bool areCoinsVerified();
	void unverifyCoins();
	std::string getUnpackedLevelDescription();
	// normal percent is stored seeded (value + rand) and is not a synthesized property anymore
	int getNormalPercent();
	void setNormalPercent(int percent);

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
	CC_SYNTHESIZE(int, m_accountID, AccountID); // 0x110, 2.011
    CC_SYNTHESIZE(int, m_difficulty, Difficulty); // 0x114
    CC_SYNTHESIZE(int, m_audioTrack, AudioTrack); // 0x118
	CC_SYNTHESIZE(int, m_songID, SongID); // 0x11c, 1.93
	CC_SYNTHESIZE(int, m_levelRev, LevelRev); // 0x120, 1.93
	CC_SYNTHESIZE(int, m_objectCount, ObjectCount); // 0x124, 1.93
	CC_SYNTHESIZE(int, m_order, Order); // 0x128, 1.93
	CC_SYNTHESIZE(int, m_ratings, Ratings); // 0x12c
	CC_SYNTHESIZE(int, m_ratingsSum, RatingsSum); // 0x130
    CC_SYNTHESIZE(int, m_downloads, Downloads); // 0x134
	CC_SYNTHESIZE(int, m_completes, Completes); // 0x138
	CC_SYNTHESIZE(bool, m_isEditable, IsEditable); // 0x13c
	CC_SYNTHESIZE(bool, m_isVerified, IsVerified); // 0x13d
	CC_SYNTHESIZE(bool, m_isUploaded, IsUploaded); // 0x13e
	CC_SYNTHESIZE(bool, m_hasBeenModified, HasBeenModified); // 0x13f, 1.93
	CC_SYNTHESIZE(int, m_levelVersion, LevelVersion); // 0x140
	CC_SYNTHESIZE(int, m_gameVersion, GameVersion); // 0x144
	CC_SYNTHESIZE(int, m_attempts, Attempts); // 0x148
	CC_SYNTHESIZE(int, m_jumps, Jumps); // 0x14c
	CC_SYNTHESIZE(bool, m_wasCheatReset, WasCheatReset); // 0x150, 2.011
	int m_normalPercent; // 0x154, 2.011: plain value
	int m_normalPercentRand; // 0x158, 2.011: random offset
	int m_normalPercentSeed; // 0x15c, 2.011: value + offset (what getNormalPercent reads)
	CC_SYNTHESIZE(int, m_practicePercent, PracticePercent); // 0x160
	CC_SYNTHESIZE(int, m_likes, Likes); // 0x164
	CC_SYNTHESIZE(int, m_dislikes, Dislikes); // 0x168
	CC_SYNTHESIZE(int, m_levelLength, LevelLength); // 0x16c
	CC_SYNTHESIZE(int, m_featured, Featured); // 0x170
	CC_SYNTHESIZE(bool, m_demon, Demon); // 0x174
    CC_SYNTHESIZE(int, m_stars, Stars); // 0x178
    CC_SYNTHESIZE(bool, m_autoLevel, AutoLevel); // 0x17c
    CC_SYNTHESIZE(int, m_coins, Coins); // 0x180
	CC_SYNTHESIZE(int, m_coinsVerified, CoinsVerified); // 0x184, 2.011
	CC_SYNTHESIZE(int, m_password, Password); // 0x188
	CC_SYNTHESIZE(int, m_originalLevel, OriginalLevel); // 0x18c
	CC_SYNTHESIZE(bool, m_twoPlayerMode, TwoPlayerMode); // 0x190
	CC_SYNTHESIZE(int, m_failedPasswordAttempts, FailedPasswordAttempts); // 0x194
	CC_SYNTHESIZE(int, m_coin1Verified, Coin1Verified); // 0x198, 2.011
	CC_SYNTHESIZE(int, m_coin2Verified, Coin2Verified); // 0x19c, 2.011
	CC_SYNTHESIZE(int, m_coin3Verified, Coin3Verified); // 0x1a0, 2.011
	CC_SYNTHESIZE(int, m_requestedStars, RequestedStars); // 0x1a4, 2.011
	CC_SYNTHESIZE(bool, m_showedSongWarning, ShowedSongWarning); // 0x1a8, 1.93
	CC_SYNTHESIZE(int, m_starRatings, StarRatings); // 0x1ac
	CC_SYNTHESIZE(int, m_starRatingsSum, StarRatingsSum); // 0x1b0
	CC_SYNTHESIZE(int, m_maxStarRatings, MaxStarRatings); // 0x1b4
	CC_SYNTHESIZE(int, m_minStarRatings, MinStarRatings); // 0x1b8
	CC_SYNTHESIZE(int, m_demonVotes, DemonVotes); // 0x1bc
	CC_SYNTHESIZE(int, m_rateStars, RateStars); // 0x1c0, 1.93
	CC_SYNTHESIZE(bool, m_rateFeature, RateFeature); // 0x1c4, 1.93
	CC_SYNTHESIZE(std::string, m_rateUser, RateUser); // 0x1c8, 1.93
	CC_SYNTHESIZE(bool, m_dontSave, DontSave); // 0x1cc
	CC_SYNTHESIZE(bool, m_isHidden, IsHidden); // 0x1cd
	CC_SYNTHESIZE(int, m_requiredCoins, RequiredCoins); // 0x1d0
	CC_SYNTHESIZE(bool, m_isUnlocked, IsUnlocked); // 0x1d4
	CC_SYNTHESIZE(cocos2d::CCPoint, m_lastCameraPos, LastCameraPos); // 0x1d8
	CC_SYNTHESIZE(float, m_lastEditorZoom, LastEditorZoom); // 0x1e0
	CC_SYNTHESIZE(int, m_lastBuildTab, LastBuildTab); // 0x1e4
	CC_SYNTHESIZE(int, m_lastBuildPage, LastBuildPage); // 0x1e8
	CC_SYNTHESIZE(int, m_lastBuildGroupID, LastBuildGroupID); // 0x1ec, 1.93
	CC_SYNTHESIZE(GJLevelType, m_levelType, LevelType); // 0x1f0
	CC_SYNTHESIZE_READONLY(int, m_M_ID, M_ID); // 0x1f4
	CC_SYNTHESIZE(std::string, m_tempName, TempName); // 0x1f8, 1.93
	CC_SYNTHESIZE(std::string, m_capacityString, CapacityString); // 0x1fc, 2.011 (replaces 1.93's capacity001..004)
};

#endif /* defined(__GeometryDash__GJGameLevel__) */
