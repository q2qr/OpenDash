#include "GameManager.h"

#include "AchievementManager.h"
#include "GameSoundManager.h"
#include "GameLevelManager.h"
#include "GameStatsManager.h"
#include "SimpleAudioEngine.h"
#include "GameToolbox.h"
#include "PlatformToolbox.h"
#include "AdToolbox.h"
#include "FMODAudioEngine.h"
#include "KeybindingsManager.h"
#include "GJAccountManager.h"
#include "MusicDownloadManager.h"
#include "ObjectDecoder.h"
#include "GJObjectDecoder.h"
#include "MultilineBitmapFont.h"
#include <stdio.h>

#include "CreatorLayer.h"
#include "MyLevelsLayer.h"
#include "MenuLayer.h"
#include "LevelSelectLayer.h"
#include "SavedLevelsLayer.h"
#include "LevelInfoLayer.h"
#include "EditLevelLayer.h"
#include "TutorialPopup.h"
#include "AppDelegate.h"
#include "LoadingLayer.h"

USING_NS_CC;
using namespace CocosDenshion;

// seconds, from gettimeofday -- local helper at 0x1ec720 (1.93: double, gettimeofday instead of ftime)
static double getTime()
{
	timeval t;
	gettimeofday(&t, NULL);
	return (double)t.tv_sec + (double)((float)t.tv_usec * 1e-06f);
}

// splits an achievement "icon" value (e.g. "ship_5") on "_" -- local helper at 0x1aabb0
static CCArray* splitIconString(std::string const& icon)
{
	CCArray* parts = CCArray::create();
	size_t start = 0;
	size_t pos = icon.find("_", 0, 1);
	while (true) {
		std::string part = icon.substr(start, pos - start);
		if (part.length() != 0 || start != icon.length())
			parts->addObject(CCString::create(part));
		if (pos == std::string::npos)
			break;
		start = pos + 1;
		pos = icon.find("_", start, 1);
	}
	return parts;
}

void GameRateDelegate::updateRate()
{

}

GameManager::GameManager()
{
	// binary: inlined into GameManager::sharedState (0x1ecd40); 0xef..0xf1 are not set there
	unk_0xf2 = false;
	unk_0xf3 = false;
	m_valueKeeper = NULL;
	unk_0xf8 = 0;
	m_lastAdCacheTime = 0;
	unk_0x108 = 0;
	unk_0x10c = 0;
	m_loaded = false;
	m_didSyncAchievements = false;
	m_playLayer = NULL;
	m_levelSelectLayer = NULL;
	m_mainMenuActive = false;
	m_premiumPopup = NULL;
	m_firstSetup = false;
	m_showedMenu = false;
	m_playerUserID = 0;
	m_playerScoreValid = false;
	m_bgVolume = 1.0f;
	m_sfxVolume = 1.0f;
	m_didRateGame = false;
	m_didLikeFacebook = false;
	m_didFollowTwitter = false;
	m_didSubYouTube = false;
	m_didPauseBGMusic = false;
	m_wasHigh = false;
	m_editMode = false;
	m_lastScene = LastGameScene::unk0;
	m_lastScene2 = LastGameScene::unk0;
	m_returnToSearch = false;
	m_playerFrame = 0;
	m_playerShip = 0;
	m_playerBall = 0;
	m_playerBird = 0;
	m_playerColor = 0;
	m_playerColor2 = 0;
	m_playerStreak = 0;
	m_playerIconType = IconType::Cube;
	m_didSetupEveryplay = false;
	m_showSongMarkers = false;
	m_showBPMMarkers = false;
	m_recordGameplay = false;
	m_showProgressBar = false;
	m_performanceMode = false;
	m_commentSortRecent = false;
	m_showedPirate = false;
	m_clickedGarage = false;
	m_clickedEditor = false;
	m_clickedName = false;
	m_clickedPractice = false;
	m_showedEditorGuide = false;
	m_showedRateDiffDialog = false;
	m_showedRateStarDialog = false;
	m_showedLowDetailDialog = false;
	m_rateDelegate = NULL;
	m_lastLevelID = 0;
	m_loadedBGIdx = 0;
	m_loadedGIdx = 0;
	m_totalAttempts = 0;
	m_bootups = 0;
	m_hasRatedGame = false;
	m_didPlayGame = false;
	m_isResetting = false;
	m_showingPromo = false;
	m_testSmoothFix = false;
	m_resolution = 0;
	m_texQuality = kTextureQualityAuto;
}

static GameManager* gGameManager = NULL;

GameManager::~GameManager()
{
	gGameManager = NULL;
}

bool GameManager::init()
{
	m_saveFile = "CCGameManager.dat";
	unk_0xf2 = false;
	m_didSyncAchievements = false;
	unk_0xf8 = 0.0;
	unk_0xf3 = false;
	setup();
	return true;
}

void GameManager::applicationDidEnterBackground()
{

}

void GameManager::applicationWillEnterForeground()
{
    if (m_didRateGame != false) {
        GameManager* pGameManager = sharedState();
        pGameManager->reportAchievementWithID("geometry.ach.rate", 100, false);
    }
	if (m_didLikeFacebook != false) {
        GameManager* pGameManager = sharedState();
        pGameManager->reportAchievementWithID("geometry.ach.facebook", 100, false);
    }
	if (m_didSubYouTube != false) {
		GameManager* pGameManager = sharedState();
		pGameManager->reportAchievementWithID("geometry.ach.youtube", 100, false);
	}
    if (m_rateDelegate != NULL) {
        m_rateDelegate->updateRate();
    }
}

