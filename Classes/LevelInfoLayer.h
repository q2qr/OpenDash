#ifndef _LEVEL_INFO_LAYER_H
#define _LEVEL_INFO_LAYER_H

#include "cocos2d.h"
#include "GJGameLevel.h"
#include "GameLevelManager.h"
#include "FLAlertLayer.h"
#include "RateLevelDelegate.h"
#include "LikeItemDelegate.h"

class CCMenuItemSpriteExtra;
class LoadingCircle;

// size 0x184 in the 1.3 binary
class LevelInfoLayer : public cocos2d::CCLayer, public LevelDownloadDelegate, public LevelUpdateDelegate, public RateLevelDelegate, public LikeItemDelegate, public FLAlertLayerProtocol {
public:
	LevelInfoLayer();
	virtual ~LevelInfoLayer();
	static LevelInfoLayer* create(GJGameLevel* level);
	static cocos2d::CCScene* scene(GJGameLevel* level);
	bool init(GJGameLevel* level);

	virtual void levelDownloadFinished(GJGameLevel* level);
	virtual void levelDownloadFailed(int levelID);
	virtual void levelUpdateFinished(GJGameLevel* level, UpdateResponse response);
	virtual void levelUpdateFailed(int levelID);
	virtual void rateLevelClosed();
	virtual void likedItem(LikeItemType type, int itemID, bool like);
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked);
	virtual void keyBackClicked();

	void setupLevelInfo();
	void setupProgressBars();
	void updateLabelValues();
	void updateSideButtons();
	void incrementLikes();
	void incrementDislikes();
	void showUpdateAlert(UpdateResponse response);

	void onPlay(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onBack(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onUpdate(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onInfo(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onLike(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onRate(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onStars(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onClone(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onDelete(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void confirmDelete(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments

	cocos2d::CCMenu* m_playMenu; // 0x150
	GJGameLevel* m_level; // 0x154
	CCMenuItemSpriteExtra* m_rateBtn; // 0x158
	CCMenuItemSpriteExtra* m_likeBtn; // 0x15c
	cocos2d::CCLabelBMFont* m_lengthLabel; // 0x160
	cocos2d::CCLabelBMFont* m_downloadsLabel; // 0x164
	cocos2d::CCLabelBMFont* m_likesLabel; // 0x168
	cocos2d::CCSprite* m_likesIcon; // 0x16c
	int m_levelType; // 0x170
	LoadingCircle* m_loadingCircle; // 0x174
	cocos2d::CCSprite* m_difficultySprite; // 0x178
	cocos2d::CCSprite* m_starsIcon; // 0x17c
	cocos2d::CCLabelBMFont* m_starsLabel; // 0x180
};

#endif /* defined(_LEVEL_INFO_LAYER_H) */
