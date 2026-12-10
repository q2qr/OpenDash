#ifndef _FRIENDS_PROFILE_PAGE_H_
#define _FRIENDS_PROFILE_PAGE_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "GameLevelManager.h"
#include "UploadActionDelegate.h"
#include "UploadActionPopup.h"
#include "UserListDelegate.h"

class GJCommentListLayer;
class LoadingCircle;

// size 0x1f8 (2.011); bases in vtable order
class FriendsProfilePage : public FLAlertLayer, public FLAlertLayerProtocol, public UploadActionDelegate, public UploadPopupDelegate, public UserListDelegate {
public:
	FriendsProfilePage();
	virtual ~FriendsProfilePage();
	static FriendsProfilePage* create(UserListType type);
	bool init(UserListType type);

	virtual void registerWithTouchDispatcher();
	virtual void keyBackClicked();
	// primary vtable order 0x2b4..0x2c0
	virtual void getUserListFinished(cocos2d::CCArray* users, UserListType type);
	virtual void getUserListFailed(UserListType type, GJErrorCode error);
	virtual void userListChanged(cocos2d::CCArray* users, UserListType type);
	virtual void forceReloadList(UserListType type);

	void onBlocked(cocos2d::CCObject* sender);
	void onClose(cocos2d::CCObject* sender);
	void onUpdate(cocos2d::CCObject* sender);
	void setupUsersBrowser(cocos2d::CCArray* users, UserListType type);

	UserListType m_type; // 0x1d8
	cocos2d::CCLabelBMFont* m_errorLabel; // 0x1dc
	cocos2d::CCLabelBMFont* m_countLabel; // 0x1e0, "Total friends: %i"
	GJCommentListLayer* m_listLayer; // 0x1e4
	LoadingCircle* m_loadingCircle; // 0x1e8, retained
	cocos2d::CCObject* m_unk1ec; // 0x1ec, TODO: only cleared by the ctor
	cocos2d::CCArray* m_users; // 0x1f0, retained
	CCMenuItemSpriteExtra* m_refreshBtn; // 0x1f4
};

#endif