void GameManager::encodeDataTo(DS_Dictionary* dict)
{
	dict->setDictForKey("valueKeeper", m_valueKeeper);
	dict->setFloatForKey("bgVolume", FMODAudioEngine::sharedEngine()->getBackgroundMusicVolume());
	dict->setFloatForKey("sfxVolume", FMODAudioEngine::sharedEngine()->getEffectsVolume());
	dict->setIntegerForKey("timeOffset", FMODAudioEngine::sharedEngine()->getTimeOffset());
	dict->setStringForKey("playerUDID", m_playerUDID);
	dict->setStringForKey("playerName", m_playerName);
	dict->setIntegerForKey("playerUserID", m_playerUserID);
	dict->setIntegerForKey("playerFrame", m_playerFrame);
	dict->setIntegerForKey("playerShip", m_playerShip);
	dict->setIntegerForKey("playerBall", m_playerBall);
	dict->setIntegerForKey("playerBird", m_playerBird);
	dict->setIntegerForKey("playerColor", m_playerColor);
	dict->setIntegerForKey("playerColor2", m_playerColor2);
	dict->setIntegerForKey("playerIconType", (int)m_playerIconType);
	dict->setIntegerForKey("playerStreak", m_playerStreak);

	AchievementManager::sharedState()->encodeDataTo(dict);
	GameLevelManager::sharedState()->encodeDataTo(dict);
	GameStatsManager::sharedState()->encodeDataTo(dict);
	MusicDownloadManager::sharedState()->encodeDataTo(dict);
	GJAccountManager::sharedState()->encodeDataTo(dict);
	KeybindingsManager::sharedState()->encodeDataTo(dict);

	dict->setBoolForKey("showSongMarkers", m_showSongMarkers);
	dict->setBoolForKey("showBPMMarkers", m_showBPMMarkers);
	dict->setBoolForKey("recordGameplay", m_recordGameplay);
	dict->setBoolForKey("showProgressBar", m_showProgressBar);
	dict->setBoolForKey("commentSortRecent", m_commentSortRecent);
	dict->setBoolForKey("performanceMode", m_performanceMode);
	dict->setBoolForKey("clickedGarage", m_clickedGarage);
	dict->setBoolForKey("clickedEditor", m_clickedEditor);
	dict->setBoolForKey("clickedName", m_clickedName);
	dict->setBoolForKey("clickedPractice", m_clickedPractice);
	dict->setBoolForKey("showedEditorGuide", m_showedEditorGuide);
	dict->setBoolForKey("showedRateDiffDialog", m_showedRateDiffDialog);
	dict->setBoolForKey("showedRateStarDialog", m_showedRateStarDialog);
	dict->setBoolForKey("showedLowDetailDialog", m_showedLowDetailDialog);
	dict->setIntegerForKey("bootups", m_bootups);
	dict->setBoolForKey("hasRatedGame", m_hasRatedGame);
	dict->setIntegerForKey("binaryVersion", 25);
	dict->setIntegerForKey("resolution", m_resolution);
	dict->setIntegerForKey("texQuality", (int)m_texQuality);
}

void GameManager::dataLoaded(DS_Dictionary* dict)
{
	ObjectDecoder::sharedDecoder()->setDelegate(GJObjectDecoder::sharedDecoder());

	if (!m_valueKeeper)
		setValueKeeper(dict->getDictForKey("valueKeeper"));

	m_playerUDID = dict->getStringForKey("playerUDID");
	m_playerName = dict->getStringForKey("playerName");
	m_playerUserID = dict->getIntegerForKey("playerUserID");
	m_playerFrame = dict->getIntegerForKey("playerFrame");
	m_playerColor = dict->getIntegerForKey("playerColor");
	m_playerColor2 = dict->getIntegerForKey("playerColor2");
	m_playerShip = dict->getIntegerForKey("playerShip") > 1 ? dict->getIntegerForKey("playerShip") : 1;
	m_playerBall = dict->getIntegerForKey("playerBall") > 1 ? dict->getIntegerForKey("playerBall") : 1;
	m_playerBird = dict->getIntegerForKey("playerBird") > 1 ? dict->getIntegerForKey("playerBird") : 1;
	m_playerIconType = (IconType)dict->getIntegerForKey("playerIconType");
	m_playerStreak = dict->getIntegerForKey("playerStreak") > 1 ? dict->getIntegerForKey("playerStreak") : 1;

	AchievementManager::sharedState()->dataLoaded(dict);
	GameStatsManager::sharedState()->dataLoaded(dict);
	GameLevelManager::sharedState()->dataLoaded(dict);
	MusicDownloadManager::sharedState()->dataLoaded(dict);
	KeybindingsManager::sharedState()->dataLoaded(dict);

	m_showSongMarkers = dict->getBoolForKey("showSongMarkers");
	m_showBPMMarkers = dict->getBoolForKey("showBPMMarkers");
	m_showProgressBar = dict->getBoolForKey("showProgressBar");
	m_commentSortRecent = dict->getBoolForKey("commentSortRecent");
	m_clickedEditor = dict->getBoolForKey("clickedEditor");
	m_clickedGarage = dict->getBoolForKey("clickedGarage");
	m_clickedName = dict->getBoolForKey("clickedName");
	m_clickedPractice = dict->getBoolForKey("clickedPractice");
	m_showedEditorGuide = dict->getBoolForKey("showedEditorGuide");
	m_showedRateDiffDialog = dict->getBoolForKey("showedRateDiffDialog");
	m_showedRateStarDialog = dict->getBoolForKey("showedRateStarDialog");
	m_showedLowDetailDialog = dict->getBoolForKey("showedLowDetailDialog");
	m_hasRatedGame = dict->getBoolForKey("hasRatedGame");

	// only on the first load, not on a reload (m_loaded is set below)
	if (!m_loaded) {
		m_performanceMode = dict->getBoolForKey("performanceMode");
		m_recordGameplay = dict->getBoolForKey("recordGameplay");
		m_bootups = dict->getIntegerForKey("bootups") + 1;
		m_bgVolume = dict->getFloatForKey("bgVolume");
		m_sfxVolume = dict->getFloatForKey("sfxVolume");
		m_timeOffset = (float)dict->getIntegerForKey("timeOffset");
		m_resolution = dict->getIntegerForKey("resolution");
		m_texQuality = (TextureQuality)dict->getIntegerForKey("texQuality");
		GJAccountManager::sharedState()->dataLoaded(dict);
	}

	AchievementManager::sharedState()->setDontNotifyAch(true);

	int binaryVersion = dict->getIntegerForKey("binaryVersion");
	if (!m_loaded && binaryVersion <= 20)
		verifyCoinUnlocks();
	verifyAchievementUnlocks();

	if (binaryVersion <= 11) {
		if (binaryVersion <= 10) {
			if (binaryVersion <= 3)
				verifyStarUnlocks();

			GJGameLevel* level = GameLevelManager::sharedState()->getMainLevel(14, false);
			if (GameStatsManager::sharedState()->hasCompletedLevel(level))
				GameStatsManager::sharedState()->completedDemonLevel(level);
		}

		setGameVariable("0002", true);
		setGameVariable("0001", true);
	}

	if (binaryVersion <= 24) {
		GameStatsManager::sharedState()->incrementStat("3", 0);
		GameStatsManager::sharedState()->incrementStat("6", 0);
		GameStatsManager::sharedState()->incrementStat("5", 0);
		GameStatsManager::sharedState()->incrementStat("4", 0);
		GameStatsManager::sharedState()->incrementStat("8", 0);
		GameStatsManager::sharedState()->incrementStat("2", 0);
		GameStatsManager::sharedState()->incrementStat("1", 0);
		GameStatsManager::sharedState()->incrementStat("7", 0);

		if (binaryVersion <= 22) {
			m_bgVolume = 1.0f;
			m_sfxVolume = 1.0f;
			setGameVariable("0026", true);
			setGameVariable("0027", true);
		}

		setGameVariable("0034", dict->getBoolForKey("gameCenterEnabled"));
		setGameVariable("0023", true);
		m_testSmoothFix = true;
	}

	checkSteamAchievementUnlock();
	AchievementManager::sharedState()->setDontNotifyAch(false);
	m_loaded = true;
}

