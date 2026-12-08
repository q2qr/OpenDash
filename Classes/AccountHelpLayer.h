#ifndef _ACCOUNT_HELP_LAYER_H_
#define _ACCOUNT_HELP_LAYER_H_

#include "cocos2d.h"
#include "GJDropDownLayer.h"
#include "GJAccountManager.h"
#include "FLAlertLayer.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"

class TextArea;

class AccountHelpLayer : public GJDropDownLayer, public GJAccountDelegate, public FLAlertLayerProtocol {
public:
	AccountHelpLayer();
	virtual ~AccountHelpLayer();
	static AccountHelpLayer* create();

	virtual void customSetup();
	virtual void layerHidden();

	virtual void accountStatusChanged();
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool btn2);

	void updatePage();
	void verifyUnlink();
	void doUnlink();
	void exitLayer();

	void onReLogin(cocos2d::CCObject* sender);
	void onAccountManagement(cocos2d::CCObject* sender);
	void onUnlink(cocos2d::CCObject* sender);

	cocos2d::CCLabelBMFont* m_statusLabel; // 0x1c4
	TextArea* m_infoText; // 0x1c8
	CCMenuItemSpriteExtra* m_reLoginButton; // 0x1cc
	CCMenuItemSpriteExtra* m_unlinkButton; // 0x1d0
	bool m_setupDone; // 0x1d4, set at the end of customSetup; layerHidden reopens AccountLayer only then
};

#endif
