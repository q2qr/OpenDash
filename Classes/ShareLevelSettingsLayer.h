#ifndef _SHARE_LEVEL_SETTINGS_LAYER_H_
#define _SHARE_LEVEL_SETTINGS_LAYER_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "NumberInputLayer.h"

class GJGameLevel;
class CCMenuItemToggler;
class CCMenuItemSpriteExtra;

// size 0x1bc
class ShareLevelSettingsLayer : public FLAlertLayer, public NumberInputDelegate {
public:
	static ShareLevelSettingsLayer* create(GJGameLevel* level);
	bool init(GJGameLevel* level);

	virtual void keyBackClicked();
	virtual void numberInputClosed(NumberInputLayer* layer);

	void onClose(cocos2d::CCObject* sender);
	// The binary's onCopyable/onPassword/onEditPassword take no arguments but are used as menu
	// selectors; the unused sender parameter keeps the call ABI-correct for MSVC x86 thiscall.
	void onCopyable(cocos2d::CCObject* sender = nullptr);
	void onPassword(cocos2d::CCObject* sender = nullptr);
	void onEditPassword(cocos2d::CCObject* sender = nullptr);
	void updateSettingsState();

	cocos2d::CCLabelBMFont* m_passwordLabel; // 0x1a8
	GJGameLevel* m_level; // 0x1ac (not retained)
	CCMenuItemToggler* m_passwordToggler; // 0x1b0
	cocos2d::CCLabelBMFont* m_passwordTitle; // 0x1b4
	CCMenuItemSpriteExtra* m_editPasswordBtn; // 0x1b8
};

#endif