void GameManager::verifyAchievementUnlocks()
{
	CCArray* achievements = AchievementManager::sharedState()->getAllAchievements();
	for (unsigned int i = 0; i < achievements->count(); i++) {
		CCDictionary* ach = (CCDictionary*)achievements->objectAtIndex(i);
		const char* identifier = ((CCString*)ach->objectForKey("identifier"))->getCString();
		if (AchievementManager::sharedState()->isAchievementEarned(identifier))
			completedAchievement(identifier);
	}
}

void GameManager::verifyStarUnlocks()
{
	for (int i = 1; i != 19; i++) {
		GJGameLevel* level = GameLevelManager::sharedState()->getMainLevel(i, false);
		if (GameStatsManager::sharedState()->hasCompletedLevel(level))
			GameStatsManager::sharedState()->completedStarLevel(level);
	}
}

// 1.93 @0x1ef2a0: if the saved coin stat ("8") is higher than the coins the player can actually have
// (main level coins + the secret04 coin + map pack rewards), reset the coin unlocks and the stat
void GameManager::verifyCoinUnlocks()
{
	int coins = GameStatsManager::sharedState()->getStat("8");

	int levelCoins = 0;
	for (int i = 1; i != 19; i++) {
		GJGameLevel* level = GameLevelManager::sharedState()->getMainLevel(i, false);
		if (GameStatsManager::sharedState()->hasCompletedLevel(level)) {
			if (GameStatsManager::sharedState()->hasUniqueItem(level->getCoinKey(1)))
				levelCoins++;
			if (GameStatsManager::sharedState()->hasUniqueItem(level->getCoinKey(2)))
				levelCoins++;
			if (GameStatsManager::sharedState()->hasUniqueItem(level->getCoinKey(3)))
				levelCoins++;
		}
	}
	if (GameStatsManager::sharedState()->hasUniqueItem("secret04"))
		levelCoins++;

	// map pack ID, coins it rewards (no pack 51)
	CCArray* packs = CCArray::create(
		CCString::create(std::string("1")), CCString::create(std::string("1")),
		CCString::create(std::string("2")), CCString::create(std::string("1")),
		CCString::create(std::string("3")), CCString::create(std::string("1")),
		CCString::create(std::string("5")), CCString::create(std::string("1")),
		CCString::create(std::string("6")), CCString::create(std::string("1")),
		CCString::create(std::string("7")), CCString::create(std::string("1")),
		CCString::create(std::string("8")), CCString::create(std::string("1")),
		CCString::create(std::string("9")), CCString::create(std::string("1")),
		CCString::create(std::string("10")), CCString::create(std::string("1")),
		CCString::create(std::string("11")), CCString::create(std::string("1")),
		CCString::create(std::string("19")), CCString::create(std::string("2")),
		CCString::create(std::string("20")), CCString::create(std::string("2")),
		CCString::create(std::string("21")), CCString::create(std::string("2")),
		CCString::create(std::string("22")), CCString::create(std::string("2")),
		CCString::create(std::string("26")), CCString::create(std::string("2")),
		CCString::create(std::string("27")), CCString::create(std::string("2")),
		CCString::create(std::string("28")), CCString::create(std::string("2")),
		CCString::create(std::string("29")), CCString::create(std::string("2")),
		CCString::create(std::string("30")), CCString::create(std::string("2")),
		CCString::create(std::string("31")), CCString::create(std::string("2")),
		CCString::create(std::string("32")), CCString::create(std::string("1")),
		CCString::create(std::string("33")), CCString::create(std::string("1")),
		CCString::create(std::string("34")), CCString::create(std::string("1")),
		CCString::create(std::string("35")), CCString::create(std::string("1")),
		CCString::create(std::string("36")), CCString::create(std::string("1")),
		CCString::create(std::string("37")), CCString::create(std::string("1")),
		CCString::create(std::string("38")), CCString::create(std::string("1")),
		CCString::create(std::string("39")), CCString::create(std::string("1")),
		CCString::create(std::string("40")), CCString::create(std::string("1")),
		CCString::create(std::string("41")), CCString::create(std::string("1")),
		CCString::create(std::string("42")), CCString::create(std::string("1")),
		CCString::create(std::string("43")), CCString::create(std::string("1")),
		CCString::create(std::string("44")), CCString::create(std::string("1")),
		CCString::create(std::string("45")), CCString::create(std::string("1")),
		CCString::create(std::string("46")), CCString::create(std::string("2")),
		CCString::create(std::string("47")), CCString::create(std::string("2")),
		CCString::create(std::string("48")), CCString::create(std::string("2")),
		CCString::create(std::string("49")), CCString::create(std::string("2")),
		CCString::create(std::string("50")), CCString::create(std::string("2")),
		CCString::create(std::string("52")), CCString::create(std::string("1")),
		CCString::create(std::string("53")), CCString::create(std::string("1")),
		CCString::create(std::string("54")), CCString::create(std::string("1")),
		CCString::create(std::string("55")), CCString::create(std::string("1")),
		CCString::create(std::string("56")), CCString::create(std::string("1")),
		CCString::create(std::string("57")), CCString::create(std::string("1")),
		CCString::create(std::string("58")), CCString::create(std::string("1")),
		CCString::create(std::string("59")), CCString::create(std::string("1")),
		CCString::create(std::string("60")), CCString::create(std::string("1")),
		CCString::create(std::string("61")), CCString::create(std::string("1")),
		CCString::create(std::string("62")), CCString::create(std::string("1")),
		CCString::create(std::string("63")), CCString::create(std::string("1")),
		CCString::create(std::string("64")), CCString::create(std::string("2")),
		CCString::create(std::string("65")), CCString::create(std::string("2")),
		CCString::create(std::string("66")), CCString::create(std::string("2")),
		NULL);

	int packCoins = 0;
	for (unsigned int i = 0; i < packs->count() - 1; i += 2) {
		int packID = ((CCString*)packs->objectAtIndex(i))->intValue();
		int reward = ((CCString*)packs->objectAtIndex(i + 1))->intValue();
		if (GameStatsManager::sharedState()->hasCompletedMapPack(packID))
			packCoins += reward;
	}

	int total = packCoins + levelCoins;
	if (coins > total) {
		resetCoinUnlocks();
		GameStatsManager::sharedState()->setStat("8", total);
	}
}

