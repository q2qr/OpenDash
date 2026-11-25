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

	void savePercentage(int percent, bool practiceMode);
	int getAverageDifficulty();
	static int getLengthKey(int length);
	static std::string lengthKeyToString(int key);
	void levelWasSubmitted();
	void levelWasAltered();

    // le wall of CC_SYNTHESIZE
    // declaration order = vtable order = member order, don't shuffle
    CC_SYNTHESIZE(int, m_levelID, LevelID);
    CC_SYNTHESIZE(std::string, m_levelName, LevelName);
    CC_SYNTHESIZE(std::string, m_levelDesc, LevelDesc);
    CC_SYNTHESIZE(std::string, m_levelString, LevelString);
	CC_SYNTHESIZE(std::string, m_userName, UserName);
	CC_SYNTHESIZE(int, m_userID, UserID);
    CC_SYNTHESIZE(int, m_difficulty, Difficulty);
    CC_SYNTHESIZE(int, m_audioTrack, AudioTrack);
	CC_SYNTHESIZE(int, m_ratings, Ratings);
	CC_SYNTHESIZE(int, m_ratingsSum, RatingsSum);
    CC_SYNTHESIZE(int, m_downloads, Downloads);
	CC_SYNTHESIZE(int, m_completes, Completes);
	CC_SYNTHESIZE(bool, m_isEditable, IsEditable);
	CC_SYNTHESIZE(bool, m_isVerified, IsVerified);
	CC_SYNTHESIZE(bool, m_isUploaded, IsUploaded);
	CC_SYNTHESIZE(int, m_levelVersion, LevelVersion);
	CC_SYNTHESIZE(int, m_gameVersion, GameVersion);
	CC_SYNTHESIZE(int, m_attempts, Attempts);
    CC_SYNTHESIZE(int, m_normalPercent, NormalPercent);
	CC_SYNTHESIZE(int, m_practicePercent, PracticePercent);
	CC_SYNTHESIZE(int, m_likes, Likes);
	CC_SYNTHESIZE(int, m_dislikes, Dislikes);
	CC_SYNTHESIZE(int, m_levelLength, LevelLength);
	CC_SYNTHESIZE(bool, m_demon, Demon);
    CC_SYNTHESIZE(int, m_stars, Stars);
	CC_SYNTHESIZE(cocos2d::CCPoint, m_lastCameraPos, LastCameraPos);
	CC_SYNTHESIZE(float, m_lastEditorZoom, LastEditorZoom);
	CC_SYNTHESIZE(GJLevelType, m_levelType, LevelType);
	CC_SYNTHESIZE_READONLY(int, m_M_ID, M_ID);
};

#endif /* defined(__GeometryDash__GJGameLevel__) */
