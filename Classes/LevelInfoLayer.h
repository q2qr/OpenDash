#ifndef _LEVEL_INFO_LAYER_H
#define _LEVEL_INFO_LAYER_H

#include "cocos2d.h"
#include "GJGameLevel.h"
#include "GameLevelManager.h"
#include "FLAlertLayer.h"

class CCMenuItemSpriteExtra;
class LoadingCircle;
class NumberInputLayer;

// size 0x174
// TODO(RateLevelDelegate, LikeItemDelegate, NumberInputDelegate): the binary also inherits these (subobjects at
// 0x114, 0x118 and 0x124, between LevelUpdateDelegate and FLAlertLayerProtocol / after LevelDeleteDelegate).
// They are not in the repo yet, so rateLevelClosed / likedItem / numberInputClosed are declared here directly.
class LevelInfoLayer : public cocos2d::CCLayer, public LevelDownloadDelegate, public LevelUpdateDelegate, public FLAlertLayerProtocol, public LevelDeleteDelegate {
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

	bool m_isBusy; // 0x128
	cocos2d::CCMenu* m_playMenu; // 0x12c
	GJGameLevel* m_level; // 0x130
	CCMenuItemSpriteExtra* m_rateBtn; // 0x134
	CCMenuItemSpriteExtra* m_likeBtn; // 0x138
	CCMenuItemSpriteExtra* m_starRateBtn; // 0x13c
	void* unk_0x140; // 0x140 (zeroed in the ctor, otherwise unused)
	cocos2d::CCLabelBMFont* m_lengthLabel; // 0x144
	cocos2d::CCLabelBMFont* m_downloadsLabel; // 0x148
	cocos2d::CCLabelBMFont* m_likesLabel; // 0x14c
	void* unk_0x150; // 0x150 (zeroed in the ctor, otherwise unused)
	cocos2d::CCSprite* m_likesIcon; // 0x154
	int m_levelType; // 0x158
	bool m_isUpdating; // 0x15c
	LoadingCircle* m_loadingCircle; // 0x160
	cocos2d::CCSprite* m_difficultySprite; // 0x164
	cocos2d::CCSprite* m_starsIcon; // 0x168
	cocos2d::CCLabelBMFont* m_starsLabel; // 0x16c
	cocos2d::CCSprite* m_featuredSprite; // 0x170
};

#endif /* defined(_LEVEL_INFO_LAYER_H) */
