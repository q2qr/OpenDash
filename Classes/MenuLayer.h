#ifndef __GeometryDash__MenuLayer__
#define __GeometryDash__MenuLayer__

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "GooglePlayManager.h"

class MenuLayer: public cocos2d::CCLayer, public FLAlertLayerProtocol {
public:
    static cocos2d::CCScene* scene();
	NODE_FUNC(MenuLayer);
	virtual ~MenuLayer();
    bool init();

    void onPlay(cocos2d::CCObject* sender);
    void onGarage(cocos2d::CCObject* sender);
    void onCreator(cocos2d::CCObject* sender);
    void onOptions(cocos2d::CCObject* sender);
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
	void showPirateMessage();
	virtual void googlePlaySignedIn();
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked);

	// FLAlertLayerProtocol vtable at 0x10c
	// TODO(GooglePlayDelegate): MenuLayer also inherits GooglePlayDelegate (vtable at 0x110) in the binary, but that
	// class isn't defined in the repo yet. This pointer stands in for it and is passed to GooglePlayManager.
	GooglePlayDelegate* m_gpDelegate = NULL; // 0x110
	cocos2d::CCSprite* m_platformSpr = NULL; // 0x114 (zeroed by the inlined ctor in scene(), 0x197466)
};

#endif