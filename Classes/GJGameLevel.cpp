#include "GJGameLevel.h"
#include "GameLevelManager.h"
#include "GameManager.h"
#include "LevelTools.h"
#include "MusicDownloadManager.h"
#include "SongInfoObject.h"
#include "support/zip_support/ZipUtils.h"

USING_NS_CC;

// file-local counter backing m_M_ID (unnamed .bss int in the binary, name is ours)
static int s_levelMID = 0;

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
	m_accountID = 0;
	m_difficulty = 0;
	m_audioTrack = 0;
	m_songID = 0;
	m_levelRev = 0;
	m_objectCount = 0;
	m_order = 0;
	m_ratings = 0;
	m_ratingsSum = 0;
	m_downloads = 0;
	m_completes = 0;
	m_isEditable = false;
	m_isVerified = false;
	m_isUploaded = false;
	m_hasBeenModified = false;
	m_levelVersion = 0;
	m_gameVersion = 0;
	m_attempts = 0;
	m_jumps = 0;
	m_wasCheatReset = false;
	m_normalPercent = 0;
	m_normalPercentRand = 0;
	m_normalPercentSeed = 0;
	m_practicePercent = 0;
	m_likes = 0;
	m_dislikes = 0;
	m_levelLength = 0;
	m_featured = 0;
	m_demon = false;
	m_stars = 0;
	m_autoLevel = false;
	m_coins = 0;
	m_coinsVerified = 0;
	m_password = 0;
	m_originalLevel = 0;
	m_twoPlayerMode = false;
	m_failedPasswordAttempts = 0;
	m_coin1Verified = 0;
	m_coin2Verified = 0;
	m_coin3Verified = 0;
	m_requestedStars = 0;
	m_showedSongWarning = false;
	m_starRatings = 0;
	m_starRatingsSum = 0;
	m_maxStarRatings = 0;
	m_minStarRatings = 0;
	m_demonVotes = 0;
	m_rateStars = 0;
	m_rateFeature = false;
	m_dontSave = false;
	m_isHidden = false;
	m_requiredCoins = 0;
	m_isUnlocked = false;
	m_lastEditorZoom = 0.0f;
	m_lastBuildTab = 0;
	m_lastBuildPage = 0;
	m_lastBuildGroupID = 0;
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
	m_dontSave = false;
	m_isHidden = false;
	setLastBuildSave(CCDictionary::create());
	return true;
}

// 2.011 @0x30a4e0
GJGameLevel* GJGameLevel::create(CCDictionary* dict, bool decodePassword)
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
	int coins = dict->valueForKey("37")->intValue();
	bool coinsVerified = dict->valueForKey("38")->boolValue();
	int featured = dict->valueForKey("19")->intValue();
	bool autoLevel = dict->valueForKey("25")->boolValue();
	int requestedStars = dict->valueForKey("39")->intValue();

	int password;
	if (decodePassword) {
		std::string pass = dict->valueForKey("27")->getCString();
		if (pass.length() > 1)
			password = atoi(ZipUtils::base64DecodeEnc(pass, "26364").c_str());
		else
			password = 0;
	}
	else {
		password = dict->valueForKey("27")->intValue();
	}

	int originalLevel = dict->valueForKey("30")->intValue();
	bool twoPlayerMode = dict->valueForKey("31")->boolValue();
	int songID = dict->valueForKey("35")->intValue();
	std::string capacityString = dict->valueForKey("36")->getCString();

	GJGameLevel* level = GJGameLevel::create();
	level->setLevelID(levelID);
	level->setLevelName(levelName);
	level->setLevelVersion(levelVersion);
	level->setLevelDesc(levelDesc);
	level->setLevelString(levelString);
	level->setUserID(userID);
	level->setUserName(GameLevelManager::sharedState()->userNameForUserID(userID));
	level->setAccountID(GameLevelManager::sharedState()->accountIDForUserID(userID));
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
	level->setSongID(songID);
	level->setCoins(coins);
	level->setCoinsVerified(coinsVerified);
	level->setRequestedStars(requestedStars);
	level->setCapacityString(capacityString);
	level->setUploadDate(uploadDate);
	level->setUpdateDate(updateDate);

	// the binary compares a copy of levelString against std::string("")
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

