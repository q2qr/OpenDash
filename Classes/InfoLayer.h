#ifndef _INFO_LAYER_H_
#define _INFO_LAYER_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "LevelCommentDelegate.h"
#include "CommentUploadDelegate.h"

class GJGameLevel;
class LoadingCircle;
class GJCommentListLayer;
class CCMenuItemSpriteExtra;

// size 0x214 (2.011)
class InfoLayer : public FLAlertLayer, public LevelCommentDelegate, public CommentUploadDelegate, public FLAlertLayerProtocol {
public:
	InfoLayer();
	virtual ~InfoLayer();
	static InfoLayer* create(GJGameLevel* level);
	bool init(GJGameLevel* level);

	virtual void keyBackClicked();
	virtual void show();
	virtual void registerWithTouchDispatcher();

	virtual void loadCommentsFinished(cocos2d::CCArray* comments, char const* key);
	virtual void loadCommentsFailed(char const* key);
	virtual void setupPageInfo(std::string pageInfo, char const* key);
	virtual void commentUploadFinished(int levelID);
	virtual void commentUploadFailed(int levelID);
	virtual void updateUserScoreFinished();
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked);

	bool isCorrect(char const* key);
	void setupLevelInfo();
	void setupCommentsBrowser(cocos2d::CCArray* comments);
	void loadPage(int page);
	void updateLevelsLabel();
	void updateCommentModeButtons();
	void toggleCommentMode(cocos2d::CCNode* sender);
	CCMenuItemSpriteExtra* getSpriteButton(char const* frameName, cocos2d::SEL_MenuHandler selector, cocos2d::CCMenu* menu, float scale);

	void onClose(cocos2d::CCObject* sender);
	void onMore(cocos2d::CCObject* sender);
	void onComment(cocos2d::CCObject* sender);
	void onOriginal(cocos2d::CCObject* sender);
	void onLevelInfo(cocos2d::CCObject* sender);
	void confirmReport(cocos2d::CCObject* sender);
	void onGetComments(cocos2d::CCObject* sender);
	void onPrevPage(cocos2d::CCObject* sender);
	void onNextPage(cocos2d::CCObject* sender);

	GJGameLevel* m_level; // 0x1d4
	std::string m_commentKey; // 0x1d8
	LoadingCircle* m_loadingCircle; // 0x1dc
	cocos2d::CCLabelBMFont* m_noCommentsLabel; // 0x1e0
	GJCommentListLayer* m_commentList; // 0x1e4
	CCMenuItemSpriteExtra* m_nextPageBtn; // 0x1e8
	CCMenuItemSpriteExtra* m_prevPageBtn; // 0x1ec
	// TODO: the two comment sort buttons; only read by updateCommentModeButtons, nothing in 1.71 creates them
	CCMenuItemSpriteExtra* m_commentModeBtn1; // 0x1f0
	CCMenuItemSpriteExtra* m_commentModeBtn2; // 0x1f4
	CCMenuItemSpriteExtra* m_reportBtn; // 0x1f8
	CCMenuItemSpriteExtra* m_getCommentsBtn; // 0x1fc
	int m_itemCount; // 0x200 (page info field 0)
	int m_offset; // 0x204 (page info field 1)
	int m_perPage; // 0x208 (page info field 2)
	int m_page; // 0x20c
	bool m_waitingForUserScore; // 0x210
};

#endif
