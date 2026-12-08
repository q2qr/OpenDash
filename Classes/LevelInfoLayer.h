#ifndef _LEVEL_INFO_LAYER_H
#define _LEVEL_INFO_LAYER_H

#include "cocos2d.h"
#include "GJGameLevel.h"
#include "GameLevelManager.h"
#include "FLAlertLayer.h"
#include "RateLevelDelegate.h"
#include "LikeItemDelegate.h"
#include "NumberInputLayer.h"

class CCMenuItemSpriteExtra;
class LoadingCircle;

// size 0x180
class LevelInfoLayer : public cocos2d::CCLayer, public LevelDownloadDelegate, public LevelUpdateDelegate, public RateLevelDelegate, public LikeItemDelegate, public FLAlertLayerProtocol, public LevelDeleteDelegate, public NumberInputDelegate {
public:
	LevelInfoLayer();
	virtual ~LevelInfoLayer();
	static LevelInfoLayer* create(GJGameLevel* level);
	static cocos2d::CCScene* scene(GJGameLevel* level);
	bool init(GJGameLevel* level);

	virtual void numberInputClosed(NumberInputLayer* layer);
	virtual void levelDownloadFinished(GJGameLevel* level);
	virtual void levelDownloadFailed(int levelID);
	virtual void levelUpdateFinished(GJGameLevel* level, UpdateResponse response);
	virtual void levelUpdateFailed(int levelID);
	virtual void levelDeleteFinished(int levelID);
	virtual void levelDeleteFailed(int levelID);
	virtual void rateLevelClosed();
	virtual void likedItem(LikeItemType type, int itemID, bool like);
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked);
	virtual void keyBackClicked();
	virtual void keyDown(cocos2d::enumKeyCodes key);

	void setupLevelInfo();
	void setupProgressBars();
	void updateLabelValues();
	void updateSideButtons();
	void incrementLikes();
	void incrementDislikes();
	bool shouldDownloadLevel();
	void downloadLevel();
	void showUpdateAlert(UpdateResponse response);

	void onPlay(cocos2d::CCObject* sender);
	void playStep2();
	void playStep3();
	void showSongWarning();
	void onPlayReplay(cocos2d::CCObject* sender);
	void onBack(cocos2d::CCObject* sender);
	void onUpdate(cocos2d::CCObject* sender);
	void onInfo(cocos2d::CCObject* sender);
	void onLevelInfo(cocos2d::CCObject* sender);
	void onLike(cocos2d::CCObject* sender);
	void onRate(cocos2d::CCObject* sender);
	void onRateStars(cocos2d::CCObject* sender);
	void onFeatured(cocos2d::CCObject* sender);
	void onClone(cocos2d::CCObject* sender);
	void onDelete(cocos2d::CCObject* sender);
	void onOwnerDelete(cocos2d::CCObject* sender);
	void tryCloneLevel(cocos2d::CCObject* sender);
	void confirmClone(cocos2d::CCObject* sender);
	void confirmDelete(cocos2d::CCObject* sender);
	void confirmOwnerDelete(cocos2d::CCObject* sender);

	bool m_isBusy; // 0x134
	cocos2d::CCMenu* m_playMenu; // 0x138
	GJGameLevel* m_level; // 0x13c
	CCMenuItemSpriteExtra* m_rateBtn; // 0x140
	CCMenuItemSpriteExtra* m_likeBtn; // 0x144
	CCMenuItemSpriteExtra* m_starRateBtn; // 0x148
	void* unk_0x14c; // 0x14c (zeroed in the ctor, otherwise unused)
	cocos2d::CCLabelBMFont* m_lengthLabel; // 0x150
	cocos2d::CCLabelBMFont* m_downloadsLabel; // 0x154
	cocos2d::CCLabelBMFont* m_likesLabel; // 0x158
	void* unk_0x15c; // 0x15c (zeroed in the ctor, otherwise unused)
	cocos2d::CCSprite* m_likesIcon; // 0x160
	int m_levelType; // 0x164
	bool m_isUpdating; // 0x168
	LoadingCircle* m_loadingCircle; // 0x16c
	cocos2d::CCSprite* m_difficultySprite; // 0x170
	cocos2d::CCSprite* m_starsIcon; // 0x174
	cocos2d::CCLabelBMFont* m_starsLabel; // 0x178
	cocos2d::CCSprite* m_featuredSprite; // 0x17c
};

#endif /* defined(_LEVEL_INFO_LAYER_H) */
