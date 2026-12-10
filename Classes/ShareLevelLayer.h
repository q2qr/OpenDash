#ifndef _SHARE_LEVEL_LAYER_H_
#define _SHARE_LEVEL_LAYER_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"

class GJGameLevel;
class CCMenuItemSpriteExtra;

// 2.011: size 0x1d8
class ShareLevelLayer : public FLAlertLayer {
public:
	ShareLevelLayer();
	virtual ~ShareLevelLayer();
	static ShareLevelLayer* create(GJGameLevel* level);
	bool init(GJGameLevel* level);

	virtual void keyBackClicked();

	void setupStars();
	CCMenuItemSpriteExtra* getStarsButton(int stars, cocos2d::SEL_MenuHandler selector, cocos2d::CCMenu* menu, float scale);
	void selectRating(cocos2d::CCObject* sender);

	void onClose(cocos2d::CCObject* sender);
	void onShare(cocos2d::CCObject* sender);
	void onSettings(cocos2d::CCObject* sender);

	GJGameLevel* m_level; // 0x1c8, retained
	int m_stars; // 0x1cc, selected requested stars
	cocos2d::CCArray* m_starButtons; // 0x1d0, retained
	cocos2d::CCSprite* m_difficultySprite; // 0x1d4
};

#endif
