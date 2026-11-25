#ifndef __GeometryDash__GameManager__
#define __GeometryDash__GameManager__

#include "cocos2d.h"
#include "GManager.h"
#include <stdio.h>
// layers
#include "PlayLayer.h"
#include "LevelSelectLayer.h"

#define PLAY_LAYER GameManager::sharedState()->getPlayLayer()
#define WIN_SIZE cocos2d::CCDirector::sharedDirector()->getWinSize()
#define SCREEN_SCALE_F_W CCDirector::sharedDirector()->getScreenScaleFactorW()
#define SCREEN_SCALE_F_H CCDirector::sharedDirector()->getScreenScaleFactorH()
// apparently somehow for some reason robtop sometimes doesnt define GameManager as a variable in functions so i made this macro to make code slightly more readable
#define GM GameManager::sharedState()

// thanks geode
enum class UnlockType {
    Cube = 1,
    Col1 = 2,
    Col2 = 3,
    Ship = 4,
    Ball = 5,
    Bird = 6,
    Special = 7
};

// i'll figure these values out when i can
// omnimenu has some of these values
enum class LastGameScene {
	unk0 = 0,
	SearchScene = 1,
	EditorLevels = 2,
	unk3 = 3,
	unk4 = 4,
	unk5 = 5,
	CreatorsScores = 6,
	unk7 = 7,
	unk8 = 8,
	LevelSelect = 9,
	PreviousSearch = 10
};

// unused boomlings class
class PremiumPopup;

class GameRateDelegate {
public:
	virtual void updateRate();
};

class GameManager: public GManager {
public:
    GameManager();
    // ~GameManager();
    static GameManager* sharedState();
    virtual bool init();
    void applicationDidEnterBackground();
    void applicationWillEnterForeground();
    /**
    @param ach_ID The ID of the achievment of the achievement being reported (e.g. geometry.ach.moreGames)
    @param percentage The completion percentage of the achievement
    @param param_3 A bool parameter 
    */
    void reportAchievementWithID(char const* ach_ID, int percentage, bool param_3);
    void completedAchievement(char const* ach_ID);
    void verifyAchievementUnlocks();
    void verifyStarUnlocks();
    /**
    @param fileName The file of the music which will be faded in.
    */
    void fadeInMusic(char const* fileName);
    char const* iconKey(int id);
    bool isIconUnlocked(int id);
    void unlockIcon(int id);
    bool isColorUnlocked(int col, bool first);
    void unlockColor(int col, bool first);
    void syncPlatformAchievements();
	void rateGame();
    void toggleFX();
    void toggleMusic();
	void resetMusic();
    char const* colorKey(int col, bool first);
	void returnToLastScene(GJGameLevel* level);
	void reportPercentageForLevel(int levelID, int percent, bool practiceMode);
	void openEditorGuide();
	bool showInterstitial();
	// Win32 port: the binary has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void updateMusicVolume(float = 0.0f);
	void showTutorial(cocos2d::CCObject* = nullptr); // Win32 port: see updateMusicVolume
	char const* getLevelKey(int levelID, int type);
	int getResultForLevel(int levelID, int type);
	int getNextLevel(int levelID, int type);
	int highestLevelForType(int type);
	void updateHighest(int levelID, int type);
	void registerLevelResult(int levelID, int type, int result);
	void eventUnlockFeature(char const* feature);
	void unlockedPremium();
	void itemPurchased(char const* item);
	bool levelIsPremium(int levelID, int type);
	void claimItemsResponse(std::string response);
	bool showMainMenuAd();
	bool shouldShowInterstitial();
	bool showInterstitialForced();
	bool shouldShowTutorial(int tutorial);
	void reactivateTutorial();

	virtual void setup();
	virtual void encodeDataTo(DS_Dictionary* dict);
	virtual void dataLoaded(DS_Dictionary* dict);
    virtual void firstLoad();
    /**
    @param col The number of the player color.
    @returns an RGB color in ccColor3B form corresponding to the player color #.
    */
    cocos2d::ccColor3B colorForIdx(int col);

	// 1.3 offsets (cocos2d-x 2.0.1 base); ours differ
	bool unk_0xee; // 0x12e
	bool unk_0xef; // 0x12f
    