void GameManager::resetCoinUnlocks()
{
	resetAchievement("geometry.ach.coins01");
	resetAchievement("geometry.ach.coins02");
	resetAchievement("geometry.ach.coins03");
	resetAchievement("geometry.ach.coins04");
	resetAchievement("geometry.ach.coins05");
	resetAchievement("geometry.ach.coins06");
	resetAchievement("geometry.ach.coins07");
	resetAchievement("geometry.ach.coins08");
	resetAchievement("geometry.ach.coins09");
	resetAchievement("geometry.ach.coins10");
	resetAchievement("geometry.ach.coins11");
	resetAchievement("geometry.ach.coins12");
	resetAchievement("geometry.ach.coins13");
	resetAchievement("geometry.ach.coins14");
	resetAchievement("geometry.ach.coins15");
	resetAchievement("geometry.ach.coins16");
	resetAchievement("geometry.ach.coins17");
	resetAchievement("geometry.ach.coins18");
	resetAchievement("geometry.ach.coins19");
	resetAchievement("geometry.ach.coins20");

	m_playerColor = 0;
	m_playerColor2 = 3;
	m_playerFrame = 1;
	m_playerShip = 1;
	m_playerBall = 1;
	m_playerBird = 1;
	m_playerStreak = 1;
	m_playerIconType = IconType::Cube;
}

// counts the main level coins (+ secret04) and raises the coin stat to it
void GameManager::verifySyncedCoins()
{
	int coins = 0;
	for (int i = 1; i != 19; i++) {
		GJGameLevel* level = GameLevelManager::sharedState()->getMainLevel(i, false);
		if (GameStatsManager::sharedState()->hasCompletedLevel(level)) {
			if (GameStatsManager::sharedState()->hasUniqueItem(level->getCoinKey(1)))
				coins++;
			if (GameStatsManager::sharedState()->hasUniqueItem(level->getCoinKey(2)))
				coins++;
			if (GameStatsManager::sharedState()->hasUniqueItem(level->getCoinKey(3)))
				coins++;
		}
	}
	if (GameStatsManager::sharedState()->hasUniqueItem("secret04"))
		coins++;
	GameStatsManager::sharedState()->setStatIfHigher("8", coins);
}

// empty in the Android binary
void GameManager::checkSteamAchievementUnlock()
{
}

void GameManager::loadBackground(int backID)
{
	int bgID = 1;
	if (backID > 0)
		bgID = backID > 7 ? 7 : backID;
	if (bgID == m_loadedBGIdx)
		return;

	if (m_loadedBGIdx != 0)
		CCTextureCache::sharedTextureCache()->removeTextureForKey(CCString::createWithFormat("game_bg_%02d_001.png", m_loadedBGIdx)->getCString());
	char const* bgStr = CCString::createWithFormat("game_bg_%02d_001.png", bgID)->getCString();
	CCTextureCache::sharedTextureCache()->addImage(bgStr, AppDelegate::get()->getEnableFPSTricks() || m_performanceMode);
	m_loadedBGIdx = bgID;
}

void GameManager::unloadBackground()
{
	if (m_loadedBGIdx == 0)
		return;
	CCTextureCache::sharedTextureCache()->removeTextureForKey(CCString::createWithFormat("game_bg_%02d_001.png", m_loadedBGIdx)->getCString());
	m_loadedBGIdx = 0;
	for (int i = 1; i < 8; i++)
		CCFileUtils::sharedFileUtils()->removeFullPath(CCString::createWithFormat("game_bg_%02d_001.png", i)->getCString());
}

void GameManager::loadGround(int gID)
{
	int groundID = 1;
	if (gID > 0)
		groundID = gID > 7 ? 7 : gID;
	if (groundID == m_loadedGIdx)
		return;

	if (m_loadedGIdx != 0)
		CCTextureCache::sharedTextureCache()->removeTextureForKey(CCString::createWithFormat("groundSquare_%02d_001.png", m_loadedGIdx)->getCString());
	char const* groundStr = CCString::createWithFormat("groundSquare_%02d_001.png", groundID)->getCString();
	CCTextureCache::sharedTextureCache()->addImage(groundStr, false);
	m_loadedGIdx = groundID;
}

