#ifndef _RATE_STARS_LAYER_H_
#define _RATE_STARS_LAYER_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "RateLevelDelegate.h"

class CCMenuItemSpriteExtra;

// size 0x1b8
class RateStarsLayer : public FLAlertLayer {
public:
	RateStarsLayer();
	virtual ~RateStarsLayer();
	static RateStarsLayer* create(int levelID);
	bool init(int levelID);

	virtual void keyBackClicked();

	CCMenuItemSpriteExtra* getStarsButton(int stars, cocos2d::SEL_MenuHandler selector, cocos2d::CCMenu* menu, float scale);

	void onClose(cocos2d::CCObject* sender);
	void onRate(cocos2d::CCObject* sender);
	void selectRating(cocos2d::CCObject* sender);

	CCMenuItemSpriteExtra* m_submitBtn; // 0x1a4
	cocos2d::CCArray* m_starButtons; // 0x1a8 (retained)
	int m_levelID; // 0x1ac
	int m_starsRate; // 0x1b0 (-1 = none)
	CC_SYNTHESIZE(RateLevelDelegate*, m_delegate, Delegate); // 0x1b4
};

#endif
