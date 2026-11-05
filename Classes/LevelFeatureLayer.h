#ifndef _LEVEL_FEATURE_LAYER_H_
#define _LEVEL_FEATURE_LAYER_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"

class LevelFeatureLayer : public FLAlertLayer {
public:
	LevelFeatureLayer();
	static LevelFeatureLayer* create(int levelID);
	bool init(int levelID);

	virtual void keyBackClicked();

	void onClose(cocos2d::CCObject* sender);
	void onRemoveValues(cocos2d::CCObject* sender);
	void onSetFeatured(cocos2d::CCObject* sender);
	void onUp(cocos2d::CCObject* sender);
	void onDown(cocos2d::CCObject* sender);
	void onUp2(cocos2d::CCObject* sender);
	void onDown2(cocos2d::CCObject* sender);
	void updateStars();

	cocos2d::CCLabelBMFont* m_starsLabel; // 0x1a4
	int m_levelID; // 0x1a8
	int m_stars; // 0x1ac
};

#endif
