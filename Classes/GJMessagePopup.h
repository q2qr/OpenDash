#ifndef _GJ_MESSAGE_POPUP_H_
#define _GJ_MESSAGE_POPUP_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "UploadActionDelegate.h"
#include "UploadActionPopup.h"
#include "DownloadMessageDelegate.h"

class GJUserMessage;
class CCMenuItemSpriteExtra;
class LoadingCircle;

// size 0x1f0 (2.011); bases in vtable order
class GJMessagePopup : public FLAlertLayer, public UploadActionDelegate, public UploadPopupDelegate, public FLAlertLayerProtocol, public DownloadMessageDelegate {
public:
	GJMessagePopup();
	virtual ~GJMessagePopup();
	static GJMessagePopup* create(GJUserMessage* message);
	bool init(GJUserMessage* message);

	virtual void keyBackClicked();
	// primary vtable order 0x2b4..0x2c8
	virtual void downloadMessageFinished(GJUserMessage* message);
	virtual void downloadMessageFailed(int messageID);
	virtual void uploadActionFinished(int id, int type);
	virtual void uploadActionFailed(int id, int type);
	virtual void onClosePopup(UploadActionPopup* popup);
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked);

	void blockUser();
	void loadFromGJMessage(GJUserMessage* message);
	void onBlock(cocos2d::CCObject* sender);
	void onClose(cocos2d::CCObject* sender);
	void onRemove(cocos2d::CCObject* sender);
	void onReply(cocos2d::CCObject* sender);

	bool m_actionDone; // 0x1d8, set by uploadActionFinished: onClosePopup then closes this popup too
	cocos2d::CCLabelBMFont* m_errorLabel; // 0x1dc
	GJUserMessage* m_message; // 0x1e0, retained
	LoadingCircle* m_loadingCircle; // 0x1e4
	CCMenuItemSpriteExtra* m_closeBtn; // 0x1e8
	UploadActionPopup* m_uploadPopup; // 0x1ec
};

#endif
