#ifndef __GJ_GARAGE_LAYER_H__
#define __GJ_GARAGE_LAYER_H__

#include "cocos2d.h"
#include "SimplePlayer.h"
#include "GameManager.h"
#include "FLAlertLayer.h"
#include "RT_COCOS/CCMenuItemToggler.h"
#include "RT_COCOS/CCTextInputNode.h"

class GJGarageLayer : public cocos2d::CCLayer, public TextInputDelegate, public FLAlertLayerProtocol, public GameRateDelegate
{
public:
	GJGarageLayer();
	virtual ~GJGarageLayer();
    static cocos2d::CCScene* scene();
	NODE_FUNC(GJGarageLayer);
    virtual bool init();

	virtual void keyBackClicked();
	// declaration order = binary primary vtable order (0x210..0x220)
	virtual void textInputOpened(CCTextInputNode* input);
	virtual void textInputClosed(CCTextInputNode* input);
	virtual void textChanged(CCTextInputNode* input);
	virtual void updateRate();
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked);

	void setupIconSelect();
	void setupColorSelect();

	void updatePlayerColors();
	void updatePlayerName(char const* name);
    
	void onBack(cocos2d::CCObject* sender);
	void onSelectTab(cocos2d::CCObject* sender);
	void onInfo(cocos2d::CCObject* sender);
	
	void onPlayerIcon(cocos2d::CCObject* sender);
	void onShipIcon(cocos2d::CCObject* sender);
	void onBallIcon(cocos2d::CCObject* sender);
	void onBirdIcon(cocos2d::CCObject* sender);
	void onSpecialIcon(cocos2d::CCObject* sender);
	void onPlayerColor1(cocos2d::CCObject* sender);
	void onPlayerColor2(cocos2d::CCObject* sender);

	bool checkIcon(int id);
	bool checkShip(int id);
	bool checkBall(int id);
	bool checkBird(int id);
	bool checkSpecial(int id);
	bool checkColor(int col, bool first);

	void showUnlockPopup(int id, UnlockType type);
	std::string descriptionForUnlock(int id, UnlockType type);
	std::string achievementForUnlock(int id, UnlockType type);
	std::string getLockFrame(int id, UnlockType type);

	void playRainbowEffect();
	void playShadowEffect();

	void selectPage(IconType type);

	SimplePlayer* m_playerObject; // 0x118
	int unk_0x11c; // 0x11c
	cocos2d::CCSprite* m_colorSelect1; // 0x120
	cocos2d::CCSprite* m_colorSelect2; // 0x124
	int unk_0x128; // 0x128
	cocos2d::CCSprite* m_likeSprite; // 0x12c (colour 13 of the second colour row, unlocked by liking on facebook)
	cocos2d::CCArray* m_pages; // 0x130
	float m_barHeight; // 0x134
	float m_barTop; // 0x138

	CCMenuItemToggler* m_cubeTab; // 0x13c
	CCMenuItemToggler* m_shipTab; // 0x140
	CCMenuItemToggler* m_ballTab; // 0x144
	CCMenuItemToggler* m_birdTab; // 0x148
	CCMenuItemToggler* m_specialTab; // 0x14c

	CC_SYNTHESIZE(cocos2d::CCSprite*, m_rateSprite, RateSprite); // 0x150
	CC_SYNTHESIZE_READONLY(bool, m_doSelect, DoSelect); // 0x154
};
#endif