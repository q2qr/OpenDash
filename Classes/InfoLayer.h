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

// size 0x200 in 1.3
class InfoLayer : public FLAlertLayer, public LevelCommentDelegate, public CommentUploadDelegate {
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

	bool isCorrect(char const* key);
	void setupLevelInfo();
	void setupCommentsBrowser(cocos2d::CCArray* comments);
	void loadPage(int page);
	void updateLevelsLabel();

	void onClose(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onMore(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onComment(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onPrevPage(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onNextPage(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments

	GJGameLevel* m_level; // 0x1b0
	std::string m_commentKey; // 0x1b4
	LoadingCircle* m_loadingCircle; // 0x1b8
	cocos2d::CCLabelBMFont* m_noCommentsLabel; // 0x1bc
	GJCommentListLayer* m_commentList; // 0x1c0
	CCMenuItemSpriteExtra* m_nextPageBtn; // 0x1c4
	CCMenuItemSpriteExtra* m_prevPageBtn; // 0x1c8
	int m_itemCount; // 0x1dc (page info field 0)
	int m_offset; // 0x1e0 (page info field 1)
	int m_perPage; // 0x1e4 (page info field 2)
	int m_page; // 0x1e8
};

#endif
