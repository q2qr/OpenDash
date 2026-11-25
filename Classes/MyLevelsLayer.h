#ifndef _MY_LEVELS_LAYER_H
#define _MY_LEVELS_LAYER_H

#include "cocos2d.h"

// size 0x10c; opened by CreatorLayer::onMyLevels in 1.3
class MyLevelsLayer : public cocos2d::CCLayer {
public:
	static cocos2d::CCScene* scene();
	CREATE_FUNC(MyLevelsLayer);
	bool init();
	void setupLevelBrowser();
	virtual void keyBackClicked();
	~MyLevelsLayer();
	void onBack(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onNew(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
};

#endif
