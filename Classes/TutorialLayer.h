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
	void removeTutorialTexture();
	void onNext(cocos2d::CCObject* sender);
	void onClose(cocos2d::CCObject* sender);

	cocos2d::CCLayer* m_pageLayer; // 0x1a4
	int m_currentPage; // 0x1a8
	CCMenuItemSpriteExtra* m_nextBtn; // 0x1ac
	CCMenuItemSpriteExtra* m_exitBtn; // 0x1b0
};

#endif /* defined(__TUTORIAL_LAYER_H__) */