// m_id in these 2 functions is a temporary variable used as a failsafe for overshooting on ground and background ids
char const* GameManager::getBGTexture(int bgID)
{
    int m_id = 1;
    if (bgID > 0)
        m_id = bgID > 7 ? 7 : bgID;
	this->loadBackground(m_id);
	return CCString::createWithFormat("game_bg_%02d_001.png", m_id)->getCString();
}

char const* GameManager::getGTexture(int gID)
{
    int m_id = 1;
    if (gID > 0)
        m_id = gID > 7 ? 7 : gID;
    this->loadGround(m_id);
    return CCString::createWithFormat("groundSquare_%02d_001.png", m_id)->getCString();
}

char const* GameManager::iconKey(int id, IconType type)
{
	switch (type) {
	default:
		return CCString::createWithFormat("i_%i", id)->getCString();
	case IconType::Ship:
		return CCString::createWithFormat("ship_%i", id)->getCString();
	case IconType::Ball:
		return CCString::createWithFormat("ball_%i", id)->getCString();
	case IconType::UFO:
		return CCString::createWithFormat("bird_%i", id)->getCString();
	case IconType::Special:
		return CCString::createWithFormat("special_%i", id)->getCString();
	}
}

bool GameManager::isIconUnlocked(int id, IconType type)
{
	if (type == IconType::Cube) {
		if (id <= 4)
			return true;
	}
	else if (id <= 1) {
		return true;
	}
	return m_valueKeeper->valueForKey(iconKey(id, type))->boolValue();
}

void GameManager::unlockIcon(int id, IconType type)
{
	m_valueKeeper->setObject(CCString::createWithFormat("%i", 1), iconKey(id, type));
}

void GameManager::lockIcon(int id, IconType type)
{
	m_valueKeeper->setObject(CCString::createWithFormat("%i", 0), iconKey(id, type));
}

bool GameManager::isColorUnlocked(int col, bool first)
{
	if (col <= 3)
		return true;
	return m_valueKeeper->valueForKey(colorKey(col, first))->boolValue();
}

void GameManager::unlockColor(int col, bool first)
{
	m_valueKeeper->setObject(CCString::createWithFormat("%i", 1), colorKey(col, first));
}

void GameManager::lockColor(int col, bool first)
{
	m_valueKeeper->setObject(CCString::createWithFormat("%i", 0), colorKey(col, first));
}

void GameManager::fadeInMusic(char const* fileName)
{
	if (GameSoundManager::sharedManager()->getActiveBGMusic() == std::string(fileName) || std::string(fileName) == std::string(""))
		return;

	GameSoundManager::sharedManager()->playBackgroundMusic(std::string(fileName), true, true);
	FMODAudioEngine::sharedEngine()->fadeBackgroundMusic(true, 1.0f);
	FMODAudioEngine::sharedEngine()->resumeBackgroundMusic();
}

void GameManager::syncPlatformAchievements()
{
	if (m_didSyncAchievements)
		return;
	if (!PlatformToolbox::isLocalPlayerAuthenticated() && !PlatformToolbox::isSignedInGooglePlay())
		return;
	m_didSyncAchievements = true;

	CCArray* achievements = AchievementManager::sharedState()->getAllAchievements();
	for (unsigned int i = 0; i < achievements->count(); i++) {
		CCDictionary* dict = (CCDictionary*)achievements->objectAtIndex(i);
		const char* achID = ((CCString*)dict->objectForKey("identifier"))->getCString();
		int percent = AchievementManager::sharedState()->percentForAchievement(achID);
		AchievementManager::sharedState()->reportPlatformAchievementWithID(achID, percent);
	}
}

GameManager* GameManager::sharedState()
{
    if (!gGameManager)
    {
        gGameManager = new GameManager();
        gGameManager->init();
    }

    return gGameManager;
}

void GameManager::reportAchievementWithID(char const* ach_ID, int percentage, bool param_3)
{
    AchievementManager* achMan = AchievementManager::sharedState();
    if (!achMan->isAchievementEarned(ach_ID)) {
        // literally no point in this: achMan = nullptr;
        if (99 < percentage) {
            this->completedAchievement(ach_ID);
        }
        achMan->reportAchievementWithID(ach_ID, percentage, param_3);
    }
}

void GameManager::completedAchievement(char const* ach_ID)
{
	CCDictionary* ach = AchievementManager::sharedState()->getAchievementsWithID(ach_ID);
	PlatformToolbox::logEvent(ach_ID);
	if (!ach || !ach->objectForKey("icon"))
		return;

	std::string icon = ((CCString*)ach->objectForKey("icon"))->getCString();

	CCArray* parts = splitIconString(icon);

	if (parts->count() < 2)
		return;

	const char* kind = ((CCString*)parts->objectAtIndex(0))->getCString();
	int num = ((CCString*)parts->objectAtIndex(1))->intValue();

	if (std::string(kind) == std::string("icon"))
		unlockIcon(num, IconType::Cube);
	else if (std::string(kind) == std::string("ship"))
		unlockIcon(num, IconType::Ship);
	else if (std::string(kind) == std::string("ball"))
		unlockIcon(num, IconType::Ball);
	else if (std::string(kind) == std::string("bird"))
		unlockIcon(num, IconType::UFO);
	else if (std::string(kind) == std::string("dart"))
		unlockIcon(num, IconType::Dart);
	else if (std::string(kind) == std::string("special"))
		unlockIcon(num, IconType::Special);
	else if (std::string(kind) == std::string("color"))
		unlockColor(num - 1, true);
	else if (std::string(kind) == std::string("color2"))
		unlockColor(num - 1, false);
}

