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

// size 0x188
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
	void onRateStarsMod(cocos2d::CCObject* sender);
	void onViewProfile(cocos2d::CCObject* sender);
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
	cocos2d::CCArray* m_coinSprites; // 0x140 (retained; user coin sprites)

	CCMenuItemSpriteExtra* m_rateBtn; // 0x144 (never assigned in 2.011, read in updateSideButtons)
	CCMenuItemSpriteExtra* m_likeBtn; // 0x148
	CCMenuItemSpriteExtra* m_starRateBtn; // 0x14c
	void* unk_0x150; // 0x150 (zeroed in the ctor, otherwise unused)
	cocos2d::CCLabelBMFont* m_lengthLabel; // 0x154
	cocos2d::CCLabelBMFont* m_downloadsLabel; // 0x158
	cocos2d::CCLabelBMFont* m_likesLabel; // 0x15c
	CCMenuItemSpriteExtra* m_cloneBtn; // 0x160
	void* unk_0x164; // 0x164 (zeroed in the ctor, otherwise unused)
	cocos2d::CCSprite* m_likesIcon; // 0x168
	int m_levelType; // 0x16c
	bool m_isUpdating; // 0x170
	LoadingCircle* m_loadingCircle; // 0x174
	cocos2d::CCSprite* m_difficultySprite; // 0x178
	cocos2d::CCSprite* m_starsIcon; // 0x17c
	cocos2d::CCLabelBMFont* m_starsLabel; // 0x180
	cocos2d::CCSprite* m_featuredSprite; // 0x184
};

#endif /* defined(_LEVEL_INFO_LAYER_H) */