	cocos2d::CCDictionary* m_scoreKeeper; // 0x130
	cocos2d::CCDictionary* m_valueKeeper; // 0x134
	
	float unk_0xf8; // 0x138, zeroed in init
	int m_tutorialStep; // 0x13c, showTutorial
	std::string m_currentMusic; // 0x140, fadeInMusic
	float m_musicFadeVolume; // 0x144, fadeInMusic / updateMusicVolume
	float m_musicTargetVolume; // 0x148, fadeInMusic / updateMusicVolume

	CC_SYNTHESIZE(bool, m_didSyncAchievements, DidSyncAchievements); // 0x14c
	CC_SYNTHESIZE(PlayLayer*, m_playLayer, PlayLayer); // 0x150
	CC_SYNTHESIZE(LevelSelectLayer*, m_levelSelectLayer, LevelSelectLayer); // 0x154
	CC_SYNTHESIZE(bool, m_mainMenuActive, MainMenuActive); // 0x158
	CC_SYNTHESIZE(PremiumPopup*, m_premiumPopup, PremiumPopup); // 0x15c
	CC_SYNTHESIZE(bool, m_gameCenterEnabled, GameCenterEnabled); // 0x160
	CC_SYNTHESIZE(bool, m_firstSetup, FirstSetup); // 0x161
	CC_SYNTHESIZE(bool, m_showedFirstTutorial, ShowedFirstTutorial); // 0x162
	CC_SYNTHESIZE(std::string, m_playerUDID, PlayerUDID); // 0x164
	CC_SYNTHESIZE(std::string, m_playerName, PlayerName); // 0x168

	CC_SYNTHESIZE(bool, m_playerScoreValid, PlayerScoreValid); // 0x16c
	CC_SYNTHESIZE_READONLY(bool, m_musicEnabled, MusicEnabled); // 0x16d
	CC_SYNTHESIZE_READONLY(bool, m_fxEnabled, FxEnabled); // 0x16e
	CC_SYNTHESIZE(bool, m_didRateGame, DidRateGame); // 0x16f
	CC_SYNTHESIZE(bool, m_wasHigh, WasHigh); // 0x170
	CC_SYNTHESIZE(bool, m_editMode, EditMode); // 0x171
	CC_SYNTHESIZE(LastGameScene, m_lastScene, LastScene); // 0x174
	CC_SYNTHESIZE(LastGameScene, m_lastScene2, LastScene2); // 0x178
	CC_SYNTHESIZE(bool, m_returnToSearch, ReturnToSearch); // 0x17c

    // icons
	CC_SYNTHESIZE(int, m_playerFrame, PlayerFrame); // 0x180
	CC_SYNTHESIZE(int, m_playerColor, PlayerColor); // 0x184
	CC_SYNTHESIZE(int, m_playerColor2, PlayerColor2); // 0x188

	// the great boolean wall
	CC_SYNTHESIZE(bool, m_autoCheckpoints, AutoCheckpoints); // 0x18c
	CC_SYNTHESIZE(bool, m_showSongMarkers, ShowSongMarkers); // 0x18d
	CC_SYNTHESIZE(bool, m_showBPMMarkers, ShowBPMMarkers); // 0x18e
	CC_SYNTHESIZE(bool, m_recordGameplay, RecordGameplay); // 0x18f
	CC_SYNTHESIZE(bool, m_autoRetryLevel, AutoRetryLevel); // 0x190
	CC_SYNTHESIZE(bool, m_clickedGarage, ClickedGarage); // 0x191
	CC_SYNTHESIZE(bool, m_clickedEditor, ClickedEditor); // 0x192
	CC_SYNTHESIZE(bool, m_clickedName, ClickedName); // 0x193
	CC_SYNTHESIZE(bool, m_showedEditorGuide, ShowedEditorGuide); // 0x194
    
	CC_SYNTHESIZE(GameRateDelegate*, m_rateDelegate, RateDelegate); // 0x198
	CC_SYNTHESIZE(cocos2d::ccColor3B, m_storedColor, StoredColor); // 0x19c
	CC_SYNTHESIZE_READONLY(bool, m_fullUnlocked, FullUnlocked); // 0x19f, saved as "kEnableTutorial"
};

#endif /* defined(__GeometryDash__GameManager__) */