void GameManager::likeFacebook()
{
    if (GameToolbox::doWeHaveInternet()) {
        CCApplication* pApplication = CCApplication::sharedApplication();
        pApplication->openURL("https://www.facebook.com/geometrydash");
		m_didLikeFacebook = true;
    }
}

void GameManager::followTwitter()
{
    if (GameToolbox::doWeHaveInternet()) {
        CCApplication* pApplication = CCApplication::sharedApplication();
        pApplication->openURL("https://twitter.com/robtopgames");
		m_didFollowTwitter = true;
    }
}

char const* GameManager::colorKey(int col, bool first)
{
	return CCString::createWithFormat("c%i_%i", (int)first, col)->getCString();
}

int GameManager::colorForPos(int color)
{
	switch (color) {
	case 4: return 16;
	case 5: return 4;
	case 6: return 5;
	case 7: return 6;
	case 8: return 13;
	case 9: return 7;
	case 10: return 8;
	case 11: return 9;
	case 12: return 19;
	case 13: return 10;
	case 15: return 11;
	case 16: return 12;
	case 19: return 15;
	default: return color;
	}
}

ccColor3B GameManager::colorForIdx(int col)
{
	switch (col) {
	case 0: return ccc3(125, 255, 0);
	case 1: return ccc3(0, 255, 0);
	case 2: return ccc3(0, 255, 125);
	case 3: return ccc3(0, 255, 255);
	case 4: return ccc3(0, 125, 255);
	case 5: return ccc3(0, 0, 255);
	case 6: return ccc3(125, 0, 255);
	case 7: return ccc3(255, 0, 255);
	case 8: return ccc3(255, 0, 125);
	case 9: return ccc3(255, 0, 0);
	case 10: return ccc3(255, 125, 0);
	case 11: return ccc3(255, 255, 0);
	case 12: return ccc3(255, 255, 255);
	case 13: return ccc3(185, 0, 255);
	case 14: return ccc3(255, 185, 0);
	case 15: return ccc3(0, 0, 0);
	case 16: return ccc3(0, 200, 255);
	case 17: return ccc3(175, 175, 175);
	case 18: return ccc3(90, 90, 90);
	case 19: return ccc3(255, 125, 125);
	case 20: return ccc3(0, 175, 75);
	case 21: return ccc3(0, 125, 125);
	case 22: return ccc3(0, 75, 175);
	case 23: return ccc3(75, 0, 175);
	case 24: return ccc3(125, 0, 125);
	case 25: return ccc3(175, 0, 75);
	case 26: return ccc3(175, 75, 0);
	case 27: return ccc3(125, 125, 0);
	case 28: return ccc3(75, 175, 0);
	default: return ccc3(255, 255, 255);
	}
}

void GameManager::rateGame()
{
    if (GameToolbox::doWeHaveInternet()) {
        GameToolbox::openAppPage();
        m_didRateGame = true;
        m_hasRatedGame = true;
    }
}

void GameManager::firstLoad()
{
	setValueKeeper(CCDictionary::create());

	if (!m_isResetting)
		m_playerUDID = PlatformToolbox::getUniqueUserID();
	m_playerName = "Player";
	m_playerUserID = 0;
	if (!m_isResetting)
		m_firstSetup = true;
	m_playerColor = 0;
	m_playerColor2 = 3;
	m_playerFrame = 1;
	m_playerShip = 1;
	m_playerBall = 1;
	m_playerBird = 1;
	m_playerStreak = 1;
	m_playerIconType = IconType::Cube;

	FMODAudioEngine::sharedEngine()->setBackgroundMusicVolume(1.0f);
	FMODAudioEngine::sharedEngine()->setEffectsVolume(1.0f);

	AchievementManager::sharedState()->firstSetup();
	GameLevelManager::sharedState()->firstSetup();
	GameStatsManager::sharedState()->firstSetup();
	MusicDownloadManager::sharedState()->firstSetup();
	GJAccountManager::sharedState()->firstSetup();
	KeybindingsManager::sharedState()->firstSetup();

	if (!m_isResetting) {
		m_showSongMarkers = true;
		m_showBPMMarkers = false;
		m_showProgressBar = false;
		m_commentSortRecent = false;
		m_performanceMode = false;
		unk_0xf3 = true;
		m_showedRateDiffDialog = false;
		m_showedRateStarDialog = false;
		m_showedLowDetailDialog = false;
		m_recordGameplay = false;
		setGameVariable("0002", true);
		setGameVariable("0001", true);
		setGameVariable("0026", true);
		setGameVariable("0027", true);
		setGameVariable("0023", true);
		m_testSmoothFix = true;
	}
	m_loaded = true;
}

void GameManager::returnToLastScene(GJGameLevel* level)
{
	// 0x1b1440
	CCScene* targetScene = NULL;
	switch (m_lastScene) {
	case LastGameScene::SearchScene:
		targetScene = CreatorLayer::scene();
		break;
	case LastGameScene::EditorLevels:
		targetScene = MyLevelsLayer::scene();
		break;
	case LastGameScene::unk3:
		if (level) {
			if (level->getLevelType() == GJLevelType::LocalLevel)
				targetScene = EditLevelLayer::scene(level);
			else
				targetScene = LevelInfoLayer::scene(level);
			break;
		}
		if (m_returnToSearch) {
			m_returnToSearch = false;
			std::string key = GameLevelManager::sharedState()->getLastSearchKey();
			targetScene = GameLevelManager::sharedState()->getSearchScene(key.c_str());
		}
		if (!targetScene)
			targetScene = CreatorLayer::scene();
		break;
	case LastGameScene::unk5:
		targetScene = SavedLevelsLayer::scene();
		break;
	case LastGameScene::unk7: {
		std::string key = GameLevelManager::sharedState()->getLastSearchKey();
		targetScene = GameLevelManager::sharedState()->getSearchScene(key.c_str());
		if (!targetScene)
			targetScene = MenuLayer::scene(false);
		break;
	}
	case LastGameScene::LevelSelect: {
		int currentLevel = 0;
		if (level && level->getLevelID() > 1)
			currentLevel = level->getLevelID() - 1;
		targetScene = LevelSelectLayer::scene(currentLevel);
		break;
	}
	default:
		targetScene = MenuLayer::scene(false);
		break;
	}

	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, targetScene));
	sharedState()->fadeInMusic("menuLoop.mp3");
}

