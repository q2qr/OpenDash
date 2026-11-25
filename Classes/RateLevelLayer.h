#ifndef _RATE_LEVEL_LAYER_H_
#define _RATE_LEVEL_LAYER_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "RateLevelDelegate.h"

class CCMenuItemSpriteExtra;

// size 0x1b8
class RateLevelLayer : public FLAlertLayer {
public:
	RateLevelLayer();
	virtual ~RateLevelLayer();
	static RateLevelLayer* create(int levelID);
	bool init(int levelID);

	virtual void keyBackClicked();

	void onClose(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onRate(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void selectRating(cocos2d::CCObject* sender); // 1.3: selectRating(CCNode*); CCObject* here because it is called through menu_selector

	CCMenuItemSpriteExtra* m_submitBtn; // 0x1a4
	cocos2d::CCArray* m_difficultySprites; // 0x1a8 (retained)
	int m_levelID; // 0x1ac
	int m_selectedRating; // 0x1b0 (0 = none)
	CC_SYNTHESIZE(RateLevelDelegate*, m_delegate, Delegate); // 0x1b4
};

#endif
