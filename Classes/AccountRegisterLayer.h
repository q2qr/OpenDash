#ifndef _ACCOUNT_REGISTER_LAYER_H_
#define _ACCOUNT_REGISTER_LAYER_H_

#include "cocos2d.h"
#include "cocos-ext.h"
#include "FLAlertLayer.h"
#include "GJAccountManager.h"
#include "RT_COCOS/CCTextInputNode.h"

class LoadingCircle;

class AccountRegisterLayer : public FLAlertLayer, public TextInputDelegate, public GJAccountRegisterDelegate, public FLAlertLayerProtocol {
public:
	AccountRegisterLayer();
	virtual ~AccountRegisterLayer();
	static AccountRegisterLayer* create();
	virtual bool init();

	virtual void registerWithTouchDispatcher();
	virtual void keyBackClicked();

	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool btn2);
	virtual void textInputOpened(CCTextInputNode* input);
	virtual void textInputClosed(CCTextInputNode* input);
	virtual void textChanged(CCTextInputNode* input);
	virtual void textInputShouldOffset(CCTextInputNode* input, float offset);
	virtual void textInputReturn(CCTextInputNode* input);
	virtual bool allowTextInput(CCTextInputNode* input);
	virtual void registerAccountFinished();
	virtual void registerAccountFailed(AccountError error);

	cocos2d::extension::CCScale9Sprite* createTextBackground(cocos2d::CCPoint position, cocos2d::CCSize size);
	cocos2d::CCLabelBMFont* createTextLabel(cocos2d::CCPoint position, std::string text, cocos2d::CCSize size);
	CCTextInputNode* createTextInput(cocos2d::CCPoint position, cocos2d::CCSize size, std::string placeholder, int tag);

	void updateLabel(AccountError error);
	void resetLabel(int tag);
	void resetLabels();
	void disableNodes();
	void toggleUI(bool enabled);
	void showLoadingUI();
	void hideLoadingUI();

	bool validEmail(std::string email);
	bool validUser(std::string userName);
	bool validPassword(std::string password);

	void onClose(cocos2d::CCObject* sender);
	void onSubmit(cocos2d::CCObject* sender);

	CCTextInputNode* m_usernameInput; // 0x1c8
	CCTextInputNode* m_passwordInput; // 0x1cc
	CCTextInputNode* m_confirmPasswordInput; // 0x1d0
	CCTextInputNode* m_emailInput; // 0x1d4
	CCTextInputNode* m_verifyEmailInput; // 0x1d8
	cocos2d::CCLabelBMFont* m_usernameLabel; // 0x1dc
	cocos2d::CCLabelBMFont* m_passwordLabel; // 0x1e0
	cocos2d::CCLabelBMFont* m_confirmPasswordLabel; // 0x1e4
	cocos2d::CCLabelBMFont* m_emailLabel; // 0x1e8
	cocos2d::CCLabelBMFont* m_verifyEmailLabel; // 0x1ec
	LoadingCircle* m_loadingCircle; // 0x1f0
	bool m_blockTextInput; // 0x1f4, only ever cleared in 1.93
};

#endif