// 2.011 @0x30eac0
void GJGameLevel::encodeWithCoder(DS_Dictionary* dict)
{
	dict->setIntegerForKey("kCEK", 4);
	dict->setIntegerForKey("k1", m_levelID);
	dict->setBoolForKey("k35", m_isHidden);
	dict->setIntegerForKey("k18", m_attempts);
	dict->setIntegerForKey("k36", m_jumps);
	dict->setIntegerForKey("k19", getNormalPercent());
	dict->setIntegerForKey("k20", m_practicePercent);
	if (m_demon)
		dict->setBoolForKey("k25", true);
	if (m_stars > 0)
		dict->setIntegerForKey("k26", m_stars);
	if (m_wasCheatReset)
		dict->setBoolForKey("k68", true);

	// 2.011: hidden levels only keep the stats above
	if (m_isHidden)
		return;

	// a nameless level is saved under its temp name, or "Unknown"
	if (m_levelName.length() == 0) {
		if (m_tempName.length() != 0)
			m_levelName = m_tempName;
		else
			m_levelName.assign("Unknown", 7);
	}
	dict->setStringForKey("k2", m_levelName);
	dict->setStringForKey("k3", m_levelDesc);
	if ((m_isHidden || m_dontSave || m_levelType == GJLevelType::MainLevel || GameManager::sharedState()->getQuickSave())
		&& m_levelType != GJLevelType::LocalLevel)
		dict->setStringForKey("k4", "");
	else
		dict->setStringForKey("k4", m_levelString);
	dict->setStringForKey("k5", m_userName);
	if (!GameManager::sharedState()->getQuickSave())
		dict->setStringForKey("k34", m_recordString);
	dict->setIntegerForKey("k6", m_userID);
	dict->setIntegerForKey("k60", m_accountID);
	dict->setIntegerForKey("k7", m_difficulty);
	dict->setIntegerForKey("k8", m_audioTrack);
	dict->setIntegerForKey("k9", m_ratings);
	dict->setIntegerForKey("k10", m_ratingsSum);
	dict->setIntegerForKey("k11", m_downloads);
	dict->setIntegerForKey("k12", m_completes);
	dict->setBoolForKey("k13", m_isEditable);
	dict->setBoolForKey("k14", m_isVerified);
	dict->setBoolForKey("k15", m_isUploaded);
	dict->setIntegerForKey("k22", m_likes);
	dict->setIntegerForKey("k24", m_dislikes);
	dict->setIntegerForKey("k23", m_levelLength);
	dict->setIntegerForKey("k21", (int)m_levelType);
	dict->setIntegerForKey("k16", m_levelVersion);
	dict->setIntegerForKey("k17", m_gameVersion);
	dict->setIntegerForKey("k64", m_coins);
	dict->setBoolForKey("k65", m_coinsVerified != 0);
	dict->setIntegerForKey("k27", m_featured);
	dict->setBoolForKey("k33", m_autoLevel);
	dict->setIntegerForKey("k41", m_password);
	dict->setIntegerForKey("k42", m_originalLevel);
	dict->setBoolForKey("k43", m_twoPlayerMode);
	dict->setIntegerForKey("k45", m_songID);
	// save-format version, checked by dataLoaded (<= 14 converts old level strings, <= 26 encodes plain descriptions)
	dict->setIntegerForKey("k50", 29);
	dict->setIntegerForKey("k46", m_levelRev);
	dict->setBoolForKey("k47", m_hasBeenModified);
	dict->setIntegerForKey("k48", m_objectCount);
	dict->setStringForKey("k67", m_capacityString);
	dict->setIntegerForKey("k66", m_requestedStars);

	if (m_levelType == GJLevelType::MainLevel) {
		dict->setBoolForKey("k38", m_isUnlocked);
		dict->setIntegerForKey("k37", m_requiredCoins);
	}
	else if (m_levelType == GJLevelType::LocalLevel) {
		dict->setFloatForKey("kI1", m_lastCameraPos.x);
		dict->setFloatForKey("kI2", m_lastCameraPos.y);
		dict->setFloatForKey("kI3", m_lastEditorZoom);
		dict->setIntegerForKey("kI4", m_lastBuildPage);
		dict->setIntegerForKey("kI5", m_lastBuildTab);
		dict->setIntegerForKey("kI7", m_lastBuildGroupID);
		dict->setDictForKey("kI6", m_lastBuildSave);
		dict->setBoolForKey("k61", m_coin1Verified != 0);
		dict->setBoolForKey("k62", m_coin2Verified != 0);
		dict->setBoolForKey("k63", m_coin3Verified != 0);
	}
}

