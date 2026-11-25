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

USING_NS_CC;
using namespace CocosDenshion;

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
	// 1.3 binary: inlined into GameManager::sharedState (0x14160c): operator new(0x1a0) + memset 0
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
	m_lastScene2 = LastGameScene::unk0;
	m_returnToSearch = false;
	m_fullUnlocked = false;
    m_didSyncAchievements = false;
    m_mainMenuActive = false;
    m_playerScoreValid = false;
    m_musicEnabled = false;
    m_fxEnabled = false;
    m_didRateGame = false;
    m_lastScene = LastGameScene::unk0;
    m_playerFrame = 0;
    m_playerColor = 0;
    m_playerColor2 = 0;
    m_autoCheckpoints = false;
    m_showSongMarkers = false;
    m_showBPMMarkers = false;
    m_recordGameplay = false;
    m_autoRetryLevel = false;
    m_clickedGarage = false;
    m_clickedEditor = false;
    m_clickedName = false;
    m_showedEditorGuide = false;
    m_rateDelegate = NULL;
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
	dict->setIntegerForKey("playerFrame", m_playerFrame);
	dict->setIntegerForKey("playerColor", m_playerColor);
	dict->setIntegerForKey("playerColor2", m_playerColor2);

	MoreGamesManager::sharedState()->encodeDataTo(dict);
	GameLevelManager::sharedState()->encodeDataTo(dict);
	GameStatsManager::sharedState()->encodeDataTo(dict);

	dict->setBoolForKey("autoCheckpoints", m_autoCheckpoints);
	dict->setBoolForKey("showSongMarkers", m_showSongMarkers);
	dict->setBoolForKey("showBPMMarkers", m_showBPMMarkers);
	dict->setBoolForKey("recordGameplay", m_recordGameplay);
	dict->setBoolForKey("autoRetryLevel", m_autoRetryLevel);
	dict->setBoolForKey("clickedGarage", m_clickedGarage);
	dict->setBoolForKey("clickedEditor", m_clickedEditor);
	dict->setBoolForKey("clickedName", m_clickedName);
	dict->setBoolForKey("showedEditorGuide", m_showedEditorGuide);
	dict->setBoolForKey("kEnableTutorial", m_fullUnlocked);
	dict->setIntegerForKey("binaryVersion", 4);
	dict->setBoolForKey("playerScoreValid", m_playerScoreValid);
}

void GameManager::dataLoaded(DS_Dictionary* dict)
{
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
	m_playerFrame = dict->getIntegerForKey("playerFrame");
	m_playerColor = dict->getIntegerForKey("playerColor");
	m_playerColor2 = dict->getIntegerForKey("playerColor2");

	MoreGamesManager::sharedState()->dataLoaded(dict);
	GameLevelManager::sharedState()->dataLoaded(dict);
	GameStatsManager::sharedState()->dataLoaded(dict);

	m_autoCheckpoints = dict->getBoolForKey("autoCheckpoints");
	m_showSongMarkers = dict->getBoolForKey("showSongMarkers");
	m_showBPMMarkers = dict->getBoolForKey("showBPMMarkers");
	m_recordGameplay = dict->getBoolForKey("recordGameplay");
	m_autoRetryLevel = dict->getBoolForKey("autoRetryLevel");
	m_clickedEditor = dict->getBoolForKey("clickedEditor");
	m_clickedGarage = dict->getBoolForKey("clickedGarage");
	m_clickedName = dict->getBoolForKey("clickedName");
	m_showedEditorGuide = dict->getBoolForKey("showedEditorGuide");
	m_playerScoreValid = dict->getBoolForKey("playerScoreValid");
	m_fullUnlocked = dict->getBoolForKey("kEnableTutorial");

	int binaryVersion = dict->getIntegerForKey("binaryVersion");
	if (binaryVersion <= 0)
		m_autoRetryLevel = true;

	verifyAchievementUnlocks();

	if (binaryVersion <= 3)
		verifyStarUnlocks();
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
	AchievementManager::sharedState()->setDontNotifyAch(true);
	for (int i = 1; i != 11; i++) {
		GJGameLevel* level = GameLevelManager::sharedState()->getMainLevel(i);
		if (GameStatsManager::sharedState()->hasCompletedLevel(level))
			GameStatsManager::sharedState()->completedStarLevel(level);
	}
	AchievementManager::sharedState()->setDontNotifyAch(false);
}

char const* GameManager::iconKey(int id)
{
	return CCString::createWithFormat("i_%i", id)->getCString();
}

bool GameManager::isIconUnlocked(int id)
{
	if (id <= 4)
		return true;
	return m_valueKeeper->valueForKey(iconKey(id))->boolValue();
}

void GameManager::unlockIcon(int id)
{
	m_valueKeeper->setObject(CCString::createWithFormat("%i", 1), iconKey(id));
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
	getScheduler()->scheduleSelector((SEL_SCHEDULE)(&GameManager::updateMusicVolume), this, 1.0f / 30.0f, kCCRepeatForever, 0.0f, false);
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
		CCDictionary* ach = (CCDictionary*)achievements->objectAtIndex(i);
		const char* identifier = ((CCString*)ach->objectForKey("identifier"))->getCString();
		int percent = AchievementManager::sharedState()->percentForAchievement(identifier);
		AchievementManager::sharedState()->reportPlatformAchievementWithID(identifier, percent);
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
		unlockIcon(num);
	else if (std::string(kind) == std::string("color"))
		unlockColor(num - 1, true);
	else if (std::string(kind) == std::string("color2"))
		unlockColor(num - 1, false);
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
	m_gameCenterEnabled = false;
	m_firstSetup = true;
	m_showedFirstTutorial = false;
	m_playerColor = 0;
	m_playerColor2 = 3;
	m_playerFrame = 1;
	m_musicEnabled = true;
	m_fxEnabled = true;

    GameSoundManager::sharedManager()->setBGMusicVolume(1.0f);
    SimpleAudioEngine::sharedEngine()->setEffectsVolume(1.0f);

    GameLevelManager::sharedState()->firstSetup();
	GameStatsManager::sharedState()->firstSetup();

	m_autoCheckpoints = true;
	m_showSongMarkers = true;
	m_showBPMMarkers = true;
	m_autoRetryLevel = true;
	m_fullUnlocked = false;
	unk_0xef = true;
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
	// 1.3: two jump tables on levelID 1..10 (0x142bc0); other IDs report nothing
	if (levelID < 1 || levelID > 10)
		return;
	static const char* const practiceAch[] = {
		"geometry.ach.level01a", "geometry.ach.level02a", "geometry.ach.level03a", "geometry.ach.level04a", "geometry.ach.level05a",
		"geometry.ach.level06a", "geometry.ach.level07a", "geometry.ach.level08a", "geometry.ach.level09a", "geometry.ach.level10a",
	};
	static const char* const normalAch[] = {
		"geometry.ach.level01b", "geometry.ach.level02b", "geometry.ach.level03b", "geometry.ach.level04b", "geometry.ach.level05b",
		"geometry.ach.level06b", "geometry.ach.level07b", "geometry.ach.level08b", "geometry.ach.level09b", "geometry.ach.level10b",
	};
	const char* ach = practiceMode ? practiceAch[levelID - 1] : normalAch[levelID - 1];
	GameManager::sharedState()->reportAchievementWithID(ach, percent, false);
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