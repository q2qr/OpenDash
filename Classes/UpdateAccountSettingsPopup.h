#ifndef _UPDATE_ACCOUNT_SETTINGS_POPUP_H_
#define _UPDATE_ACCOUNT_SETTINGS_POPUP_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "GJAccountManager.h"

class GJAccountSettingsLayer;
class TextArea;
class LoadingCircle;
class CCMenuItemSpriteExtra;

// size 0x1e0 (2.011); bases in vtable order
class UpdateAccountSettingsPopup : public FLAlertLayer, public GJAccountSettingsDelegate {
public:
	UpdateAccountSettingsPopup();
	virtual ~UpdateAccountSettingsPopup();
	static UpdateAccountSettingsPopup* create(GJAccountSettingsLayer* layer, int messageSetting, int friendRequestSetting, std::string youtube);
	bool init(GJAccountSettingsLayer* layer, int messageSetting, int friendRequestSetting, std::string youtube);

	virtual void keyBackClicked();
	// primary vtable order 0x2b4..0x2b8
	virtual void updateSettingsFinished();
	virtual void updateSettingsFailed();

	void onClose(cocos2d::CCObject* sender);

	bool m_updated; // 0x1cc, set by updateSettingsFinished
	GJAccountSettingsLayer* m_settingsLayer; // 0x1d0
	TextArea* m_textArea; // 0x1d4
	LoadingCircle* m_loadingCircle; // 0x1d8
	CCMenuItemSpriteExtra* m_closeBtn; // 0x1dc
};

#endif