bool GJGameLevel::canEncode()
{
	return true;
}

// 2.011 @0x310f30
void GJGameLevel::dataLoaded(DS_Dictionary* dict)
{
	m_isHidden = dict->getBoolForKey("k35");
	m_levelID = dict->getIntegerForKey("k1");
	m_attempts = dict->getIntegerForKey("k18");
	setNormalPercent(dict->getIntegerForKey("k19"));
	m_practicePercent = dict->getIntegerForKey("k20");
	m_jumps = dict->getIntegerForKey("k36");
	m_demon = dict->getBoolForKey("k25");
	m_stars = dict->getIntegerForKey("k26");
	m_wasCheatReset = dict->getBoolForKey("k68");

	// 2.011: hidden levels only saved the stats above (see encodeWithCoder)
	if (!m_isHidden) {
		m_levelName = dict->getStringForKey("k2");
		m_levelDesc = dict->getStringForKey("k3");
		m_levelString = dict->getStringForKey("k4");
		m_userName = dict->getStringForKey("k5");
		m_recordString = dict->getStringForKey("k34");
		m_coins = dict->getIntegerForKey("k64");
		m_coinsVerified = dict->getBoolForKey("k65");
		m_userID = dict->getIntegerForKey("k6");
		m_accountID = dict->getIntegerForKey("k60");
		m_difficulty = dict->getIntegerForKey("k7");
		m_audioTrack = dict->getIntegerForKey("k8");
		m_ratings = dict->getIntegerForKey("k9");
		m_ratingsSum = dict->getIntegerForKey("k10");
		m_downloads = dict->getIntegerForKey("k11");
		m_completes = dict->getIntegerForKey("k12");
		m_isEditable = dict->getBoolForKey("k13");
		m_isVerified = dict->getBoolForKey("k14");
		m_isUploaded = dict->getBoolForKey("k15");
		m_likes = dict->getIntegerForKey("k22");
		m_dislikes = dict->getIntegerForKey("k24");
		m_levelLength = dict->getIntegerForKey("k23");
		m_levelType = (GJLevelType)dict->getIntegerForKey("k21");
		m_levelVersion = dict->getIntegerForKey("k16");
		m_gameVersion = dict->getIntegerForKey("k17");
		m_featured = dict->getIntegerForKey("k27");
		m_autoLevel = dict->getBoolForKey("k33");
		m_password = dict->getIntegerForKey("k41");
		m_originalLevel = dict->getIntegerForKey("k42");
		m_twoPlayerMode = dict->getBoolForKey("k43");
		m_songID = dict->getIntegerForKey("k45");
		m_levelRev = dict->getIntegerForKey("k46");
		m_hasBeenModified = dict->getBoolForKey("k47");
		m_objectCount = dict->getIntegerForKey("k48");
		m_capacityString = dict->getStringForKey("k67");
		m_requestedStars = dict->getIntegerForKey("k66");
	}

	if (m_levelType == GJLevelType::MainLevel) {
		m_isUnlocked = dict->getBoolForKey("k38");
		m_requiredCoins = dict->getIntegerForKey("k37");
	}
	else if (m_levelType == GJLevelType::LocalLevel) {
		m_lastCameraPos = CCPoint(dict->getFloatForKey("kI1"), dict->getFloatForKey("kI2"));
		m_lastEditorZoom = dict->getFloatForKey("kI3");
		m_lastBuildPage = dict->getIntegerForKey("kI4");
		m_lastBuildTab = dict->getIntegerForKey("kI5");
		m_lastBuildGroupID = dict->getIntegerForKey("kI7");
		setLastBuildSave(dict->getDictForKey("kI6", false));
		m_coin1Verified = dict->getBoolForKey("k61");
		m_coin2Verified = dict->getBoolForKey("k62");
		m_coin3Verified = dict->getBoolForKey("k63");
	}

	int version = dict->getIntegerForKey("k50");
	if (version <= 14) {
		// saves older than format 15 stored plain level strings; local ones get compressed, the rest dropped
		if (m_levelString != std::string("")) {
			if (m_levelType == GJLevelType::LocalLevel)
				m_levelString = ZipUtils::compressString(m_levelString, false, 11);
			else
				m_levelString.assign("", 0);
		}
	}
	else if (version > 26) {
		return;
	}
	// 2.011: saves up to format 26 stored plain descriptions
	m_levelDesc = LevelTools::base64EncodeString(m_levelDesc);
}

