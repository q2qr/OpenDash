#ifndef _ACCOUNT_LOGIN_LAYER_H_
#define _ACCOUNT_LOGIN_LAYER_H_

#include "cocos2d.h"
#include "cocos-ext.h"
#include "FLAlertLayer.h"
#include "GJAccountManager.h"
#include "RT_COCOS/CCTextInputNode.h"

class LoadingCircle;

class AccountLoginLayer : public FLAlertLayer, public TextInputDelegate, public GJAccountLoginDelegate, public FLAlertLayerProtocol {
public:
	AccountLoginLayer();
	virtual ~AccountLoginLayer();
	static AccountLoginLayer* create(std::string userName);
	bool init(std::string userName);

	virtual void registerWithTouchDispatcher();
	virtual void keyBackClicked();

	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool btn2);
	virtual void textInputOpened(CCTextInputNode* input);
	virtual void textInputClosed(CCTextInputNode* input);
	virtual void textChanged(CCTextInputNode* input);
	virtual void loginAccountFinished(int accountID, int userID);
	virtual void loginAccountFailed(AccountError error);

	cocos2d::extension::CCScale9Sprite* createTextBackground(cocos2d::CCPoint position, char const* text, cocos2d::CCSize size);
	cocos2d::CCLabelBMFont* createTextLabel(cocos2d::CCPoint position, char const* text, cocos2d::CCSize size);
	CCTextInputNode* createTextInput(cocos2d::CCPoint position, cocos2d::CCSize size, char const* placeholder, int tag);

	void updateLabel(AccountError error);
	void resetLabel(int tag);
	void resetLabels();
	void disableNodes();
	void toggleUI(bool enabled);
	void showLoadingUI();
	void hideLoadingUI();

	void onClose(cocos2d::CCObject* sender);
	void onSubmit(cocos2d::CCObject* sender);

	CCTextInputNode* m_usernameInput; // 0x1c8
	CCTextInputNode* m_passwordInput; // 0x1cc
	cocos2d::CCLabelBMFont* m_usernameLabel; // 0x1d0
	cocos2d::CCLabelBMFont* m_passwordLabel; // 0x1d4
	LoadingCircle* m_loadingCircle; // 0x1d8
	std::string m_userName; // 0x1dc
	std::string m_password; // 0x1e0
};

#endif
