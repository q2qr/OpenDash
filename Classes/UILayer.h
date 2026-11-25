#ifndef _UI_LAYER_H
#define _UI_LAYER_H

#include "cocos2d.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"

// 1.3: sizeof == 0x1c4 (operator new in UILayer::create @0x1389e4, which memsets the object to 0 and inlines
// the constructor, so there is no user-provided constructor here: `new UILayer()` value-initializes).
class UILayer : public cocos2d::CCLayerColor {
public:
	CREATE_FUNC(UILayer);
	bool init();

	virtual void draw();
	virtual void registerWithTouchDispatcher();
	virtual bool ccTouchBegan(cocos2d::CCTouch *pTouch, cocos2d::CCEvent *pEvent);
	virtual void ccTouchMoved(cocos2d::CCTouch *pTouch, cocos2d::CCEvent *pEvent);
	virtual void ccTouchEnded(cocos2d::CCTouch *pTouch, cocos2d::CCEvent *pEvent);
	virtual void ccTouchCancelled(cocos2d::CCTouch *pTouch, cocos2d::CCEvent *pEvent);
	virtual void keyBackClicked();

	void enableMenu();
	void disableMenu();

	void toggleCheckpointsMenu(bool visible);
	void pCommand(cocos2d::CCNode* sender);

	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onPause(cocos2d::CCObject* sender = nullptr);
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onCheck(cocos2d::CCObject* sender = nullptr);
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onDeleteCheck(cocos2d::CCObject* sender = nullptr);
protected:
	int m_unk188; // 0x1b0 in 1.3, never written (zeroed by create's memset)
	cocos2d::CCMenu* m_checkpointMenu; // 0x1b4 in 1.3
	CCMenuItemSpriteExtra* m_pauseBtn; // 0x1b8 in 1.3
	bool m_unk194; // 0x1bc in 1.3, never written (zeroed by create's memset)
	CC_SYNTHESIZE_READONLY(float, m_clkTimer, ClkTimer); // 0x1c0 in 1.3
};

#endif
