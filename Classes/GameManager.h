#ifndef __GeometryDash__GameManager__
#define __GeometryDash__GameManager__

#include "cocos2d.h"
#include "GManager.h"
#include "SimplePlayer.h"
#include <stdio.h>
// layers
#include "PlayLayer.h"
#include "LevelSelectLayer.h"

class LevelEditorLayer;
class MenuLayer;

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
    Dart = 7, // 2.011: GJGarageLayer::checkDart
    Robot = 8, // 2.011: GJGarageLayer::checkRobot
    Special = 9 // 2.011: GJGarageLayer::checkSpecial / GaragePage (streaks)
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
    virtual ~GameManager();
    static GameManager* sharedState();
    /**
    @returns A background texture file depending on the value in the id field.
    */
    char const* getBGTexture(int bgID);
    /**
    @returns A ground texture file depending on the value in the id field.
    */
    char const* getGTexture(int gID);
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
    void verifyCoinUnlocks();
    void resetCoinUnlocks();
    void verifySyncedCoins();
    void checkSteamAchievementUnlock();
    /**
    @param fileName The file of the music which will be faded in.
    */
    void fadeInMusic(char const* fileName);
    char const* iconKey(int id, IconType type);
    bool isIconUnlocked(int id, IconType type);
    void unlockIcon(int id, IconType type);
    void lockIcon(int id, IconType type);
    bool isColorUnlocked(int col, bool first);
    void unlockColor(int col, bool first);
    void lockColor(int col, bool first);
    void loadBackground(int param_1);
    void loadGround(int gID);
    void syncPlatformAchievements();
    void followTwitter();
    void likeFacebook();
	void rateGame();
	void subYouTube();
    int colorForPos(int color);
    char const* colorKey(int col, bool first);
	void returnToLastScene(GJGameLevel* level);
	void reportPercentageForLevel(int levelID, int percent, bool practiceMode);
	bool getGameVariable(char const* key);
	void setGameVariable(char const* key, bool value);
	void toggleGameVariable(char const* key);
	int getIntGameVariable(char const* key);
	void setIntGameVariable(char const* key, int value);
	void doQuickSave();
	void unloadBackground();
	void openEditorGuide();
	bool showInterstitial();
	void resetAchievement(char const* ach_ID);
	void eventUnlockFeature(char const* feature);
	void unlockedPremium();
	void itemPurchased(char const* item);
	bool levelIsPremium(int levelID, int type);
	void claimItemsResponse(std::string response);
	bool showMainMenuAd();
	bool hasShownAdRecently();
	void tryCacheAd();
	bool shouldShowInterstitial();
	bool showInterstitialForced();
	bool shouldShowPromoInterstitial();
	bool showPromoInterstitial();
	void videoAdShowed();
	void videoAdHidden();
	void updateMusic();
	void loadVideoSettings();
	void didExitPlayscene();
	void startUpdate();
	virtual void update(float dt);
	void reloadAll(bool switchScreen, bool fullscreen, bool unused); // 1.93: the third argument is never read
	void reloadAllStep2();
	void reloadAllStep3();
	void reloadAllStep4();
	void reloadAllStep5();
	void switchScreenMode(bool fullscreen, bool unused);
	cocos2d::CCSize resolutionForKey(int key);
	// 2.011
	void loadFont(int idx); // 0x239b60
	const char* getFontFile(int idx); // 0x239c30
	const char* getFontTexture(int idx); // 0x239cd0
	void accountStatusChanged();
	void resetAllIcons();
	void recountUserStats(std::string starList);
	void safePopScene();
	// custom objects (editor), keyed by "%i" in m_customObjectDict
	int addNewCustomObject(std::string objectString);
	void removeCustomObject(int key);
	std::string stringForCustomObject(int key);
	void switchCustomObjects(int key1, int key2);
	cocos2d::CCArray* getOrderedCustomObjectKeys();
	int getNextUniqueObjectKey();
	int getNextUsedKey(int key, bool previous);
	int reorderKey(int key, bool previous);

	virtual void encodeDataTo(DS_Dictionary* dict);
	virtual void dataLoaded(DS_Dictionary* dict);
    virtual void firstLoad();
    /**
    @param col The number of the player color.
    @returns an RGB color in ccColor3B form corresponding to the player color #.
    */
    cocos2d::ccColor3B colorForIdx(int col);

	// 2.011 layout (ctor inlined into sharedState 0x236b50, size 0x224; 0xef..0xf1 are not zeroed there)
	bool m_reloadSwitchScreen; // 0xef, reloadAll arg 1: reloadAllStep3 toggles fullscreen when set
	bool m_reloadFullscreen; // 0xf0, reloadAll arg 2
	bool m_reloading; // 0xf1, set by reloadAll; read by reloadAllStep2 / reloadAllStep5
	bool unk_0xf2; // 0xf2, cleared by init
	bool unk_0xf3; // 0xf3, cleared by init, set by firstLoad
	CC_SYNTHESIZE_RETAIN(cocos2d::CCDictionary*, m_valueKeeper, ValueKeeper); // 0xf4
	CC_SYNTHESIZE_RETAIN(cocos2d::CCDictionary*, m_customObjectDict, CustomObjectDict); // 0xf8
	double unk_0xfc; // 0xfc, compared against the time helper in hasShownAdRecently (< 240s)
	double m_lastAdCacheTime; // 0x104, tryCacheAd
	int unk_0x10c; // 0x10c, zeroed by the ctor only
	int unk_0x110; // 0x110, zeroed by the ctor only
	bool m_loaded; // 0x114, set at the end of firstLoad / dataLoaded

	CC_SYNTHESIZE(bool, m_didSyncAchievements, DidSyncAchievements); // 0x115
	CC_SYNTHESIZE(std::string, m_editorCopyString, EditorCopyString); // 0x118
	CC_SYNTHESIZE(PlayLayer*, m_playLayer, PlayLayer); // 0x11c
	CC_SYNTHESIZE(LevelEditorLayer*, m_editorLayer, EditorLayer); // 0x120
	CC_SYNTHESIZE(LevelSelectLayer*, m_levelSelectLayer, LevelSelectLayer); // 0x124
	CC_SYNTHESIZE(MenuLayer*, m_menuLayer, Menulayer); // 0x128
	CC_SYNTHESIZE(bool, m_mainMenuActive, MainMenuActive); // 0x12c
	CC_SYNTHESIZE(PremiumPopup*, m_premiumPopup, PremiumPopup); // 0x130
	CC_SYNTHESIZE(bool, m_firstSetup, FirstSetup); // 0x134
	CC_SYNTHESIZE(bool, m_showedMenu, ShowedMenu); // 0x135
	CC_SYNTHESIZE(std::string, m_playerUDID, PlayerUDID); // 0x138
	CC_SYNTHESIZE(std::string, m_playerName, PlayerName); // 0x13c
	CC_SYNTHESIZE(int, m_playerUserID, PlayerUserID); // 0x140
	CC_SYNTHESIZE(bool, m_playerScoreValid, PlayerScoreValid); // 0x144
	float m_bgVolume; // 0x148, "bgVolume"
	float m_sfxVolume; // 0x14c, "sfxVolume"
	float m_timeOffset; // 0x150, "timeOffset"
	CC_SYNTHESIZE(bool, m_didRateGame, DidRateGame); // 0x154
	CC_SYNTHESIZE(bool, m_didLikeFacebook, DidLikeFacebook); // 0x155
	CC_SYNTHESIZE(bool, m_didFollowTwitter, DidFollowTwitter); // 0x156
	CC_SYNTHESIZE(bool, m_didSubYouTube, DidSubYouTube); // 0x157
	CC_SYNTHESIZE(bool, m_didPauseBGMusic, DidPauseBGMusic); // 0x158
	CC_SYNTHESIZE(bool, m_wasHigh, WasHigh); // 0x159
	CC_SYNTHESIZE(bool, m_editMode, EditMode); // 0x15a
	CC_SYNTHESIZE(LastGameScene, m_lastScene, LastScene); // 0x15c
	CC_SYNTHESIZE(LastGameScene, m_lastScene2, LastScene2); // 0x160
	CC_SYNTHESIZE(bool, m_returnToSearch, ReturnToSearch); // 0x164

	// Icons (2.011): stored as seed = value + rand and rand (rand from lrand48, 0..999), plus the plain value;
	// the getters return seed - rand
	virtual int getPlayerFrame() const;
	virtual void setPlayerFrame(int frame);
	virtual int getPlayerShip() const;
	virtual void setPlayerShip(int ship);
	virtual int getPlayerBall() const;
	virtual void setPlayerBall(int ball);
	virtual int getPlayerBird() const;
	virtual void setPlayerBird(int bird);
	virtual int getPlayerDart() const;
	virtual void setPlayerDart(int dart);
	virtual int getPlayerRobot() const;
	virtual void setPlayerRobot(int robot);
	virtual int getPlayerColor() const;
	virtual void setPlayerColor(int color);
	virtual int getPlayerColor2() const;
	virtual void setPlayerColor2(int color);
	virtual int getPlayerStreak() const;
	virtual void setPlayerStreak(int streak);
	int m_playerFrameSeed; // 0x168
	int m_playerFrameRand; // 0x16c
	int m_playerFrame; // 0x170
	int m_playerShipSeed; // 0x174
	int m_playerShipRand; // 0x178
	int m_playerShip; // 0x17c
	int m_playerBallSeed; // 0x180
	int m_playerBallRand; // 0x184
	int m_playerBall; // 0x188
	int m_playerBirdSeed; // 0x18c
	int m_playerBirdRand; // 0x190
	int m_playerBird; // 0x194
	int m_playerDartSeed; // 0x198
	int m_playerDartRand; // 0x19c
	int m_playerDart; // 0x1a0
	int m_playerRobotSeed; // 0x1a4
	int m_playerRobotRand; // 0x1a8
	int m_playerRobot; // 0x1ac
	int m_playerColorSeed; // 0x1b0
	int m_playerColorRand; // 0x1b4
	int m_playerColor; // 0x1b8
	int m_playerColor2Seed; // 0x1bc
	int m_playerColor2Rand; // 0x1c0
	int m_playerColor2; // 0x1c4
	int m_playerStreakSeed; // 0x1c8
	int m_playerStreakRand; // 0x1cc
	int m_playerStreak; // 0x1d0
	CC_SYNTHESIZE(bool, m_playerGlow, PlayerGlow); // 0x1d4
	CC_SYNTHESIZE(IconType, m_playerIconType, PlayerIconType); // 0x1d8

	CC_SYNTHESIZE(bool, m_didSetupEveryplay, DidSetupEveryplay); // 0x1dc
	CC_SYNTHESIZE(bool, m_showSongMarkers, ShowSongMarkers); // 0x1dd
	CC_SYNTHESIZE(bool, m_showBPMMarkers, ShowBPMMarkers); // 0x1de
	CC_SYNTHESIZE(bool, m_recordGameplay, RecordGameplay); // 0x1df
	CC_SYNTHESIZE(bool, m_showProgressBar, ShowProgressBar) // 0x1e0
	CC_SYNTHESIZE(bool, m_performanceMode, PerformanceMode); // 0x1e1
	CC_SYNTHESIZE(bool, m_commentSortRecent, CommentSortRecent); // 0x1e2
	CC_SYNTHESIZE(bool, m_showedPirate, ShowedPirate); // 0x1e3
	CC_SYNTHESIZE(bool, m_clickedGarage, ClickedGarage); // 0x1e4
	CC_SYNTHESIZE(bool, m_clickedEditor, ClickedEditor); // 0x1e5
	CC_SYNTHESIZE(bool, m_clickedName, ClickedName); // 0x1e6
	CC_SYNTHESIZE(bool, m_clickedPractice, ClickedPractice); // 0x1e7
	CC_SYNTHESIZE(bool, m_showedEditorGuide, ShowedEditorGuide); // 0x1e8
	CC_SYNTHESIZE(bool, m_showedRateDiffDialog, ShowedRateDiffDialog); // 0x1e9
	CC_SYNTHESIZE(bool, m_showedRateStarDialog, ShowedRateStarDialog); // 0x1ea
	CC_SYNTHESIZE(bool, m_showedLowDetailDialog, ShowedLowDetailDialog); // 0x1eb

	CC_SYNTHESIZE(GameRateDelegate*, m_rateDelegate, RateDelegate); // 0x1ec
	CC_SYNTHESIZE(cocos2d::ccColor3B, m_storedColor, StoredColor); // 0x1f0
	CC_SYNTHESIZE(int, m_lastLevelID, LastLevelID); // 0x1f4
	CC_SYNTHESIZE(int, m_lastCustomColorIdx, LastCustomColorIdx); // 0x1f8, 10 from the ctor
	CC_SYNTHESIZE(int, m_lastGroupID, LastGroupID); // 0x1fc
	CC_SYNTHESIZE_READONLY(int, m_loadedBGIdx, LoadedBGIdx); // 0x200
	CC_SYNTHESIZE_READONLY(int, m_loadedGIdx, LoadedGIdx); // 0x204
	CC_SYNTHESIZE_READONLY(int, m_loadedFontIdx, LoadedFontIdx); // 0x208
	CC_SYNTHESIZE(int, m_totalAttempts, TotalAttempts); // 0x20c
	CC_SYNTHESIZE(int, m_bootups, Bootups); // 0x210
	CC_SYNTHESIZE(bool, m_hasRatedGame, HasRatedGame); // 0x214
	CC_SYNTHESIZE(bool, m_didPlayGame, DidPlayGame); // 0x215
	CC_SYNTHESIZE(bool, m_isResetting, IsResetting); // 0x216
	CC_SYNTHESIZE(bool, m_showingPromo, ShowingPromo); // 0x217
	CC_SYNTHESIZE(bool, m_testSmoothFix, TestSmoothFix); // 0x218
	CC_SYNTHESIZE(bool, m_hasRatingPower, HasRatingPower); // 0x219, "hasRP"
	CC_SYNTHESIZE(bool, m_fetchNewLevelsQueued, FetchNewLevelsQueued); // 0x21a
	CC_SYNTHESIZE(int, m_resolution, Resolution); // 0x21c
	CC_SYNTHESIZE(cocos2d::TextureQuality, m_texQuality, TexQuality); // 0x220
};

#endif /* defined(__GeometryDash__GameManager__) */
