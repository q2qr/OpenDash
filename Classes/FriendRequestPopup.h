#ifndef _FRIEND_REQUEST_POPUP_H_
#define _FRIEND_REQUEST_POPUP_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "GameLevelManager.h"
#include "UploadActionDelegate.h"
#include "UploadActionPopup.h"

class GJFriendRequest;
class LoadingCircle;

// size 0x1e8 (2.011); bases in vtable order
class FriendRequestPopup : public FLAlertLayer, public UploadActionDelegate, public UploadPopupDelegate, public FLAlertLayerProtocol {
public:
	FriendRequestPopup();
	virtual ~FriendRequestPopup();
	static FriendRequestPopup* create(GJFriendRequest* request);
	bool init(GJFriendRequest* request);

	virtual void keyBackClicked();
	// primary vtable order 0x2b4..0x2c0
	virtual void uploadActionFinished(int id, int type);
	virtual void uploadActionFailed(int id, int type);
	virtual void onClosePopup(UploadActionPopup* popup);
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked);

	void blockUser();
	void loadFromGJFriendRequest(GJFriendRequest* request);
	void onAccept(cocos2d::CCObject* sender);
	void onBlock(cocos2d::CCObject* sender);
	void onClose(cocos2d::CCObject* sender);
	void onRemove(cocos2d::CCObject* sender);

	bool m_actionDone; // 0x1d4, set by uploadActionFinished; closes the popup with the upload popup
	GJFriendRequest* m_request; // 0x1d8, retained
	LoadingCircle* m_loadingCircle; // 0x1dc
	CCMenuItemSpriteExtra* m_closeBtn; // 0x1e0
	UploadActionPopup* m_uploadPopup; // 0x1e4
};

#endif
