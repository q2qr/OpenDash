#ifndef _MESSAGES_PROFILE_PAGE_H_
#define _MESSAGES_PROFILE_PAGE_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "GameLevelManager.h"
#include "UploadActionDelegate.h"
#include "UploadActionPopup.h"
#include "MessageListDelegate.h"

class GJCommentListLayer;
class CCMenuItemSpriteExtra;
class CCMenuItemToggler;
class LoadingCircle;

// size 0x21c (2.011); bases in vtable order
class MessagesProfilePage : public FLAlertLayer, public FLAlertLayerProtocol, public UploadActionDelegate, public UploadPopupDelegate, public MessageListDelegate {
public:
	MessagesProfilePage();
	virtual ~MessagesProfilePage();
	static MessagesProfilePage* create(bool sent);
	bool init(bool sent);

	virtual void registerWithTouchDispatcher();
	virtual void keyBackClicked();
	// primary vtable order 0x2b4..0x2d0
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked);
	virtual void onClosePopup(UploadActionPopup* popup);
	virtual void uploadActionFinished(int id, int type);
	virtual void uploadActionFailed(int id, int type);
	virtual void loadMessagesFinished(cocos2d::CCArray* messages, char const* key);
	virtual void loadMessagesFailed(char const* key, GJErrorCode error);
	virtual void forceReloadMessages(bool sent);
	virtual void setupPageInfo(std::string pageInfo, char const* key);

	void deleteSelected();
	bool isCorrect(char const* key);
	void loadPage(int page);
	void onClose(cocos2d::CCObject* sender);
	void onDeleteSelected(cocos2d::CCObject* sender);
	void onNextPage(cocos2d::CCObject* sender);
	void onPrevPage(cocos2d::CCObject* sender);
	void onSentMessages(cocos2d::CCObject* sender);
	void onToggleAllObjects(cocos2d::CCObject* sender);
	void onUpdate(cocos2d::CCObject* sender);
	void setupCommentsBrowser(cocos2d::CCArray* items);
	void untoggleAll();
	void updateLevelsLabel();
	void updatePageArrows();

	bool m_sent; // 0x1d8
	std::string m_key; // 0x1dc, GameLevelManager::getMessagesKey of the shown page
	cocos2d::CCLabelBMFont* m_pageLabel; // 0x1e0, set by updateLevelsLabel
	cocos2d::CCLabelBMFont* m_errorLabel; // 0x1e4
	GJCommentListLayer* m_listLayer; // 0x1e8
	LoadingCircle* m_loadingCircle; // 0x1ec, retained
	UploadActionPopup* m_uploadPopup; // 0x1f0
	cocos2d::CCObject* m_unk1f4; // 0x1f4, TODO: only cleared by the ctor, type unknown
	CCMenuItemSpriteExtra* m_nextBtn; // 0x1f8
	CCMenuItemSpriteExtra* m_prevBtn; // 0x1fc
	CCMenuItemSpriteExtra* m_updateBtn; // 0x200
	CCMenuItemToggler* m_toggleAllBtn; // 0x204
	int m_itemCount; // 0x208, page info: total
	int m_pageStartIdx; // 0x20c, page info: offset
	int m_pageEndIdx; // 0x210, page info: page size
	int m_page; // 0x214
	bool m_allToggled; // 0x218
};

#endif
