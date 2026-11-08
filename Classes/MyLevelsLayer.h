#ifndef _MY_LEVELS_LAYER_H
#define _MY_LEVELS_LAYER_H

#include "cocos2d.h"

// size 0x10c; 1.71's CreatorLayer opens LevelBrowserLayer instead, UploadPopup::onBack still uses this
class MyLevelsLayer : public cocos2d::CCLayer {
public:
	static cocos2d::CCScene* scene();
	CREATE_FUNC(MyLevelsLayer);
	bool init();
	void setupLevelBrowser();
	virtual void keyBackClicked();
	void onBack(cocos2d::CCObject* sender);
	void onNew(cocos2d::CCObject* sender);
};

#endif
