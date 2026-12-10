#ifndef _PROFILE_PAGE_H_
#define _PROFILE_PAGE_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "LevelCommentDelegate.h"
#include "CommentUploadDelegate.h"
#include "UserInfoDelegate.h"
#include "UploadActionDelegate.h"
#include "UploadActionPopup.h"
#include "LeaderboardManagerDelegate.h"

class GJUserScore;
class GJCommentListLayer;
class CCMenuItemSpriteExtra;
class LoadingCircle;

// size 0x230 (2.011); bases in vtable order
class ProfilePage : public FLAlertLayer, public FLAlertLayerProtocol, public LevelCommentDelegate, public CommentUploadDelegate,
	public UserInfoDelegate, public UploadActionDelegate, public UploadPopupDelegate, public LeaderboardManagerDelegate {
public:
	ProfilePage();
	virtual ~ProfilePage();
	static ProfilePage* create(int accountID, bool ownProfile);
	bool init(int accountID, bool ownProfile);

	virtual void registerWithTouchDispatcher();
	virtual void keyBackClicked();
	virtual void show();

	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked);
	virtual void updateUserScoreFinished();
	virtual void updateUserScoreFailed();
	virtual void getUserInfoFinished(GJUserScore* score);
	virtual void getUserInfoFailed(int accountID);
	virtual void userInfoChanged(GJUserScore* score);
	virtual void loadCommentsFinished(cocos2d::CCArray* comments, char const* key);
	virtual void loadCommentsFailed(char const* key);
	virtual void setupPageInfo(std::string pageInfo, char const* key);
	virtual void commentUploadFinished(int accountID);
	virtual void commentUploadFailed(int accountID);
	virtual void commentDeleteFailed(int accountID, int commentID);
	virtual void onClosePopup(UploadActionPopup* popup);
	virtual void uploadActionFinished(int id, int type);
	virtual void uploadActionFailed(int id, int type);

	void blockUser();
	bool isCorrect(char const* key);
	void loadPage(int page);
	void loadPageFromUserInfo(GJUserScore* score);
	void onBlockUser(cocos2d::CCObject* sender);
	void onClose(cocos2d::CCObject* sender);
	void onComment(cocos2d::CCObject* sender);
	void onFollow(cocos2d::CCObject* sender);
	void onFriend(cocos2d::CCObject* sender);
	void onFriends(cocos2d::CCObject* sender);
	void onMessages(cocos2d::CCObject* sender);
	void onMyLevels(cocos2d::CCObject* sender);
	void onNextPage(cocos2d::CCObject* sender);
	void onPrevPage(cocos2d::CCObject* sender);
	void onRequests(cocos2d::CCObject* sender);
	void onSendMessage(cocos2d::CCObject* sender);
	void onSettings(cocos2d::CCObject* sender);
	void onUpdate(cocos2d::CCObject* sender);
	void onYouTube(cocos2d::CCObject* sender);
	void setupComments();
	void setupCommentsBrowser(cocos2d::CCArray* comments);
	void showNoAccountError();
	void toggleMainPageVisibility(bool visible);
	void updateLevelsLabel();
	void updatePageArrows();

	GJUserScore* m_score; // 0x1e4, retained
	int m_accountID; // 0x1e8
	bool m_ownProfile; // 0x1ec
	std::string m_commentKey; // 0x1f0
	cocos2d::CCLabelBMFont* m_errorLabel; // 0x1f4
	GJCommentListLayer* m_listLayer; // 0x1f8
	CCMenuItemSpriteExtra* m_nextBtn; // 0x1fc
	CCMenuItemSpriteExtra* m_prevBtn; // 0x200
	CCMenuItemSpriteExtra* m_followBtn; // 0x204
	bool m_unk208; // 0x208, only cleared by the ctor
	cocos2d::CCArray* m_pageObjects; // 0x20c, retained; nodes built by loadPageFromUserInfo
	cocos2d::CCArray* m_mainObjects; // 0x210, retained; name label, floor line, top comment list
	int m_itemCount; // 0x214, page info: total
	int m_pageStartIdx; // 0x218, page info: offset
	int m_pageEndIdx; // 0x21c, page info: page size
	int m_page; // 0x220
	LoadingCircle* m_loadingCircle; // 0x224, retained
	UploadActionPopup* m_uploadPopup; // 0x228
	CCMenuItemSpriteExtra* m_updateBtn; // 0x22c
};

#endif
