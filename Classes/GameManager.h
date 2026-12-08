#ifndef __GeometryDash__GameManager__
#define __GeometryDash__GameManager__

#include "cocos2d.h"
#include "GManager.h"
#include "SimplePlayer.h"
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
    Special = 7 // GJGarageLayer::checkSpecial / GaragePage (streaks)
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

	virtual void encodeDataTo(DS_Dictionary* dict);
	virtual void dataLoaded(DS_Dictionary* dict);
    virtual void firstLoad();
    /**
    @param col The number of the player color.
    @returns an RGB color in ccColor3B form corresponding to the player color #.
    */
    cocos2d::ccColor3B colorForIdx(int col);

	// 1.93 layout (ctor inlined into sharedState 0x1ecd40; 0xef..0xf1 are not zeroed there)
	bool m_reloadSwitchScreen; // 0xef, reloadAll arg 1: reloadAllStep3 toggles fullscreen when set
	bool m_reloadFullscreen; // 0xf0, reloadAll arg 2
	bool m_reloading; // 0xf1, set by reloadAll; read by reloadAllStep2 / reloadAllStep5
	bool unk_0xf2; // 0xf2, cleared by init
	bool unk_0xf3; // 0xf3, cleared by init, set by firstLoad
	CC_SYNTHESIZE_RETAIN(cocos2d::CCDictionary*, m_valueKeeper, ValueKeeper); // 0xf4
	double unk_0xf8; // 0xf8, compared against the time helper in hasShownAdRecently (< 240s)
	double m_lastAdCacheTime; // 0x100, tryCacheAd
	int unk_0x108; // 0x108, zeroed by the ctor only
	int unk_0x10c; // 0x10c, zeroed by the ctor only
	bool m_loaded; // 0x110, set at the end of firstLoad / dataLoaded

	CC_SYNTHESIZE(bool, m_didSyncAchievements, DidSyncAchievements); // 0x111
	CC_SYNTHESIZE(std::string, m_editorCopyString, EditorCopyString); // 0x114
	CC_SYNTHESIZE(PlayLayer*, m_playLayer, PlayLayer); // 0x118
	CC_SYNTHESIZE(LevelSelectLayer*, m_levelSelectLayer, LevelSelectLayer); // 0x11c
	CC_SYNTHESIZE(bool, m_mainMenuActive, MainMenuActive); // 0x120
	CC_SYNTHESIZE(PremiumPopup*, m_premiumPopup, PremiumPopup); // 0x124
	CC_SYNTHESIZE(bool, m_firstSetup, FirstSetup); // 0x128
	CC_SYNTHESIZE(bool, m_showedMenu, ShowedMenu); // 0x129
	CC_SYNTHESIZE(std::string, m_playerUDID, PlayerUDID); // 0x12c
	CC_SYNTHESIZE(std::string, m_playerName, PlayerName); // 0x130
	CC_SYNTHESIZE(int, m_playerUserID, PlayerUserID); // 0x134
	CC_SYNTHESIZE(bool, m_playerScoreValid, PlayerScoreValid); // 0x138
	float m_bgVolume; // 0x13c, "bgVolume"
	float m_sfxVolume; // 0x140, "sfxVolume"
	float m_timeOffset; // 0x144, "timeOffset"
	CC_SYNTHESIZE(bool, m_didRateGame, DidRateGame); // 0x148
	CC_SYNTHESIZE(bool, m_didLikeFacebook, DidLikeFacebook); // 0x149
	CC_SYNTHESIZE(bool, m_didFollowTwitter, DidFollowTwitter); // 0x14a
	CC_SYNTHESIZE(bool, m_didSubYouTube, DidSubYouTube); // 0x14b
	CC_SYNTHESIZE(bool, m_didPauseBGMusic, DidPauseBGMusic); // 0x14c
	CC_SYNTHESIZE(bool, m_wasHigh, WasHigh); // 0x14d
	CC_SYNTHESIZE(bool, m_editMode, EditMode); // 0x14e
	CC_SYNTHESIZE(LastGameScene, m_lastScene, LastScene); // 0x150
	CC_SYNTHESIZE(LastGameScene, m_lastScene2, LastScene2); // 0x154
	CC_SYNTHESIZE(bool, m_returnToSearch, ReturnToSearch); // 0x158

	// Icons
	CC_SYNTHESIZE(int, m_playerFrame, PlayerFrame); // 0x15c
	CC_SYNTHESIZE(int, m_playerShip, PlayerShip); // 0x160
	CC_SYNTHESIZE(int, m_playerBall, PlayerBall); // 0x164
	CC_SYNTHESIZE(int, m_playerBird, PlayerBird); // 0x168
	CC_SYNTHESIZE(int, m_playerColor, PlayerColor); // 0x16c
	CC_SYNTHESIZE(int, m_playerColor2, PlayerColor2); // 0x170
	CC_SYNTHESIZE(int, m_playerStreak, PlayerStreak); // 0x174
	CC_SYNTHESIZE(IconType, m_playerIconType, PlayerIconType); // 0x178

	CC_SYNTHESIZE(bool, m_didSetupEveryplay, DidSetupEveryplay); // 0x17c
	CC_SYNTHESIZE(bool, m_showSongMarkers, ShowSongMarkers); // 0x17d
	CC_SYNTHESIZE(bool, m_showBPMMarkers, ShowBPMMarkers); // 0x17e
	CC_SYNTHESIZE(bool, m_recordGameplay, RecordGameplay); // 0x17f
	CC_SYNTHESIZE(bool, m_showProgressBar, ShowProgressBar) // 0x180
	CC_SYNTHESIZE(bool, m_performanceMode, PerformanceMode); // 0x181
	CC_SYNTHESIZE(bool, m_commentSortRecent, CommentSortRecent); // 0x182
	CC_SYNTHESIZE(bool, m_showedPirate, ShowedPirate); // 0x183
	CC_SYNTHESIZE(bool, m_clickedGarage, ClickedGarage); // 0x184
	CC_SYNTHESIZE(bool, m_clickedEditor, ClickedEditor); // 0x185
	CC_SYNTHESIZE(bool, m_clickedName, ClickedName); // 0x186
	CC_SYNTHESIZE(bool, m_clickedPractice, ClickedPractice); // 0x187
	CC_SYNTHESIZE(bool, m_showedEditorGuide, ShowedEditorGuide); // 0x188
	CC_SYNTHESIZE(bool, m_showedRateDiffDialog, ShowedRateDiffDialog); // 0x189
	CC_SYNTHESIZE(bool, m_showedRateStarDialog, ShowedRateStarDialog); // 0x18a
	CC_SYNTHESIZE(bool, m_showedLowDetailDialog, ShowedLowDetailDialog); // 0x18b

	CC_SYNTHESIZE(GameRateDelegate*, m_rateDelegate, RateDelegate); // 0x18c
	CC_SYNTHESIZE(cocos2d::ccColor3B, m_storedColor, StoredColor); // 0x190
	CC_SYNTHESIZE(int, m_lastLevelID, LastLevelID); // 0x194
	CC_SYNTHESIZE_READONLY(int, m_loadedBGIdx, LoadedBGIdx); // 0x198
	CC_SYNTHESIZE_READONLY(int, m_loadedGIdx, LoadedGIdx); // 0x19c
	CC_SYNTHESIZE(int, m_totalAttempts, TotalAttempts); // 0x1a0
	CC_SYNTHESIZE(int, m_bootups, Bootups); // 0x1a4
	CC_SYNTHESIZE(bool, m_hasRatedGame, HasRatedGame); // 0x1a8
	CC_SYNTHESIZE(bool, m_didPlayGame, DidPlayGame); // 0x1a9
	CC_SYNTHESIZE(bool, m_isResetting, IsResetting); // 0x1aa
	CC_SYNTHESIZE(bool, m_showingPromo, ShowingPromo); // 0x1ab
	CC_SYNTHESIZE(bool, m_testSmoothFix, TestSmoothFix); // 0x1ac
	CC_SYNTHESIZE(int, m_resolution, Resolution); // 0x1b0
	CC_SYNTHESIZE(cocos2d::TextureQuality, m_texQuality, TexQuality); // 0x1b4
};

#endif /* defined(__GeometryDash__GameManager__) */
