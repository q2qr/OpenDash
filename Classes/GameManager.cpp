#include "GameManager.h"

#include "AchievementManager.h"
#include "GameSoundManager.h"
#include "GameLevelManager.h"
#include "GameStatsManager.h"
#include "SimpleAudioEngine.h"
#include "GameToolbox.h"
#include "PlatformToolbox.h"
#include "AdToolbox.h"
#include "MoreGamesManager.h"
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
#include <sys/timeb.h>

USING_NS_CC;
using namespace CocosDenshion;

// seconds (wrapped), from ftime -- local helper at 0x1aa500
static float getTime()
{
	timeb t;
	ftime(&t);
	return (float)((int)(t.time & 0xfffff) * 1000 + t.millitm) / 1000.0f;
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
	// binary: inlined into GameManager::sharedState (0x1aaf88..0x1ab191)
	m_scoreKeeper = NULL;
	m_valueKeeper = NULL;
	unk_0xee = false;
	unk_0xef = false;
	unk_0xf8 = 0;
	m_tutorialStep = 0;
	m_musicFadeVolume = 0;
	m_musicTargetVolume = 0;
	m_playLayer = NULL;
	m_levelSelectLayer = NULL;
	m_premiumPopup = NULL;
	m_gameCenterEnabled = false;
	m_firstSetup = false;
	m_showedFirstTutorial = false;
	m_playerUserID = 0;
	m_lastScene2 = LastGameScene::unk0;
	m_returnToSearch = false;
	m_fullUnlocked = false;
    m_didSyncAchievements = false;
    m_mainMenuActive = false;
    m_playerScoreValid = false;
    m_musicEnabled = false;
    m_fxEnabled = false;
    m_didRateGame = false;
	m_performanceMode = false;
	m_didLikeFacebook = false;
	m_didFollowTwitter = false;
    m_lastScene = LastGameScene::unk0;
    m_playerFrame = 0;
    m_playerShip = 0;
    m_playerBall = 0;
    m_playerBird = 0;
    m_playerColor = 0;
    m_playerColor2 = 0;
    m_playerStreak = 0;
    m_playerIconType = IconType::Cube;
    m_autoCheckpoints = false;
    m_showSongMarkers = false;
    m_showBPMMarkers = false;
    m_recordGameplay = false;
    m_autoRetryLevel = false;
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
	m_quickSave = false;
    m_enableTutorial = false;
    m_editMode = false;
    m_wasHigh = false;
}

bool GameManager::init()
{
	m_saveFile = "CCGameManager.dat";
	unk_0xee = false;
    m_didSyncAchievements = false;
	unk_0xf8 = 0.0f;
	m_tutorialStep = 0;
	m_currentMusic = "none";
	unk_0xef = false;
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
    if (m_rateDelegate != NULL) {
        m_rateDelegate->updateRate();
    }
}

void GameManager::setup()
{
	GManager::setup();
}

void GameManager::encodeDataTo(DS_Dictionary* dict)
{
	dict->setDictForKey("scoreKeeper", m_scoreKeeper);
	dict->setDictForKey("valueKeeper", m_valueKeeper);
	dict->setDictForKey("reportedAchievements", AchievementManager::sharedState()->getReportedAchievements());
	dict->setBoolForKey("gameCenterEnabled", m_gameCenterEnabled);
	dict->setBoolForKey("firstSetup", m_firstSetup);
	dict->setBoolForKey("showedFirstTutorial", m_showedFirstTutorial);
	dict->setBoolForKey("musicEnabled", m_musicEnabled);
	dict->setBoolForKey("fxEnabled", m_fxEnabled);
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

	MoreGamesManager::sharedState()->encodeDataTo(dict);
	GameLevelManager::sharedState()->encodeDataTo(dict);
	GameStatsManager::sharedState()->encodeDataTo(dict);

	dict->setBoolForKey("autoCheckpoints", m_autoCheckpoints);
	dict->setBoolForKey("showSongMarkers", m_showSongMarkers);
	dict->setBoolForKey("showBPMMarkers", m_showBPMMarkers);
	dict->setBoolForKey("recordGameplay", m_recordGameplay);
	dict->setBoolForKey("autoRetryLevel", m_autoRetryLevel);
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
	dict->setBoolForKey("kEnableTutorial", m_fullUnlocked);
	dict->setIntegerForKey("binaryVersion", 12);

	dict->setIntegerForKey("timeCounter", getValidationNumber());
	dict->setBoolForKey("playerScoreValid", m_playerScoreValid);
}

