#ifndef _G_J_WRITE_MESSAGE_POPUP_H_
#define _G_J_WRITE_MESSAGE_POPUP_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "GameLevelManager.h"
#include "RT_COCOS/CCTextInputNode.h"
#include "UploadMessageDelegate.h"
#include "UploadActionPopup.h"

class TextArea;

// size 0x20c (2.011); bases in vtable order
class GJWriteMessagePopup : public FLAlertLayer, public TextInputDelegate, public UploadMessageDelegate, public UploadPopupDelegate, public FLAlertLayerProtocol {
public:
	GJWriteMessagePopup();
	virtual ~GJWriteMessagePopup();
	static GJWriteMessagePopup* create(int accountID, int replyID);
	bool init(int accountID, int replyID);

	virtual void registerWithTouchDispatcher();
	virtual void keyBackClicked();
	// primary vtable order 0x2b4..0x2d4
	virtual void textInputOpened(CCTextInputNode* input);
	virtual void textInputClosed(CCTextInputNode* input);
	virtual void textChanged(CCTextInputNode* input);
	virtual void uploadMessageFinished(int accountID);
	virtual void uploadMessageFailed(int accountID);
	virtual void onClosePopup(UploadActionPopup* popup);
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked);
	virtual void textInputShouldOffset(CCTextInputNode* input, float offset);
	virtual void textInputReturn(CCTextInputNode* input);

	void closeMessagePopup(bool sent);
	void onClearBody(cocos2d::CCObject* sender);
	void onClose(cocos2d::CCObject* sender);
	void onSend(cocos2d::CCObject* sender);
	void updateBody(std::string text);
	void updateCharCountLabel(int field);
	void updateSubject(std::string text);
	void updateText(std::string text, int field);

	// TODO: nothing in the class touches 0x1d8..0x1db
	int m_accountID; // 0x1dc, recipient
	int m_replyID; // 0x1e0, messageID replied to (0 = new message)
	TextArea* m_bodyArea; // 0x1e4
	TextArea* m_subjectArea; // 0x1e8
	CCTextInputNode* m_bodyInput; // 0x1ec, tag 1
	CCTextInputNode* m_subjectInput; // 0x1f0, tag 0
	std::string m_body; // 0x1f4
	std::string m_subject; // 0x1f8
	cocos2d::CCLabelBMFont* m_bodyCountLabel; // 0x1fc, characters left
	cocos2d::CCLabelBMFont* m_subjectCountLabel; // 0x200, characters left
	UploadActionPopup* m_uploadPopup; // 0x204
	bool m_sent; // 0x208, set by uploadMessageFinished
};

#endif
