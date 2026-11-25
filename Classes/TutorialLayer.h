#ifndef __TUTORIAL_LAYER_H__
#define __TUTORIAL_LAYER_H__

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"

class TutorialLayer : public FLAlertLayer {
public:
	TutorialLayer();

	static TutorialLayer* create();
	bool init();

	virtual void keyBackClicked();

	void loadPage(int page);
	void onNext(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onClose(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments

	cocos2d::CCLayer* m_pageLayer; // 0x1a4
	int m_currentPage; // 0x1a8
	CCMenuItemSpriteExtra* m_nextBtn; // 0x1ac
	CCMenuItemSpriteExtra* m_exitBtn; // 0x1b0
};

#endif /* defined(__TUTORIAL_LAYER_H__) */