void GameManager::dataLoaded(DS_Dictionary* dict)
{
	GameStatsManager::sharedState()->dataLoaded(dict);

	int binaryVersion = dict->getIntegerForKey("binaryVersion");
	if (binaryVersion > 9) {
		if (dict->getIntegerForKey("timeCounter") != getValidationNumber()) {
			GameStatsManager::sharedState()->setStat("6", 0);
			GameStatsManager::sharedState()->setStat("5", 0);
		}
	}

	m_scoreKeeper = dict->getDictForKey("scoreKeeper");
	m_scoreKeeper->retain();
	m_valueKeeper = dict->getDictForKey("valueKeeper");
	m_valueKeeper->retain();

	CCDictionary* reported = dict->getDictForKey("reportedAchievements");
	if (reported)
		AchievementManager::sharedState()->setReportedAchievements(reported);

	m_gameCenterEnabled = dict->getBoolForKey("gameCenterEnabled");
	m_firstSetup = dict->getBoolForKey("firstSetup");
	m_showedFirstTutorial = dict->getBoolForKey("showedFirstTutorial");
	m_musicEnabled = dict->getBoolForKey("musicEnabled");
	m_fxEnabled = dict->getBoolForKey("fxEnabled");

	if (m_musicEnabled)
		GameSoundManager::sharedManager()->setBGMusicVolume(1.0f);
	else
		GameSoundManager::sharedManager()->setBGMusicVolume(0.0f);

	if (m_fxEnabled)
		SimpleAudioEngine::sharedEngine()->setEffectsVolume(1.0f);
	else
		SimpleAudioEngine::sharedEngine()->setEffectsVolume(0.0f);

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

	MoreGamesManager::sharedState()->dataLoaded(dict);
	GameLevelManager::sharedState()->dataLoaded(dict);

	m_autoCheckpoints = dict->getBoolForKey("autoCheckpoints");
	m_showSongMarkers = dict->getBoolForKey("showSongMarkers");
	m_showBPMMarkers = dict->getBoolForKey("showBPMMarkers");
	m_recordGameplay = dict->getBoolForKey("recordGameplay");
	m_autoRetryLevel = dict->getBoolForKey("autoRetryLevel");
	m_showProgressBar = dict->getBoolForKey("showProgressBar");
	m_commentSortRecent = dict->getBoolForKey("commentSortRecent");
	m_performanceMode = dict->getBoolForKey("performanceMode");
	m_clickedEditor = dict->getBoolForKey("clickedEditor");
	m_clickedGarage = dict->getBoolForKey("clickedGarage");
	m_clickedName = dict->getBoolForKey("clickedName");
	m_clickedPractice = dict->getBoolForKey("clickedPractice");
	m_showedEditorGuide = dict->getBoolForKey("showedEditorGuide");
	m_playerScoreValid = dict->getBoolForKey("playerScoreValid");
	m_fullUnlocked = dict->getBoolForKey("kEnableTutorial"); // 0x194
	m_showedRateDiffDialog = dict->getBoolForKey("showedRateDiffDialog");
	m_showedRateStarDialog = dict->getBoolForKey("showedRateStarDialog");
	m_showedLowDetailDialog = dict->getBoolForKey("showedLowDetailDialog");
	m_hasRatedGame = dict->getBoolForKey("hasRatedGame");
	m_bootups = dict->getIntegerForKey("bootups") + 1;

	AchievementManager::sharedState()->setDontNotifyAch(true);
	if (binaryVersion <= 0)
		m_autoRetryLevel = true;
	verifyAchievementUnlocks();

	if (binaryVersion <= 11) {
		if (binaryVersion <= 10) {
			if (binaryVersion <= 3)
				verifyStarUnlocks();
			if (binaryVersion <= 9)
				verifyCoinUnlocks();

			GJGameLevel* level = GameLevelManager::sharedState()->getMainLevel(14);
			if (GameStatsManager::sharedState()->hasCompletedLevel(level))
				GameStatsManager::sharedState()->completedDemonLevel(level);
		}

		setGameVariable("0002", true);
		setGameVariable("0001", true);

		GameStatsManager::sharedState()->incrementStat("3", 0);
		GameStatsManager::sharedState()->incrementStat("6", 0);
		GameStatsManager::sharedState()->incrementStat("5", 0);
		GameStatsManager::sharedState()->incrementStat("4", 0);
		GameStatsManager::sharedState()->incrementStat("8", 0);
		GameStatsManager::sharedState()->incrementStat("2", 0);
		GameStatsManager::sharedState()->incrementStat("1", 0);
		GameStatsManager::sharedState()->incrementStat("7", 0);
	}

	AchievementManager::sharedState()->setDontNotifyAch(false);
}