void GJGameLevel::levelWasSubmitted()
{
	m_isUploaded = true;
}

// 2.011 @0x3121e0
void GJGameLevel::levelWasAltered()
{
	m_hasBeenModified = true;
	m_isVerified = false;
	unverifyCoins();
	m_capacityString.assign("", 0);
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
		if (getNormalPercent() < percent)
			setNormalPercent(percent);
	}
}

// 2.011 @0x30c5b0: the argument is already the length in seconds
int GJGameLevel::getLengthKey(int length)
{
	if (length < 10)
		return 0;
	if (length < 30)
		return 1;
	if (length < 60)
		return 2;
	if (length < 120)
		return 3;
	return 4;
}

std::string GJGameLevel::lengthKeyToString(int key)
{
	switch (key) {
		case 0: return "Tiny";
		case 1: return "Short";
		case 2: return "Medium";
		case 3: return "Long";
		default: return "XL";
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

int GJGameLevel::getLastBuildPageForTab(int tab)
{
	return m_lastBuildSave->valueForKey(CCString::createWithFormat("%i", tab)->getCString())->intValue();
}

void GJGameLevel::setLastBuildPageForTab(int page, int tab)
{
	m_lastBuildSave->setObject(CCString::createWithFormat("%i", page), CCString::createWithFormat("%i", tab)->getCString());
}

// 1.93
std::string GJGameLevel::getAudioFileName()
{
	if (m_songID)
		return MusicDownloadManager::sharedState()->pathForSong(m_songID);
	return LevelTools::getAudioFileName(m_audioTrack);
}

// 1.93
std::string GJGameLevel::getSongName()
{
	if (!m_songID)
		return LevelTools::getAudioTitle(m_audioTrack);

	std::string name = "";
	SongInfoObject* song = SongInfoObject::create(m_songID);
	if (!song || song->getIsUnloaded())
		name.assign("Unknown", 7);
	else
		name = song->getSongName();
	return name;
}

// 1.93: keeps the larger of each stat
void GJGameLevel::handleStatsConflict(GJGameLevel* other)
{
	m_attempts = m_attempts < other->getAttempts() ? other->getAttempts() : m_attempts;
	m_jumps = m_jumps < other->getJumps() ? other->getJumps() : m_jumps;
	setNormalPercent(getNormalPercent() < other->getNormalPercent() ? other->getNormalPercent() : getNormalPercent());
	m_practicePercent = m_practicePercent < other->getPracticePercent() ? other->getPracticePercent() : m_practicePercent;
	m_order = m_order < other->getOrder() ? other->getOrder() : m_order;
}

// 2.011 @0x30ea10
int GJGameLevel::getNormalPercent()
{
	return m_normalPercentSeed - m_normalPercentRand;
}

// 2.011 @0x30cb60
void GJGameLevel::setNormalPercent(int percent)
{
	m_normalPercent = percent;
#ifdef _WIN32
	m_normalPercentRand = (int)(rand() * 4.65661e-10f * 1000.0f); // Win32 port: the binary uses lrand48(), which MSVC lacks
#else
	m_normalPercentRand = (int)(lrand48() * 4.65661e-10f * 1000.0f);
#endif
	m_normalPercentSeed = percent + m_normalPercentRand;
}

// 2.011 @0x312160
bool GJGameLevel::areCoinsVerified()
{
	if (m_coins <= 0)
		return true;
	return m_coin1Verified + m_coin2Verified + m_coin3Verified >= m_coins;
}

// 2.011 @0x3121b0
void GJGameLevel::unverifyCoins()
{
	m_coin1Verified = 0;
	m_coin2Verified = 0;
	m_coin3Verified = 0;
}

// 2.011 @0x312260
std::string GJGameLevel::getUnpackedLevelDescription()
{
	if (m_levelDesc.length() == 0)
		return "";
	return LevelTools::base64DecodeString(m_levelDesc);
}
