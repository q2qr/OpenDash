#ifndef _SECRET_LAYER_H_
#define _SECRET_LAYER_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "RT_COCOS/CCTextInputNode.h"

class CCMenuItemSpriteExtra;

// 2.011: the vault (new in 2.0). size 0x144; TextInputDelegate at 0x118, FLAlertLayerProtocol at 0x11c
class SecretLayer : public cocos2d::CCLayer, public TextInputDelegate, public FLAlertLayerProtocol {
public:
	SecretLayer();
	virtual ~SecretLayer();
	static cocos2d::CCScene* scene();
	static SecretLayer* create();
	virtual bool init();

	virtual void keyBackClicked();
	// declared in this order to match the primary vtable (0x228, 0x22c, 0x230, 0x234)
	virtual void textInputOpened(CCTextInputNode* input);
	virtual void textInputClosed(CCTextInputNode* input);
	virtual void textChanged(CCTextInputNode* input);
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked);

	void onBack(cocos2d::CCObject* sender);
	void onSubmit(cocos2d::CCObject* sender);
	void updateSearchLabel(const char* text);
	void updateMessageLabel(std::string message);
	void selectAThread();
	cocos2d::CCNode* nodeWithTag(int tag);
	std::string getThreadMessage();
	std::string getBasicMessage();
	std::string getMessage();
	void playCoinEffect();

	int m_basicMessageIdx; // 0x120, -1 until the first basic message picks a random start
	int m_threadID; // 0x124, 0 = no conversation thread running
	int m_threadStep; // 0x128
	int m_basicMessageCount; // 0x12c, basic messages since the last thread message
	int m_codeStep; // 0x130, progress through the number sequence (geometry.ach.secret16)
	CCTextInputNode* m_textInput; // 0x134
	cocos2d::CCLabelBMFont* m_messageLabel; // 0x138
	CCMenuItemSpriteExtra* m_submitButton; // 0x13c
	cocos2d::CCDictionary* m_threads; // 0x140, retained: thread IDs still available (a CCNode tagged with each)
};

#endif
