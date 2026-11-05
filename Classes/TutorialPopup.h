#ifndef __TUTORIAL_POPUP_H__
#define __TUTORIAL_POPUP_H__

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"

class TutorialPopup : public FLAlertLayer {
public:
	TutorialPopup();
	virtual ~TutorialPopup();

	static TutorialPopup* create(std::string file);
	bool init(std::string file);

	virtual void keyBackClicked();
	virtual void show();

	void registerForCallback(cocos2d::SEL_MenuHandler callback, cocos2d::CCNode* target);
	void closeTutorial(cocos2d::CCObject* sender);
	void animateMenu();

	std::string m_fileName; // 0x1a4
	bool m_hasCallback; // 0x1a8
	cocos2d::SEL_MenuHandler m_callback; // 0x1ac
	CCMenuItemSpriteExtra* m_nextBtn; // 0x1b4
};

#endif
