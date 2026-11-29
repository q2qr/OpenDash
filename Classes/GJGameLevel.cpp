#include "GJGameLevel.h"
#include "GameLevelManager.h"
#include "GameManager.h"

USING_NS_CC;

// file-local counter backing m_M_ID (unnamed .bss int in the binary, name is ours)
static int s_levelMID = 0;

// local (non-exported) helper in the binary, only used by create(CCDictionary*).
// replaces every ',' with ':' in the server's upload/update date strings. name is ours.
static const char* fixDateString(const char* str)
{
	std::string result = str;
	std::string from = ",";
	std::string to = ":";

	size_t pos = 0;
	while ((pos = result.find(from, pos)) != std::string::npos) {
		result.replace(pos, from.length(), to);
		pos += to.length();
	}

	return CCString::create(result.c_str())->getCString();
}

GJGameLevel::GJGameLevel()
{
	m_lastBuildSave = NULL;
	m_levelID = 0;
	m_levelName = "";
	m_levelDesc = "";
	m_levelString = "";
	m_userName = "";
	m_recordString = "";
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
	// m_buildVersion is not initialized here in the binary
	m_attempts = 0;
	m_jumps = 0;
	m_normalPercent = 0;
	m_practicePercent = 0;
	m_likes = 0;
	m_dislikes = 0;
	m_levelLength = 0;
	m_featured = 0;
	m_demon = false;
	m_stars = 0;
	m_autoLevel = false;
	m_coins = 0;
	m_levelSize = 0;
	m_password = 0;
	m_originalLevel = 0;
	m_twoPlayerMode = false;
	m_failedPasswordAttempts = 0;
	m_starRatings = 0;
	m_starRatingsSum = 0;
	m_maxStarRatings = 0;
	m_minStarRatings = 0;
	m_demonVotes = 0;
	m_dontSave = false;
	m_isHidden = false;
	m_requiredCoins = 0;
	m_isUnlocked = false;
	m_lastEditorZoom = 0.0f;
	m_lastBuildTab = 0;
	m_lastBuildPage = 0;
	m_levelType = GJLevelType::Default;
	m_M_ID = 0;
}

GJGameLevel::~GJGameLevel()
{
	CC_SAFE_RELEASE(m_lastBuildSave);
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
	m_attempts = 0;
	m_jumps = 0;
	m_coins = 0;
	m_stars = 0;
	m_demon = false;
	m_levelSize = 0;
	m_dontSave = false;
	m_isHidden = false;
	setLastBuildSave(CCDictionary::create());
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
	std::string recordString = dict->valueForKey("26")->getCString();
	std::string uploadDate = dict->valueForKey("28")->getCString();
	std::string updateDate = dict->valueForKey("29")->getCString();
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
	int featured = dict->valueForKey("19")->intValue();
	bool autoLevel = dict->valueForKey("25")->boolValue();
	int password = dict->valueForKey("27")->intValue();
	int originalLevel = dict->valueForKey("30")->intValue();
	bool twoPlayerMode = dict->valueForKey("31")->boolValue();

	GJGameLevel* level = GJGameLevel::create();
	level->setLevelID(levelID);
	level->setLevelName(levelName);
	level->setLevelVersion(levelVersion);
	level->setLevelDesc(levelDesc);
	level->setLevelString(levelString);
	level->setUserID(userID);
	level->setUserName(GameLevelManager::sharedState()->userNameForID(CCString::createWithFormat("%i", userID)->getCString()));
	level->setRecordString(recordString);
	level->setRatings(ratings);
	level->setRatingsSum(ratingsSum);
	level->setDownloads(downloads);
	level->setCompletes(completes);
	level->setAudioTrack(audioTrack);
	level->setTwoPlayerMode(twoPlayerMode);
	level->setGameVersion(gameVersion);
	level->setLikes(likes);
	level->setDislikes(dislikes);
	level->setLevelLength(levelLength);
	level->setDemon(demon);
	level->setStars(stars);
	level->setFeatured(featured);
	level->setAutoLevel(autoLevel);
	level->setPassword(password);
	level->setOriginalLevel(originalLevel);

	if (uploadDate.length() != 0)
		level->setUploadDate(fixDateString(uploadDate.c_str()));
	if (updateDate.length() != 0)
		level->setUpdateDate(fixDateString(updateDate.c_str()));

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
	level->dataLoaded(dict);
	return level;
}