void GameManager::openEditorGuide()
{
	m_showedEditorGuide = true;
	CCApplication::sharedApplication()->openURL("http://www.robtopgames.com/gjeditor");
}

void GameManager::reportPercentageForLevel(int levelID, int percent, bool practiceMode)
{
	// two jump tables over levelID 1-18 in the binary; practice runs report the "a" achievements
	static char const* const practiceAch[] = { nullptr, "geometry.ach.level01a", "geometry.ach.level02a", "geometry.ach.level03a", "geometry.ach.level04a", "geometry.ach.level05a", "geometry.ach.level06a", "geometry.ach.level07a", "geometry.ach.level08a", "geometry.ach.level09a", "geometry.ach.level10a", "geometry.ach.level11a", "geometry.ach.level12a", "geometry.ach.level13a", "geometry.ach.level14a", "geometry.ach.level15a", "geometry.ach.level16a", "geometry.ach.level17a", "geometry.ach.level18a" };
	static char const* const normalAch[] = { nullptr, "geometry.ach.level01b", "geometry.ach.level02b", "geometry.ach.level03b", "geometry.ach.level04b", "geometry.ach.level05b", "geometry.ach.level06b", "geometry.ach.level07b", "geometry.ach.level08b", "geometry.ach.level09b", "geometry.ach.level10b", "geometry.ach.level11b", "geometry.ach.level12b", "geometry.ach.level13b", "geometry.ach.level14b", "geometry.ach.level15b", "geometry.ach.level16b", "geometry.ach.level17b", "geometry.ach.level18b" };

	if (!practiceMode && percent <= 99 && percent > 94)
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.special01", 100, false);
	if ((unsigned int)levelID > 18 || levelID == 0)
		return;
	GameManager::sharedState()->reportAchievementWithID(practiceMode ? practiceAch[levelID] : normalAch[levelID], percent, false);
}

void GameManager::resetAchievement(char const* ach_ID)
{
	if (AchievementManager::sharedState()->isAchievementEarned(ach_ID)) {
		CCDictionary* ach = AchievementManager::sharedState()->getAchievementsWithID(ach_ID);
		if (ach && ach->objectForKey("icon")) {
			CCArray* parts = splitIconString(((CCString*)ach->objectForKey("icon"))->getCString());
			if (parts->count() > 1) {
				const char* kind = ((CCString*)parts->objectAtIndex(0))->getCString();
				int num = ((CCString*)parts->objectAtIndex(1))->intValue();

				if (std::string(kind) == std::string("icon"))
					lockIcon(num, IconType::Cube);
				else if (std::string(kind) == std::string("ship"))
					lockIcon(num, IconType::Ship);
				else if (std::string(kind) == std::string("ball"))
					lockIcon(num, IconType::Ball);
				else if (std::string(kind) == std::string("bird"))
					lockIcon(num, IconType::UFO);
				else if (std::string(kind) == std::string("dart"))
					lockIcon(num, IconType::Dart);
				else if (std::string(kind) == std::string("special"))
					lockIcon(num, IconType::Special);
				else if (std::string(kind) == std::string("color"))
					lockColor(num - 1, true);
				else if (std::string(kind) == std::string("color2"))
					lockColor(num - 1, false);
			}
		}
	}
	AchievementManager::sharedState()->resetAchievement(ach_ID);
}

void GameManager::eventUnlockFeature(char const* feature)
{
	// empty in 1.71 (0x1afaf0)
}

void GameManager::unlockedPremium()
{
	// empty in 1.71 (0x1afb00)
}

void GameManager::itemPurchased(char const* item)
{
	// empty in 1.71 (0x1afb10)
}

bool GameManager::levelIsPremium(int levelID, int type)
{
	return false;
}

void GameManager::claimItemsResponse(std::string response)
{
	// empty in 1.71 (0x1afb30)
}

bool GameManager::showMainMenuAd()
{
	return false;
}

bool GameManager::showInterstitial()
{
	return true;
}

bool GameManager::hasShownAdRecently()
{
	return getTime() - unk_0xf8 < 240.0;
}

void GameManager::tryCacheAd()
{
	if (getTime() - m_lastAdCacheTime >= 60.0) {
		m_lastAdCacheTime = getTime();
		AdToolbox::cacheInterstitial();
	}
}

bool GameManager::shouldShowInterstitial()
{
	return false;
}

bool GameManager::showInterstitialForced()
{
	return false;
}

bool GameManager::getGameVariable(char const* key)
{
	return m_valueKeeper->valueForKey(CCString::createWithFormat("%s%s", "gv_", key)->getCString())->boolValue();
}

void GameManager::setGameVariable(char const* key, bool value)
{
	m_valueKeeper->setObject(CCString::createWithFormat("%i", value), CCString::createWithFormat("%s%s", "gv_", key)->getCString());
	if (std::string("0023") == std::string(key))
		m_testSmoothFix = false;
}

void GameManager::toggleGameVariable(char const* key)
{
	bool value = !GameManager::sharedState()->getGameVariable(key);
	GameManager::sharedState()->setGameVariable(key, value);
}

int GameManager::getIntGameVariable(char const* key)
{
	return m_valueKeeper->valueForKey(CCString::createWithFormat("%s%s", "gv_", key)->getCString())->intValue();
}

void GameManager::setIntGameVariable(char const* key, int value)
{
	m_valueKeeper->setObject(CCString::createWithFormat("%i", value), CCString::createWithFormat("%s%s", "gv_", key)->getCString());
}

void GameManager::doQuickSave()
{
	m_quickSave = true;
	save();
	m_quickSave = false;
}

bool GameManager::shouldShowPromoInterstitial()
{
	return false;
}

bool GameManager::showPromoInterstitial()
{
	return false;
}

