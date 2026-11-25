#ifndef __SAVED_LEVELS_LAYER_H__
#define __SAVED_LEVELS_LAYER_H__

#include "cocos2d.h"

class SavedLevelsLayer : public cocos2d::CCLayer {
public:
	CREATE_FUNC(SavedLevelsLayer);
	static cocos2d::CCScene* scene();
	virtual void keyBackClicked();
	bool init();
	void onBack(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void setupLevelBrowser();
};

#endif