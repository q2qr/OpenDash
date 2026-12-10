#ifndef __GJ_GARAGE_LAYER_H__
#define __GJ_GARAGE_LAYER_H__

#include "cocos2d.h"
#include "SimplePlayer.h"
#include "GameManager.h"
#include "FLAlertLayer.h"
#include "RT_COCOS/CCMenuItemToggler.h"
#include "RT_COCOS/CCTextInputNode.h"
#include "ListButtonBar.h"

// size 0x178
class GJGarageLayer : public cocos2d::CCLayer, public TextInputDelegate, public FLAlertLayerProtocol, public GameRateDelegate, public ListButtonBarDelegate
{
public:
	GJGarageLayer();
	virtual ~GJGarageLayer();
    static cocos2d::CCScene* scene();
	NODE_FUNC(GJGarageLayer);
    virtual bool init();

	virtual void keyBackClicked();
	// declaration order = binary primary vtable order (0x228..0x23c)
	virtual void textInputOpened(CCTextInputNode* input);
	virtual void textInputClosed(CCTextInputNode* input);
	virtual void textChanged(CCTextInputNode* input);
	virtual void listButtonBarSwitchedPage(ListButtonBar* bar, int page);
	virtual void updateRate();
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked);

	void setupIconSelect();
	void setupColorSelect();
	void updateColorSelect(cocos2d::CCNode* node, bool first);
	void updatePlayerSelect(cocos2d::CCNode* node);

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
	void onDartIcon(cocos2d::CCObject* sender);
	void onRobotIcon(cocos2d::CCObject* sender);
	void toggleGlow();
	void onPlayerColor1(cocos2d::CCObject* sender);
	void onPlayerColor2(cocos2d::CCObject* sender);

	bool checkIcon(int id);
	bool checkShip(int id);
	bool checkBall(int id);
	bool checkBird(int id);
	bool checkSpecial(int id);
	bool checkDart(int id);
	bool checkRobot(int id);
	bool checkColor(int col, bool first);

	void showUnlockPopup(int id, UnlockType type);
	std::string descriptionForUnlock(int id, UnlockType type);
	std::string achievementForUnlock(int id, UnlockType type);
	std::string getLockFrame(int id, UnlockType type);

	void playRainbowEffect();
	void playShadowEffect();

	void selectPage(IconType type);

	// TextInputDelegate 0x118, FLAlertLayerProtocol 0x11c, GameRateDelegate 0x120, ListButtonBarDelegate 0x124
	CCTextInputNode* m_nameInput; // 0x128
	SimplePlayer* m_playerObject; // 0x12c
	cocos2d::CCNode* m_playerSelect; // 0x130 (only read by updatePlayerSelect, never assigned)
	cocos2d::CCNode* m_playerSelectedItem; // 0x134
	cocos2d::CCSprite* m_colorSelect1; // 0x138
	cocos2d::CCSprite* m_colorSelect2; // 0x13c
	cocos2d::CCNode* m_selectedColor1; // 0x140
	cocos2d::CCNode* m_selectedColor2; // 0x144
	int unk_0x148; // 0x148
	cocos2d::CCSprite* m_likeSprite; // 0x14c (1.93: never assigned, setupColorSelect no longer sets it)
	cocos2d::CCArray* m_pages; // 0x150
	float m_barHeight; // 0x154
	float m_barTop; // 0x158

	CCMenuItemToggler* m_cubeTab; // 0x15c
	CCMenuItemToggler* m_shipTab; // 0x160
	CCMenuItemToggler* m_ballTab; // 0x164
	CCMenuItemToggler* m_birdTab; // 0x168
	CCMenuItemToggler* m_dartTab; // 0x16c (2.011)
	CCMenuItemToggler* m_robotTab; // 0x170 (2.011)
	CCMenuItemToggler* m_specialTab; // 0x174

	CC_SYNTHESIZE(cocos2d::CCSprite*, m_rateSprite, RateSprite); // 0x178
	CC_SYNTHESIZE_READONLY(bool, m_doSelect, DoSelect); // 0x17c

};
#endif