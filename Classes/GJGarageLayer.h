#ifndef __GJ_GARAGE_LAYER_H__
#define __GJ_GARAGE_LAYER_H__

#include "cocos2d.h"
#include "PlayerObject.h"
#include "GameManager.h"
#include "FLAlertLayer.h"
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

	virtual void textInputOpened(CCTextInputNode* input);
	virtual void textInputClosed(CCTextInputNode* input);
	virtual void textChanged(CCTextInputNode* input);
	virtual void updateRate();
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked);

	void setupPlayerSelect();
	void setupColorSelect();
	void updatePlayerColors();
	void updatePlayerName(char const* name);

	void onBack(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onPlayerIcon(cocos2d::CCNode* sender);
	void onPlayerColor1(cocos2d::CCNode* sender);
	void onPlayerColor2(cocos2d::CCNode* sender);

	bool checkIcon(int id);
	bool checkColor(int col, bool first);
	void showUnlockPopup(int id, UnlockType type);
	std::string descriptionForUnlock(int id, UnlockType type);
	std::string achievementForUnlock(int id, UnlockType type);

	// 1.3 members (offsets are the 1.3 binary's, on the cocos2d-x 2.0.1 base)
	PlayerObject* m_playerObject; // 0x148
	cocos2d::CCSprite* m_iconSelect; // 0x14c
	cocos2d::CCSprite* m_colorSelect1; // 0x150
	cocos2d::CCSprite* m_colorSelect2; // 0x154
	cocos2d::CCSprite* m_rateSprite; // 0x158 (locked icon 13, unlocked by rating the game)
	float m_barHeight; // 0x15c
	float m_barTop; // 0x160
};

#endif