int GameManager::getValidationNumber()
{
	int stars = GameStatsManager::sharedState()->getStat("6");
	int demons = GameStatsManager::sharedState()->getStat("5");
	return (int)floorf((float)(stars + demons) * 0.5346f);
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
	for (int i = 1; i != 17; i++) {
		GJGameLevel* level = GameLevelManager::sharedState()->getMainLevel(i);
		if (GameStatsManager::sharedState()->hasCompletedLevel(level))
			GameStatsManager::sharedState()->completedStarLevel(level);
	}
}

// 1.8 @0x1e1c50: if the saved coin stat ("8") is higher than the coins the player can actually have
// (main level coins + map pack rewards), reset the coin achievements, the stat and the icon/color selection
void GameManager::verifyCoinUnlocks()
{
	int coins = GameStatsManager::sharedState()->getStat("8");

	int levelCoins = 0;
	for (int i = 1; i != 17; i++) {
		GJGameLevel* level = GameLevelManager::sharedState()->getMainLevel(i);
		if (GameStatsManager::sharedState()->hasCompletedLevel(level)) {
			if (GameStatsManager::sharedState()->hasUniqueItem(level->getCoinKey(1)))
				levelCoins++;
			if (GameStatsManager::sharedState()->hasUniqueItem(level->getCoinKey(2)))
				levelCoins++;
			if (GameStatsManager::sharedState()->hasUniqueItem(level->getCoinKey(3)))
				levelCoins++;
		}
	}

	// map pack ID, coins it rewards
	CCArray* packs = CCArray::create(
		CCString::create("1"), CCString::create("1"),
		CCString::create("2"), CCString::create("1"),
		CCString::create("3"), CCString::create("1"),
		CCString::create("5"), CCString::create("1"),
		CCString::create("6"), CCString::create("1"),
		CCString::create("7"), CCString::create("1"),
		CCString::create("8"), CCString::create("1"),
		CCString::create("9"), CCString::create("1"),
		CCString::create("10"), CCString::create("1"),
		CCString::create("11"), CCString::create("1"),
		CCString::create("19"), CCString::create("2"),
		CCString::create("20"), CCString::create("2"),
		CCString::create("21"), CCString::create("2"),
		CCString::create("22"), CCString::create("2"),
		CCString::create("26"), CCString::create("2"),
		CCString::create("27"), CCString::create("2"),
		CCString::create("28"), CCString::create("2"),
		CCString::create("29"), CCString::create("2"),
		CCString::create("30"), CCString::create("2"),
		CCString::create("31"), CCString::create("2"),
		CCString::create("32"), CCString::create("1"),
		CCString::create("33"), CCString::create("1"),
		CCString::create("34"), CCString::create("1"),
		CCString::create("35"), CCString::create("1"),
		CCString::create("36"), CCString::create("1"),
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
		GameStatsManager::sharedState()->setStat("8", total);

		m_playerColor = 0;
		m_playerColor2 = 3;
		m_playerFrame = 1;
		m_playerShip = 1;
		m_playerBall = 1;
		m_playerBird = 1;
		m_playerStreak = 1;
		m_playerIconType = IconType::Cube;
	}
}

void GameManager::loadBackground(int backID)
{
	int bgID = 1;
	if (backID > 0)
		bgID = backID > 5 ? 5 : backID;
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
	for (int i = 1; i < 6; i++)
		CCFileUtils::sharedFileUtils()->removeFullPath(CCString::createWithFormat("game_bg_%02d_001.png", i)->getCString());
}

void GameManager::loadGround(int gID)
{
	int groundID = 1;
	if (gID > 0)
		groundID = gID > 5 ? 5 : gID;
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
        m_id = bgID > 5 ? 5 : bgID;
	this->loadBackground(m_id);
	return CCString::createWithFormat("game_bg_%02d_001.png", m_id)->getCString();
}

char const* GameManager::getGTexture(int gID)
{
    int m_id = 1;
    if (gID > 0)
        m_id = gID > 5 ? 5 : gID;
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
	if (std::string(m_currentMusic) == std::string(fileName) || std::string(fileName) == std::string(""))
		return;

	m_currentMusic = fileName;
	m_musicFadeVolume = 0.0f;
	m_musicTargetVolume = GameSoundManager::sharedManager()->getBGVol();
	SimpleAudioEngine::sharedEngine()->setBackgroundMusicVolume(m_musicFadeVolume);
	SimpleAudioEngine::sharedEngine()->playBackgroundMusic(fileName, true);
	unschedule((SEL_SCHEDULE)(&GameManager::updateMusicVolume));
	CCDirector::sharedDirector()->getScheduler()->scheduleSelector((SEL_SCHEDULE)(&GameManager::updateMusicVolume), this, 1.0f / 30.0f, kCCRepeatForever, 0.0f, false);
}

