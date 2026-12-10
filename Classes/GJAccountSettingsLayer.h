#ifndef _G_J_ACCOUNT_SETTINGS_LAYER_H_
#define _G_J_ACCOUNT_SETTINGS_LAYER_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "GameLevelManager.h"
#include "RT_COCOS/CCTextInputNode.h"

class CCMenuItemToggler;

// size 0x1e8 (2.011); bases in vtable order
class GJAccountSettingsLayer : public FLAlertLayer, public TextInputDelegate {
public:
	GJAccountSettingsLayer();
	virtual ~GJAccountSettingsLayer();
	static GJAccountSettingsLayer* create(int accountID);
	bool init(int accountID);

	virtual void keyBackClicked();
	// primary vtable order 0x2b4..0x2b8
	virtual void textInputShouldOffset(CCTextInputNode* input, float offset);
	virtual void textInputReturn(CCTextInputNode* input);

	CCMenuItemToggler* createToggleButton(std::string text, cocos2d::SEL_MenuHandler selector, bool toggled, cocos2d::CCMenu* menu, cocos2d::CCPoint position, float maxWidth, float maxScale);
	void onClose(cocos2d::CCObject* sender);
	void onFriendRequests(cocos2d::CCObject* sender);
	void onMessageSetting(cocos2d::CCObject* sender);
	void onUpdate(cocos2d::CCObject* sender);
	void updateScoreValues();

	int m_accountID; // 0x1cc
	int m_messageSetting; // 0x1d0, tag of the selected message toggler (0 all, 1 friends, 2 none)
	int m_friendRequestSetting; // 0x1d4, tag of the selected friend request toggler (0 all, 1 none)
	std::string m_youtube; // 0x1d8
	CCTextInputNode* m_youtubeInput; // 0x1dc
	cocos2d::CCArray* m_messageToggles; // 0x1e0, retained
	cocos2d::CCArray* m_friendRequestToggles; // 0x1e4, retained
};

#endif
