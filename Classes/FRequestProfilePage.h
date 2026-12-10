#ifndef _F_REQUEST_PROFILE_PAGE_H_
#define _F_REQUEST_PROFILE_PAGE_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "GameLevelManager.h"
#include "UploadActionDelegate.h"
#include "UploadActionPopup.h"
#include "FriendRequestDelegate.h"

class GJCommentListLayer;
class LoadingCircle;

// size 0x218 (2.011); bases in vtable order
class FRequestProfilePage : public FLAlertLayer, public FLAlertLayerProtocol, public UploadActionDelegate, public UploadPopupDelegate, public FriendRequestDelegate {
public:
	FRequestProfilePage();
	virtual ~FRequestProfilePage();
	static FRequestProfilePage* create(bool sent);
	bool init(bool sent);

	virtual void registerWithTouchDispatcher();
	virtual void keyBackClicked();
	// primary vtable order 0x2b4..0x2d0
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked);
	virtual void onClosePopup(UploadActionPopup* popup);
	virtual void uploadActionFinished(int id, int type);
	virtual void uploadActionFailed(int id, int type);
	virtual void loadFRequestsFinished(cocos2d::CCArray* requests, char const* key);
	virtual void loadFRequestsFailed(char const* key, GJErrorCode error);
	virtual void setupPageInfo(std::string pageInfo, char const* key);
	virtual void forceReloadRequests(bool sent);

	void deleteSelected();
	bool isCorrect(char const* key);
	void loadPage(int page);
	void onClose(cocos2d::CCObject* sender);
	void onDeleteSelected(cocos2d::CCObject* sender);
	void onNextPage(cocos2d::CCObject* sender);
	void onPrevPage(cocos2d::CCObject* sender);
	void onSentRequests(cocos2d::CCObject* sender);
	void onToggleAllObjects(cocos2d::CCObject* sender);
	void onUpdate(cocos2d::CCObject* sender);
	void setupCommentsBrowser(cocos2d::CCArray* items);
	void untoggleAll();
	void updateLevelsLabel();
	void updatePageArrows();

	bool m_sent; // 0x1d8
	std::string m_key; // 0x1dc
	cocos2d::CCLabelBMFont* m_pageLabel; // 0x1e0
	cocos2d::CCLabelBMFont* m_errorLabel; // 0x1e4
	GJCommentListLayer* m_listLayer; // 0x1e8
	LoadingCircle* m_loadingCircle; // 0x1ec, retained
	UploadActionPopup* m_uploadPopup; // 0x1f0
	cocos2d::CCObject* m_unk1f4; // 0x1f4, TODO: only cleared by the ctor
	CCMenuItemSpriteExtra* m_nextBtn; // 0x1f8
	CCMenuItemSpriteExtra* m_prevBtn; // 0x1fc
	CCMenuItemSpriteExtra* m_updateBtn; // 0x200
	int m_itemCount; // 0x204
	int m_pageStartIdx; // 0x208
	int m_pageEndIdx; // 0x20c
	int m_page; // 0x210
	bool m_allToggled; // 0x214
};

#endif
