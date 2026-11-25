#include "GJGameLevel.h"
#include "GameLevelManager.h"
USING_NS_CC;

// file-local counter backing m_M_ID (unnamed .bss int in the binary, name is ours)
static int s_levelMID = 0;

GJGameLevel::GJGameLevel()
{
	m_levelID = 0;
	m_levelName = "";
	m_levelDesc = "";
	m_levelString = "";
	m_userName = "";
	m_userID = 0;
	m_difficulty = 0;
	m_audioTrack = 0;
	m_ratings = 0;
	m_ratingsSum = 0;
	m_downloads = 0;
	m_completes = 0;
	m_isEditable = false;
	m_isVerified = false;
	m_isUploaded = false;
	m_levelVersion = 0;
	m_gameVersion = 0;
	m_attempts = 0;
	m_normalPercent = 0;
	m_practicePercent = 0;
	m_likes = 0;
	m_dislikes = 0;
	m_levelLength = 0;
	m_demon = false;
	m_stars = 0;
	m_lastEditorZoom = 0.0f;
	m_levelType = GJLevelType::Default;
	m_M_ID = 0;
}

GJGameLevel::~GJGameLevel()
{
}

GJGameLevel* GJGameLevel::create()
{
	GJGameLevel* pRet = new GJGameLevel();
	if (pRet->init()) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

bool GJGameLevel::init()
{
	m_levelName = "";
	m_levelDesc = "";
	m_levelString = "";
	m_levelVersion = 1;
	m_M_ID = s_levelMID++;
	m_levelType = GJLevelType::Default;
	return true;
}

GJGameLevel* GJGameLevel::create(CCDictionary* dict)
{
	int levelID = dict->valueForKey("1")->intValue();
	std::string levelName = dict->valueForKey("2")->getCString();
	std::string levelDesc = dict->valueForKey("3")->getCString();
	std::string levelString = dict->valueForKey("4")->getCString();
	int levelVersion = dict->valueForKey("5")->intValue();
	int userID = dict->valueForKey("6")->intValue();
	int ratings = dict->valueForKey("8")->intValue();
	int ratingsSum = dict->valueForKey("9")->intValue();
	int downloads = dict->valueForKey("10")->intValue();
	int completes = dict->valueForKey("11")->intValue();
	int audioTrack = dict->valueForKey("12")->intValue();
	int gameVersion = dict->valueForKey("13")->intValue();
	int likes = dict->valueForKey("14")->intValue();
	int dislikes = dict->valueForKey("16")->intValue();
	int levelLength = dict->valueForKey("15")->intValue();
	bool demon = dict->valueForKey("17")->boolValue();
	int stars = dict->valueForKey("18")->intValue();

	GJGameLevel* level = GJGameLevel::create();
	level->setLevelID(levelID);
	level->setLevelName(levelName);
	level->setLevelVersion(levelVersion);
	level->setLevelDesc(levelDesc);
	level->setLevelString(levelString);
	level->setUserID(userID);
	level->setUserName(GameLevelManager::sharedState()->userNameForID(CCString::createWithFormat("%i", userID)->getCString()));
	level->setRatings(ratings);
	level->setRatingsSum(ratingsSum);
	level->setDownloads(downloads);
	level->setCompletes(completes);
	level->setAudioTrack(audioTrack);
	level->setGameVersion(gameVersion);
	level->setLikes(likes);
	level->setDislikes(dislikes);
	level->setLevelLength(levelLength);
	level->setDemon(demon);
	level->setStars(stars);

	// TODO: the binary copies levelString into a temporary before comparing it against std::string("")
	// (looks like an inlined helper taking both strings by value); the result is the same as this.
	if (levelString == std::string(""))
		level->setLevelType(GJLevelType::SearchResult);
	else
		level->setLevelType(GJLevelType::SavedLevel);

	return level;
}

GJGameLevel* GJGameLevel::createWithCoder(DS_Dictionary* dict)
{
	GJGameLevel* level = GJGameLevel::create();
	level->setLevelID(dict->getIntegerForKey("k1"));
	level->setLevelName(dict->getStringForKey("k2"));
	level->setLevelDesc(dict->getStringForKey("k3"));
	level->setLevelString(dict->getStringForKey("k4"));
	level->setUserName(dict->getStringForKey("k5"));
	level->setUserID(dict->getIntegerForKey("k6"));
	level->setDifficulty(dict->getIntegerForKey("k7"));
	level->setAudioTrack(dict->getIntegerForKey("k8"));
	level->setRatings(dict->getIntegerForKey("k9"));
	level->setRatingsSum(dict->getIntegerForKey("k10"));
	level->setDownloads(dict->getIntegerForKey("k11"));
	level->setCompletes(dict->getIntegerForKey("k12"));
	level->setIsEditable(dict->getBoolForKey("k13"));
	level->setIsVerified(dict->getBoolForKey("k14"));
	level->setIsUploaded(dict->getBoolForKey("k15"));
	level->setAttempts(dict->getIntegerForKey("k18"));
	level->setNormalPercent(dict->getIntegerForKey("k19"));
	level->setPracticePercent(dict->getIntegerForKey("k20"));
	level->setLikes(dict->getIntegerForKey("k22"));
	level->setDislikes(dict->getIntegerForKey("k24"));
	level->setLevelLength(dict->getIntegerForKey("k23"));
	level->setLevelType((GJLevelType)dict->getIntegerForKey("k21"));
	level->setLevelVersion(dict->getIntegerForKey("k16"));
	level->setGameVersion(dict->getIntegerForKey("k17"));
	level->setDemon(dict->getBoolForKey("k25"));
	level->setStars(dict->getIntegerForKey("k26"));
	return level;
}

void GJGameLevel::encodeWithCoder(DS_Dictionary* dict)
{
	dict->setIntegerForKey("kCEK", 4);
	dict->setIntegerForKey("k1", m_levelID);
	dict->setStringForKey("k2", m_levelName);
	dict->setStringForKey("k3", m_levelDesc);
	dict->setStringForKey("k4", m_levelString);
	dict->setStringForKey("k5", m_userName);
	dict->setIntegerForKey("k6", m_userID);
	dict->setIntegerForKey("k7", m_difficulty);
	dict->setIntegerForKey("k8", m_audioTrack);
	dict->setIntegerForKey("k9", m_ratings);
	dict->setIntegerForKey("k10", m_ratingsSum);
	dict->setIntegerForKey("k11", m_downloads);
	dict->setIntegerForKey("k12", m_completes);
	dict->setBoolForKey("k13", m_isEditable);
	dict->setBoolForKey("k14", m_isVerified);
	dict->setBoolForKey("k15", m_isUploaded);
	dict->setIntegerForKey("k18", m_attempts);
	dict->setIntegerForKey("k19", m_normalPercent);
	dict->setIntegerForKey("k20", m_practicePercent);
	dict->setIntegerForKey("k22", m_likes);
	dict->setIntegerForKey("k24", m_dislikes);
	dict->setIntegerForKey("k23", m_levelLength);
	dict->setIntegerForKey("k21", (int)m_levelType);
	dict->setIntegerForKey("k16", m_levelVersion);
	dict->setIntegerForKey("k17", m_gameVersion);
	dict->setBoolForKey("k25", m_demon);
	dict->setIntegerForKey("k26", m_stars);
}

bool GJGameLevel::canEncode()
{
	return true;
}

void GJGameLevel::levelWasSubmitted()
{
	m_isUploaded = true;
}

void GJGameLevel::levelWasAltered()
{
	m_isVerified = false;
	if (m_isUploaded) {
		m_isUploaded = false;
		m_levelVersion++;
	}
}

void GJGameLevel::savePercentage(int percent, bool practiceMode)
{
	percent = MAX(0, MIN(percent, 100));

	if (practiceMode) {
		if (m_practicePercent < percent) {
			CCLog("New Practice Mode record! %i", percent);
			m_practicePercent = percent;
		}
	}
	else {
		if (m_normalPercent < percent) {
			CCLog("New Normal Mode record! %i", percent);
			m_normalPercent = percent;
		}
	}
}

int GJGameLevel::getLengthKey(int length)
{
	int seconds = (int)roundf(((float)length + 340.0f) / 311.0f);
	if (seconds < 10)
		return 0;
	if (seconds < 30)
		return 1;
	if (seconds < 60)
		return 2;
	return 3;
}

std::string GJGameLevel::lengthKeyToString(int key)
{
	switch (key) {
		case 0: return "Tiny";
		case 1: return "Short";
		case 2: return "Medium";
		default: return "Long";
	}
}

int GJGameLevel::getAverageDifficulty()
{
	if (m_ratings > 4)
		return roundf((float)m_ratingsSum / (float)m_ratings);
	return 0;
}
