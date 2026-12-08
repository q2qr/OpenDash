#ifndef _ACCOUNT_LAYER_H_
#define _ACCOUNT_LAYER_H_

#include "cocos2d.h"
#include "GJDropDownLayer.h"
#include "GJAccountManager.h"
#include "FLAlertLayer.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"

class TextArea;
class LoadingCircle;

class AccountLayer : public GJDropDownLayer, public GJAccountDelegate, public GJAccountBackupDelegate, public GJAccountSyncDelegate, public FLAlertLayerProtocol {
public:
	AccountLayer();
	virtual ~AccountLayer();
	static AccountLayer* create();

	virtual void customSetup();
	virtual void layerHidden();

	virtual void backupAccountFinished();
	virtual void backupAccountFailed(BackupAccountError error);
	virtual void syncAccountFinished();
	virtual void syncAccountFailed(BackupAccountError error);
	virtual void accountStatusChanged();
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool btn2);

	void createToggleButton(std::string text, cocos2d::SEL_MenuHandler selector, bool toggled, cocos2d::CCMenu* menu, cocos2d::CCPoint position);
	void updatePage();
	void toggleUI(bool enabled);
	void showLoadingUI();
	void hideLoadingUI();
	void doSync();
	void doBackup();
	void exitLayer();

	void onLogin(cocos2d::CCObject* sender);
	void onRegister(cocos2d::CCObject* sender);
	void onBackup(cocos2d::CCObject* sender);
	void onSync(cocos2d::CCObject* sender);
	void onHelp(cocos2d::CCObject* sender);
	void onMore(cocos2d::CCObject* sender);

	cocos2d::CCLabelBMFont* m_statusLabel; // 0x1cc
	TextArea* m_infoText; // 0x1d0
	CCMenuItemSpriteExtra* m_loginButton; // 0x1d4
	CCMenuItemSpriteExtra* m_registerButton; // 0x1d8
	CCMenuItemSpriteExtra* m_backupButton; // 0x1dc ("Save")
	CCMenuItemSpriteExtra* m_syncButton; // 0x1e0 ("Load")
	CCMenuItemSpriteExtra* m_helpButton; // 0x1e4
	CCMenuItemSpriteExtra* m_moreButton; // 0x1e8
	LoadingCircle* m_loadingCircle; // 0x1ec
	int m_exitAction; // 0x1f0, onMore sets 1: layerHidden then opens AccountHelpLayer
};

#endif
