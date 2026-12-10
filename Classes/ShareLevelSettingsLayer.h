#ifndef _SHARE_LEVEL_SETTINGS_LAYER_H_
#define _SHARE_LEVEL_SETTINGS_LAYER_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "NumberInputLayer.h"

class GJGameLevel;
class CCMenuItemToggler;
class CCMenuItemSpriteExtra;

// 2.011: size 0x1e0 (operator new in ShareLevelSettingsLayer::create @0x2f3c50). vptr: NumberInputDelegate 0x1c8
class ShareLevelSettingsLayer : public FLAlertLayer, public NumberInputDelegate {
public:
	virtual ~ShareLevelSettingsLayer();
	static ShareLevelSettingsLayer* create(GJGameLevel* level);
	bool init(GJGameLevel* level);

	virtual void keyBackClicked();
	virtual void numberInputClosed(NumberInputLayer* layer);

	void onClose(cocos2d::CCObject* sender);
	void onCopyable(cocos2d::CCObject* sender);
	void onPassword(cocos2d::CCObject* sender);
	void onEditPassword(cocos2d::CCObject* sender);
	void updateSettingsState();

	cocos2d::CCLabelBMFont* m_passwordLabel; // 0x1cc
	GJGameLevel* m_level; // 0x1d0 (not retained)
	CCMenuItemToggler* m_passwordToggler; // 0x1d4
	cocos2d::CCLabelBMFont* m_passwordTitle; // 0x1d8
	CCMenuItemSpriteExtra* m_editPasswordBtn; // 0x1dc
};

#endif
