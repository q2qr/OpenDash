#ifndef _RATE_STARS_LAYER_H_
#define _RATE_STARS_LAYER_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "RateLevelDelegate.h"
#include "UploadActionDelegate.h"
#include "UploadActionPopup.h"

class CCMenuItemSpriteExtra;

// size 0x1f8 (2.011)
class RateStarsLayer : public FLAlertLayer, public UploadPopupDelegate, public UploadActionDelegate {
public:
	RateStarsLayer();
	virtual ~RateStarsLayer();
	static RateStarsLayer* create(int levelID, bool moderator);
	bool init(int levelID, bool moderator);

	virtual void keyBackClicked();
	virtual void onClosePopup(UploadActionPopup* popup);
	virtual void uploadActionFinished(int id, int type);
	virtual void uploadActionFailed(int id, int type);

	CCMenuItemSpriteExtra* getStarsButton(int stars, cocos2d::SEL_MenuHandler selector, cocos2d::CCMenu* menu, float scale);

	void onClose(cocos2d::CCObject* sender);
	void onRate(cocos2d::CCObject* sender);
	void onToggleCoins(cocos2d::CCObject* sender);
	void onToggleFeature(cocos2d::CCObject* sender);
	void selectRating(cocos2d::CCObject* sender);

	bool m_uploadFinished; // 0x1d0
	bool m_moderator; // 0x1d1
	bool m_featured; // 0x1d2
	CCMenuItemSpriteExtra* m_submitBtn; // 0x1d4
	cocos2d::CCArray* m_starButtons; // 0x1d8 (retained)
	cocos2d::CCSprite* m_difficultySprite; // 0x1dc
	int m_levelID; // 0x1e0
	int m_starsRate; // 0x1e4 (-1 = none)
	bool m_coins; // 0x1e8
	cocos2d::CCSprite* m_featuredSprite; // 0x1ec
	UploadActionPopup* m_uploadPopup; // 0x1f0
	CC_SYNTHESIZE(RateLevelDelegate*, m_delegate, Delegate); // 0x1f4
};

#endif
