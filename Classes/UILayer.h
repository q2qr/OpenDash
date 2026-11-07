#ifndef _UI_LAYER_H
#define _UI_LAYER_H

#include "cocos2d.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"

// size 0x19c
class UILayer : public cocos2d::CCLayerColor {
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

	void enableMenu();
	void disableMenu();

	void toggleCheckpointsMenu(bool visible);
	void pCommand(cocos2d::CCNode* sender);

	void onPause(cocos2d::CCObject* sender);
	void onCheck(cocos2d::CCObject* sender);
	void onDeleteCheck(cocos2d::CCObject* sender);
protected:
	int m_unk188; // 0x188, only zeroed in the ctor
	cocos2d::CCMenu* m_checkpointMenu; // 0x18c
	CCMenuItemSpriteExtra* m_pauseBtn; // 0x190
	bool m_unk194; // 0x194, only zeroed in the ctor
	CC_SYNTHESIZE_READONLY(float, m_clkTimer, ClkTimer); // 0x198
};

#endif
