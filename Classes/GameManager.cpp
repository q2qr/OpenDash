#include "GameManager.h"

#include "AchievementManager.h"
#include "GameSoundManager.h"
#include "GameLevelManager.h"
#include "GameStatsManager.h"
#include "SimpleAudioEngine.h"
#include "GameToolbox.h"
#include "PlatformToolbox.h"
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

	// MoreGamesManager::sharedState()->encodeDataTo(dict);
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
	dict->setBoolForKey("kEnableTutorial", m_fullUnlocked);
	dict->setIntegerForKey("binaryVersion", 11);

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

	// TODO(MoreGamesManager::dataLoaded): needed here
	// MoreGamesManager::sharedState()->dataLoaded(dict);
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

	if (binaryVersion <= 0)
		m_autoRetryLevel = true;

	verifyAchievementUnlocks();
	AchievementManager::sharedState()->setDontNotifyAch(true);

	if (binaryVersion <= 10) {
		if (binaryVersion <= 3)
			verifyStarUnlocks();
		if (binaryVersion <= 9)
			verifyCoinUnlocks();

		GJGameLevel* level = GameLevelManager::sharedState()->getMainLevel(14);
		if (GameStatsManager::sharedState()->hasCompletedLevel(level))
			GameStatsManager::sharedState()->completedDemonLevel(level);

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
	for (int i = 1; i != 16; i++) {
		GJGameLevel* level = GameLevelManager::sharedState()->getMainLevel(i);
		if (GameStatsManager::sharedState()->hasCompletedLevel(level))
			GameStatsManager::sharedState()->completedStarLevel(level);
	}
}

void GameManager::verifyCoinUnlocks()
{
	// TODO: 9781-byte function (0x1acfe0) not decompiled yet
}

void GameManager::loadBackground(int backID)
{
	int bgID = backID;
	if (3 < backID) {
        bgID = 4;
    }
	if (backID < 1) {
        bgID = 1;
    }
    if (bgID != m_loadedBGIdx) {
		CCString* bgStr;
		CCTextureCache* pTextureCache = CCTextureCache::sharedTextureCache();
		if (m_loadedBGIdx != 0)
		{
			bgStr = CCString::createWithFormat("game_bg_%02d_001.png", bgID);
			// pTextureCache->removeTextureForKey(bgStr->getCString);
		}
		bgStr = CCString::createWithFormat("game_bg_%02d_001.png", bgID);
		pTextureCache->addImage(bgStr->getCString());
		m_loadedBGIdx = bgID;
    }
}

void GameManager::loadGround(int gID)
{
    int groundID = gID;
    if (3 < gID) {
        groundID = 4;
    }
    if (gID < 1) {
        groundID = 1;
    }
    if (groundID != m_loadedGIdx)
    {
        CCString* groundStr;
        CCTextureCache* pTextureCache = CCTextureCache::sharedTextureCache();
        if (m_loadedGIdx != 0)
        {
            groundStr = CCString::createWithFormat("groundSquare_%02d_001.png", groundID);
            // MISSING CC FUNCTION: pTextureCache->removeTextureForKey(groundStr->getCString);
        }
        groundStr = CCString::createWithFormat("groundSquare_%02d_001.png", groundID);
        pTextureCache->addImage(groundStr->getCString());
        m_loadedGIdx = groundID;
    }
}

// m_id in these 2 functions is a temporary variable used as a failsafe for overshooting on ground and background ids
char const* GameManager::getBGTexture(int bgID)
{
    int m_id = bgID;
    if (3 < bgID) {
        m_id = 4;
    }
    if (bgID < 1) {
        m_id = 1;
    }
	this->loadBackground(m_id);
	return CCString::createWithFormat("game_bg_%02d_001.png", m_id)->getCString();
}

char const* GameManager::getGTexture(int gID)
{
    int m_id = gID;
    if (3 < gID) {
        m_id = 4;
    }
    if (gID < 1) {
        m_id = 1;
    }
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
    switch(color) {
        case 4: color = 16; break;
        case 5: color = 4; break;
        case 6: color = 5; break;
        case 7: color = 6; break;
        case 8: color = 13; break;
        case 9: color = 7; break;
        case 10: color = 8; break;
        case 11: color = 9; break;
        case 12: color = 10; break;
        case 13: color = 14; break;
        case 14: color = 11; break;
        case 15: color = 12; break;
        case 16: color = 17; break;
        case 17: color = 15;
    }
    return color;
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
	default: return ccc3(255, 255, 255);
	}
}

void GameManager::rateGame()
{
    if (GameToolbox::doWeHaveInternet()) {
        PlatformToolbox::openAppPage();
        m_didRateGame = true;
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
	// todo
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
		// TODO(AdToolbox::hasCachedInterstitial): not decompiled yet -- the binary returns here when it is true
		// if (AdToolbox::hasCachedInterstitial()) return;
		m_lastAdCacheTime = getTime();
		// TODO(AdToolbox::cacheInterstitial): not decompiled yet
		// AdToolbox::cacheInterstitial();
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