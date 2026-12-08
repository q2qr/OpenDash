#ifndef _UI_LAYER_H
#define _UI_LAYER_H

#include "cocos2d.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"

// size 0x1b4 (operator new in UILayer::create @0x1ca540)
// 1.8 typeinfo: bases CCLayerColor (0x0) and CCKeyboardDelegate (0x194), even though CCLayer already has one
class UILayer : public cocos2d::CCLayerColor, public cocos2d::CCKeyboardDelegate {
public:
	UILayer();
	CREATE_FUNC(UILayer);
	bool init();

	virtual void draw();
	virtual void registerWithTouchDispatcher();
	virtual bool ccTouchBegan(cocos2d::CCTouch *pTouch, cocos2d::CCEvent *pEvent);
	virtual void ccTouchMoved(cocos2d::CCTouch *pTouch, cocos2d::CCEvent *pEvent);
	virtual void ccTouchEnded(cocos2d::CCTouch *pTouch, cocos2d::CCEvent *pEvent);
	virtual void ccTouchCancelled(cocos2d::CCTouch *pTouch, cocos2d::CCEvent *pEvent);
	virtual void keyBackClicked();
	virtual void keyDown(cocos2d::enumKeyCodes key);
	virtual void keyUp(cocos2d::enumKeyCodes key);

	void enableMenu();
	void disableMenu();

	void toggleCheckpointsMenu(bool visible);
	void pCommand(cocos2d::CCNode* sender);

	void onPause(cocos2d::CCObject* sender);
	void onCheck(cocos2d::CCObject* sender);
	void onDeleteCheck(cocos2d::CCObject* sender);
protected:
	int m_unk188; // 0x198, only zeroed in the ctor
	cocos2d::CCMenu* m_checkpointMenu; // 0x19c
	CCMenuItemSpriteExtra* m_pauseBtn; // 0x1a0
	bool m_unk194; // 0x1a4, only zeroed in the ctor
	bool m_unk1a5; // 0x1a5, only zeroed in the ctor
	bool m_p1KeyDown; // 0x1a6 space / 0x3e9 / 0x3ef held (PlayLayer::pushButton(1, true))
	bool m_p2KeyDown; // 0x1a7 up / 0x3f0 held (PlayLayer::pushButton(1, false))
	bool m_checkKeyDown; // 0x1a8 Z / 0x3ec held (checkpoint key)
	int m_touchIDPlayer1; // 0x1ac -1 = none
	int m_touchIDPlayer2; // 0x1b0 -1 = none
	CC_SYNTHESIZE_READONLY(float, m_clkTimer, ClkTimer); // 0x1b4
	// sizeof(UILayer) = 0x1b8 (1.93)
};

#endif