void GJGameLevel::encodeWithCoder(DS_Dictionary* dict)
{
	dict->setIntegerForKey("kCEK", 4);
	dict->setIntegerForKey("k1", m_levelID);
	dict->setStringForKey("k2", m_levelName);
	dict->setStringForKey("k3", m_levelDesc);
	if (m_isHidden || m_dontSave || m_levelType == GJLevelType::MainLevel || GameManager::sharedState()->getQuickSave())
		dict->setStringForKey("k4", "");
	else
		dict->setStringForKey("k4", m_levelString);
	dict->setStringForKey("k5", m_userName);
	dict->setStringForKey("k34", m_recordString);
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
	dict->setIntegerForKey("k36", m_jumps);
	dict->setIntegerForKey("k19", m_normalPercent);
	dict->setIntegerForKey("k20", m_practicePercent);
	dict->setIntegerForKey("k22", m_likes);
	dict->setIntegerForKey("k24", m_dislikes);
	dict->setIntegerForKey("k23", m_levelLength);
	dict->setIntegerForKey("k21", (int)m_levelType);
	dict->setIntegerForKey("k16", m_levelVersion);
	dict->setIntegerForKey("k17", m_gameVersion);
	// read back into m_buildVersion by dataLoaded
	dict->setIntegerForKey("k40", 12);
	dict->setBoolForKey("k25", m_demon);
	dict->setIntegerForKey("k26", m_stars);
	dict->setIntegerForKey("k27", m_featured);
	dict->setBoolForKey("k33", m_autoLevel);
	dict->setBoolForKey("k35", m_isHidden);
	dict->setIntegerForKey("k39", m_levelSize);
	dict->setIntegerForKey("k41", m_password);
	dict->setIntegerForKey("k42", m_originalLevel);
	dict->setBoolForKey("k43", m_twoPlayerMode);

	if (m_levelType == GJLevelType::MainLevel) {
		dict->setBoolForKey("k38", m_isUnlocked);
		dict->setIntegerForKey("k37", m_requiredCoins);
	}

	if (m_levelType == GJLevelType::LocalLevel) {
		dict->setFloatForKey("kI1", m_lastCameraPos.x);
		dict->setFloatForKey("kI2", m_lastCameraPos.y);
		dict->setFloatForKey("kI3", m_lastEditorZoom);
		dict->setIntegerForKey("kI4", m_lastBuildPage);
		dict->setIntegerForKey("kI5", m_lastBuildTab);
		dict->setDictForKey("kI6", m_lastBuildSave);
	}
}

bool GJGameLevel::canEncode()
{
	return true;
}

void GJGameLevel::dataLoaded(DS_Dictionary* dict)
{
	m_levelID = dict->getIntegerForKey("k1");
	m_levelName = dict->getStringForKey("k2");
	m_levelDesc = dict->getStringForKey("k3");
	m_levelString = dict->getStringForKey("k4");
	m_userName = dict->getStringForKey("k5");
	m_recordString = dict->getStringForKey("k34");
	m_userID = dict->getIntegerForKey("k6");
	m_difficulty = dict->getIntegerForKey("k7");
	m_audioTrack = dict->getIntegerForKey("k8");
	m_ratings = dict->getIntegerForKey("k9");
	m_ratingsSum = dict->getIntegerForKey("k10");
	m_downloads = dict->getIntegerForKey("k11");
	m_completes = dict->getIntegerForKey("k12");
	m_isEditable = dict->getBoolForKey("k13");
	m_isVerified = dict->getBoolForKey("k14");
	m_isUploaded = dict->getBoolForKey("k15");
	m_attempts = dict->getIntegerForKey("k18");
	m_normalPercent = dict->getIntegerForKey("k19");
	m_practicePercent = dict->getIntegerForKey("k20");
	m_jumps = dict->getIntegerForKey("k36");
	m_likes = dict->getIntegerForKey("k22");
	m_dislikes = dict->getIntegerForKey("k24");
	m_levelLength = dict->getIntegerForKey("k23");
	m_levelType = (GJLevelType)dict->getIntegerForKey("k21");
	m_levelVersion = dict->getIntegerForKey("k16");
	m_gameVersion = dict->getIntegerForKey("k17");
	m_buildVersion = dict->getIntegerForKey("k40");
	m_demon = dict->getBoolForKey("k25");
	m_stars = dict->getIntegerForKey("k26");
	m_featured = dict->getIntegerForKey("k27");
	m_autoLevel = dict->getBoolForKey("k33");
	m_isHidden = dict->getBoolForKey("k35");
	m_password = dict->getIntegerForKey("k41");
	m_originalLevel = dict->getIntegerForKey("k42");
	m_twoPlayerMode = dict->getBoolForKey("k43");
	m_levelSize = dict->getIntegerForKey("k39");

	if (!m_levelSize && m_buildVersion)
		updateLevelSize();

	if (m_levelType == GJLevelType::MainLevel) {
		m_isUnlocked = dict->getBoolForKey("k38");
		m_requiredCoins = dict->getIntegerForKey("k37");
	}

	if (m_levelType == GJLevelType::LocalLevel) {
		m_lastCameraPos = CCPoint(dict->getFloatForKey("kI1"), dict->getFloatForKey("kI2"));
		m_lastEditorZoom = dict->getFloatForKey("kI3");
		m_lastBuildPage = dict->getIntegerForKey("kI4");
		m_lastBuildTab = dict->getIntegerForKey("kI5");
		setLastBuildSave(dict->getDictForKey("kI6"));
	}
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
		if (m_practicePercent < percent)
			m_practicePercent = percent;
	}
	else {
		if (m_normalPercent < percent)
			m_normalPercent = percent;
	}
}

int GJGameLevel::getLengthKey(int length)
{
	int seconds = roundf((length + 340) / 311);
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

char const* GJGameLevel::getCoinKey(int coinNumber)
{
	return CCString::createWithFormat("%i_%i", m_levelID, coinNumber)->getCString();
}

void GJGameLevel::updateLevelSize()
{
	m_levelSize = floorf(strlen(m_levelString.c_str()) * 0.152f);
}

bool GJGameLevel::levelIsValid()
{
	return m_levelSize == (int)floorf(strlen(m_levelString.c_str()) * 0.152f);
}

int GJGameLevel::getLastBuildPageForTab(int tab)
{
	return m_lastBuildSave->valueForKey(CCString::createWithFormat("%i", tab)->getCString())->intValue();
}

void GJGameLevel::setLastBuildPageForTab(int page, int tab)
{
	m_lastBuildSave->setObject(CCString::createWithFormat("%i", page), CCString::createWithFormat("%i", tab)->getCString());
}
