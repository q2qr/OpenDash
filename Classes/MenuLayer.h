#ifndef __GeometryDash__MenuLayer__
#define __GeometryDash__MenuLayer__

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "GooglePlayManager.h"

class CCMenuItemSpriteExtra;

class MenuLayer: public cocos2d::CCLayer, public FLAlertLayerProtocol, public GooglePlayDelegate {
public:
    static cocos2d::CCScene* scene(bool openOptions);
	NODE_FUNC(MenuLayer);
	virtual ~MenuLayer();
    bool init();

    void onPlay(cocos2d::CCObject* sender);
    void onGarage(cocos2d::CCObject* sender);
    void onCreator(cocos2d::CCObject* sender);
    void onOptions(cocos2d::CCObject* sender);
    void onOptionsInstant();
    void openOptions(bool videoOptions);
    void onQuit(cocos2d::CCObject* sender);
    void onYouTube(cocos2d::CCObject* sender);
    void onAchievements(cocos2d::CCObject* sender);
    void onStats(cocos2d::CCObject* sender);
    void onRobTop(cocos2d::CCObject* sender);
    void onFacebook(cocos2d::CCObject* sender);
    void onTwitter(cocos2d::CCObject* sender);
    void onTrailer(cocos2d::CCObject* sender);
    void onGooglePlayGames(cocos2d::CCObject* sender);
    void onGameCenter(cocos2d::CCObject* sender);
	void onFullVersion(cocos2d::CCObject* sender);
	void onEveryplay(cocos2d::CCObject* sender);
	void onMyProfile(cocos2d::CCObject* sender);
	void onNewgrounds(cocos2d::CCObject* sender);
	void updateUserProfileButton();

    void showGCQuestion();
    void willClose();
    /**
     @brief Runs when the "More Games" button is pressed in the main menu
     */
    void onMoreGames(cocos2d::CCObject* sender);
	void endGame();
	void syncPlatformAchievements(float dt);
	void tryShowAd(float dt);
	virtual void keyBackClicked();
	virtual void keyDown(cocos2d::enumKeyCodes key);
	void showPirateMessage();
	virtual void googlePlaySignedIn();
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked);

	// FLAlertLayerProtocol vtable at 0x118, GooglePlayDelegate vtable at 0x11c (2.011, size 0x130)
	cocos2d::CCSprite* m_platformSpr = NULL; // 0x120 (zeroed by the inlined ctor in scene(bool))
	cocos2d::CCSprite* m_viewProfileInfo = NULL; // 0x124, "GJ_viewProfileTxt_001.png" hint
	cocos2d::CCLabelBMFont* m_profileLabel = NULL; // 0x128, account user name
	CCMenuItemSpriteExtra* m_profileButton = NULL; // 0x12c
};

#endif