void GameManager::videoAdShowed()
{
	if (!FMODAudioEngine::sharedEngine()->isBackgroundMusicPlaying()) {
		m_didPauseBGMusic = false;
		return;
	}
	FMODAudioEngine::sharedEngine()->pauseBackgroundMusic();
	m_didPauseBGMusic = true;
}

void GameManager::videoAdHidden()
{
	if (!m_didPauseBGMusic)
		return;
	FMODAudioEngine::sharedEngine()->resumeBackgroundMusic();
	m_didPauseBGMusic = false;
}

void GameManager::updateMusic()
{
	FMODAudioEngine::sharedEngine()->setBackgroundMusicVolume(m_bgVolume);
	FMODAudioEngine::sharedEngine()->setEffectsVolume(m_sfxVolume);
	FMODAudioEngine::sharedEngine()->setTimeOffset((int)m_timeOffset);
}

void GameManager::subYouTube()
{
	if (GameToolbox::doWeHaveInternet()) {
		CCApplication::sharedApplication()->openURL("https://www.youtube.com/user/RobTopGames");
		m_didSubYouTube = true;
	}
}

void GameManager::loadVideoSettings()
{
	PlatformToolbox::toggleVerticalSync(GameManager::sharedState()->getGameVariable("0030"));
	PlatformToolbox::toggleCallGLFinish(GameManager::sharedState()->getGameVariable("0031"));
	PlatformToolbox::toggleForceTimer(GameManager::sharedState()->getGameVariable("0032"));
	PlatformToolbox::toggleSmoothFix(GameManager::sharedState()->getGameVariable("0023"));
}

void GameManager::didExitPlayscene()
{
	if (!m_testSmoothFix)
		return;
	m_testSmoothFix = false;
	if (CCDirector::sharedDirector()->getSmoothFixCounter() > 9)
		GameManager::sharedState()->setGameVariable("0023", false);
}

void GameManager::startUpdate()
{
	CCDirector::sharedDirector()->getScheduler()->scheduleSelector(schedule_selector(GameManager::update), this, 0.0f, kCCRepeatForever, 0.0f, false);
}

void GameManager::update(float dt)
{
	FMODAudioEngine::sharedEngine()->update(dt);
	if (!getGameVariable("0028"))
		PlatformToolbox::updateMouseControl();
}

void GameManager::reloadAll(bool switchScreen, bool fullscreen, bool)
{
	m_reloadSwitchScreen = switchScreen;
	m_reloadFullscreen = fullscreen;
	m_reloading = true;
	CCDirector::sharedDirector()->popToRootScene();
	CCScene* scene = CCScene::create();
	CCDirector::sharedDirector()->replaceScene(scene);
	m_pActionManager->addAction(CCSequence::create(CCDelayTime::create(0.0f), CCCallFunc::create(this, callfunc_selector(GameManager::reloadAllStep2)), NULL), this, false);
}

void GameManager::reloadAllStep2()
{
	if (m_reloading) {
		CCDirector::sharedDirector()->removeStatsLabel();
		CCContentManager::sharedManager()->clearCache();
		CCTextureCache::purgeSharedTextureCache();
		CCSpriteFrameCache::purgeSharedSpriteFrameCache();
		CCLabelBMFont::purgeCachedData();
		BitmapFontCache::purgeSharedFontCache();
		CCFileUtils::purgeFileUtils();
		CCFileUtils::sharedFileUtils()->addSearchPath("Resources");
		m_loadedGIdx = 0;
		m_loadedBGIdx = 0;
	}
	m_pActionManager->addAction(CCSequence::create(CCDelayTime::create(0.0f), CCCallFunc::create(this, callfunc_selector(GameManager::reloadAllStep3)), NULL), this, false);
}

void GameManager::reloadAllStep3()
{
	if (m_reloadSwitchScreen)
		PlatformToolbox::toggleFullScreen(m_reloadFullscreen);
	m_pActionManager->addAction(CCSequence::create(CCDelayTime::create(0.0f), CCCallFunc::create(this, callfunc_selector(GameManager::reloadAllStep4)), NULL), this, false);
}

void GameManager::reloadAllStep4()
{
	m_pActionManager->addAction(CCSequence::create(CCDelayTime::create(0.0f), CCCallFunc::create(this, callfunc_selector(GameManager::reloadAllStep5)), NULL), this, false);
}

void GameManager::reloadAllStep5()
{
	CCScene* scene = m_reloading ? LoadingLayer::scene(true) : MenuLayer::scene(true);
	CCDirector::sharedDirector()->replaceScene(scene);
}

void GameManager::switchScreenMode(bool fullscreen, bool unused)
{
	reloadAll(true, fullscreen, unused);
}

CCSize GameManager::resolutionForKey(int key)
{
	switch (key) {
	case 1: return CCSize(640, 480);
	case 2: return CCSize(720, 480);
	case 3: return CCSize(720, 576);
	case 4: return CCSize(800, 600);
	case 5: return CCSize(1024, 768);
	case 6: return CCSize(1152, 864);
	case 7: return CCSize(1176, 664);
	case 8: return CCSize(1280, 720);
	case 9: return CCSize(1280, 768);
	case 10: return CCSize(1280, 800);
	case 11: return CCSize(1280, 960);
	case 12: return CCSize(1280, 1024);
	case 13: return CCSize(1360, 768);
	case 14: return CCSize(1366, 768);
	case 15: return CCSize(1440, 900);
	case 16: return CCSize(1600, 900);
	case 17: return CCSize(1600, 1024);
	case 18: return CCSize(1600, 1200);
	case 19: return CCSize(1680, 1050);
	case 20: return CCSize(1768, 992);
	case 21: return CCSize(1920, 1080);
	case 22: return CCSize(1920, 1200);
	case 23: return CCSize(1920, 1440);
	case 24: return CCSize(2048, 1536);
	case 25: return CCSize(2560, 1440);
	case 26: return CCSize(2560, 1600);
	case 27: return CCSize(3840, 2160);
	default: return PlatformToolbox::getDisplaySize();
	}
}
