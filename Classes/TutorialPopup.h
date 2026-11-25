#ifndef __TUTORIAL_POPUP_H__
#define __TUTORIAL_POPUP_H__

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"

class TutorialPopup : public FLAlertLayer {
public:
	TutorialPopup();
	virtual ~TutorialPopup();

	static TutorialPopup* create(const char* file);
	bool init(const char* file);

	virtual void keyBackClicked();
	virtual void show();

	void registerForCallback(cocos2d::SEL_MenuHandler callback, cocos2d::CCNode* target);
	void closeTutorial(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void animateMenu();

	const char* m_fileName; // 0x1a4 (1.3 stores the init argument pointer)
	bool m_hasCallback; // 0x1a8
	cocos2d::SEL_MenuHandler m_callback; // 0x1ac
	CCMenuItemSpriteExtra* m_nextBtn; // 0x1b4
};

#endif