void GameManager::updateMusicVolume(float)
{
	m_musicFadeVolume += 0.04f;
	GameSoundManager* GSM = GameSoundManager::sharedManager();
	if (GSM->getBGVol() != m_musicTargetVolume || m_musicTargetVolume > GSM->getBGVol()) {
		unschedule((SEL_SCHEDULE)(&GameManager::updateMusicVolume));
		return;
	}
	if (m_musicFadeVolume < GSM->getBGVol()) {
		SimpleAudioEngine::sharedEngine()->setBackgroundMusicVolume(m_musicFadeVolume);
		return;
	}
	m_musicFadeVolume = GSM->getBGVol();
	SimpleAudioEngine::sharedEngine()->setBackgroundMusicVolume(m_musicFadeVolume);
	unschedule((SEL_SCHEDULE)(&GameManager::updateMusicVolume));
}

void GameManager::showTutorial(CCObject*)
{
	if (m_tutorialStep == 0) {
		TutorialPopup* popup = TutorialPopup::create("tutorial_MU01.png");
		popup->registerForCallback((SEL_MenuHandler)(&GameManager::showTutorial), this);
		popup->setTargetScene(AppDelegate::get()->getScenePointer());
		popup->show();
		m_tutorialStep = 1;
	}
	else if (m_tutorialStep == 1) {
		TutorialPopup* popup = TutorialPopup::create("tutorial_MU02.png");
		popup->setTargetScene(AppDelegate::get()->getScenePointer());
		popup->show();
		m_tutorialStep = 0;
	}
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
    static GameManager* gGameManager = NULL;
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

void GameManager::toggleFX()
{   
	m_fxEnabled ^= 1;
	if (m_fxEnabled)
		SimpleAudioEngine::sharedEngine()->setEffectsVolume(1.0f);
    else
		SimpleAudioEngine::sharedEngine()->setEffectsVolume(0.0f);
}

void GameManager::toggleMusic()
{
	m_musicEnabled ^= 1;
    if (m_musicEnabled)
		GameSoundManager::sharedManager()->setBGMusicVolume(1.0f);
	else
		GameSoundManager::sharedManager()->setBGMusicVolume(0.0f);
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
	m_scoreKeeper = CCDictionary::create(); 
	m_scoreKeeper->retain();
	
	m_valueKeeper = CCDictionary::create(); 
	m_valueKeeper->retain();

	m_playerUDID = PlatformToolbox::getUniqueUserID();
	m_playerName = "Player";
	m_playerUserID = 0;
	m_playerColor2 = 3;
	m_gameCenterEnabled = false;
	m_firstSetup = true;
	m_showedFirstTutorial = false;
	m_playerColor = 0;
	m_playerFrame = 1;
	m_playerShip = 1;
	m_playerBall = 1;
	m_playerBird = 1;
	m_playerStreak = 1;
	m_playerIconType = IconType::Cube;
	m_musicEnabled = true;
	m_fxEnabled = true;

    GameSoundManager::sharedManager()->setBGMusicVolume(1.0f);
    SimpleAudioEngine::sharedEngine()->setEffectsVolume(1.0f);

    GameLevelManager::sharedState()->firstSetup();
	GameStatsManager::sharedState()->firstSetup();

	m_autoCheckpoints = true;
	m_showSongMarkers = true;
	m_showBPMMarkers = false;
	m_autoRetryLevel = true;
	m_showProgressBar = false;
	m_commentSortRecent = false;
	m_performanceMode = false;
	m_fullUnlocked = false;
	unk_0xef = true;
	m_showedRateDiffDialog = false;
	m_showedRateStarDialog = false;
	m_showedLowDetailDialog = false;
	m_recordGameplay = false;
	m_playerScoreValid = false;
	setGameVariable("0002", true);
	setGameVariable("0001", true);
}

void GameManager::resetMusic()
{
	m_currentMusic = "";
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
			targetScene = MenuLayer::scene();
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
		targetScene = MenuLayer::scene();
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
	// two jump tables over levelID 1-16 in the binary; practice runs report the "a" achievements
	static char const* const practiceAch[] = { nullptr,
		"geometry.ach.level01a", "geometry.ach.level02a", "geometry.ach.level03a", "geometry.ach.level04a",
		"geometry.ach.level05a", "geometry.ach.level06a", "geometry.ach.level07a", "geometry.ach.level08a",
		"geometry.ach.level09a", "geometry.ach.level10a", "geometry.ach.level11a", "geometry.ach.level12a",
		"geometry.ach.level13a", "geometry.ach.level14a", "geometry.ach.level15a", "geometry.ach.level16a" };
	static char const* const normalAch[] = { nullptr,
		"geometry.ach.level01b", "geometry.ach.level02b", "geometry.ach.level03b", "geometry.ach.level04b",
		"geometry.ach.level05b", "geometry.ach.level06b", "geometry.ach.level07b", "geometry.ach.level08b",
		"geometry.ach.level09b", "geometry.ach.level10b", "geometry.ach.level11b", "geometry.ach.level12b",
		"geometry.ach.level13b", "geometry.ach.level14b", "geometry.ach.level15b", "geometry.ach.level16b" };

	if (!practiceMode && percent == 99)
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.special01", 100, false);
	if ((unsigned int)levelID > 16 || levelID == 0)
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

char const* GameManager::getLevelKey(int levelID, int type)
{
	return CCString::createWithFormat("%i_%02d", levelID, type)->getCString();
}

int GameManager::getResultForLevel(int levelID, int type)
{
	CCString* result = (CCString*)m_scoreKeeper->objectForKey(getLevelKey(levelID, type));
	if (!result)
		return 0;
	return result->intValue();
}

int GameManager::getNextLevel(int levelID, int type)
{
	return levelID + 1;
}

int GameManager::highestLevelForType(int type)
{
	const char* key = CCString::createWithFormat("highest_%02d", type)->getCString();
	return MAX(1000, m_scoreKeeper->valueForKey(key)->intValue());
}

void GameManager::updateHighest(int levelID, int type)
{
	if (highestLevelForType(type) < levelID) {
		const char* key = CCString::createWithFormat("highest_%02d", type)->getCString();
		int next = getNextLevel(levelID, type);
		m_scoreKeeper->setObject(CCString::createWithFormat("%i", next == -1 ? levelID : next - 1), key);
	}
}

void GameManager::registerLevelResult(int levelID, int type, int result)
{
	updateHighest(levelID, type);
	int old = getResultForLevel(levelID, type);
	if (old > result || old == 0) {
		m_scoreKeeper->setObject(CCString::createWithFormat("%i", result), getLevelKey(levelID, type));
		m_wasHigh = true;
	}
	else {
		m_wasHigh = false;
	}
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
	return getTime() - unk_0xf8 < 240.0f;
}

void GameManager::tryCacheAd()
{
	if (getTime() - m_lastAdCacheTime >= 60.0f) {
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

bool GameManager::shouldShowTutorial(int tutorial)
{
	const char* key = CCString::createWithFormat("tut_%02d", tutorial)->getCString();
	bool shown = m_valueKeeper->valueForKey(key)->boolValue();
	if (!shown)
		m_valueKeeper->setObject(CCString::createWithFormat("%i", 1), key);
	return !shown;
}

void GameManager::reactivateTutorial()
{
	for (int i = 0; i < 10; i++)
		m_valueKeeper->setObject(CCString::createWithFormat("%i", 0), CCString::createWithFormat("tut_%02d", i)->getCString());
	m_showedFirstTutorial = false;
}
bool GameManager::getGameVariable(char const* key)
{
	return m_valueKeeper->valueForKey(CCString::createWithFormat("gv_%s", key)->getCString())->boolValue();
}

void GameManager::setGameVariable(char const* key, bool value)
{
	m_valueKeeper->setObject(CCString::createWithFormat("%i", value), CCString::createWithFormat("gv_%s", key)->getCString());
}

void GameManager::toggleGameVariable(char const* key)
{
	bool value = !GameManager::sharedState()->getGameVariable(key);
	GameManager::sharedState()->setGameVariable(key, value);
}

int GameManager::getIntGameVariable(char const* key)
{
	return m_valueKeeper->valueForKey(CCString::createWithFormat("gv_%s", key)->getCString())->intValue();
}

void GameManager::setIntGameVariable(char const* key, int value)
{
	m_valueKeeper->setObject(CCString::createWithFormat("%i", value), CCString::createWithFormat("gv_%s", key)->getCString());
}

void GameManager::doQuickSave()
{
	m_quickSave = true;
	save();
	m_quickSave = false;
}
