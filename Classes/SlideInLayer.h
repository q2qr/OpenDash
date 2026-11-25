#ifndef _SLIDE_IN_LAYER_H
#define _SLIDE_IN_LAYER_H

#include "cocos2d.h"

class SlideInLayer;
class CCMenuItemSpriteExtra;

class SlideInLayerDelegate {
public:
	// TODO: real name unknown (no symbol/typeinfo in 1.71); SlideInLayer::exitLayer calls vtable slot 0 with (this)
	virtual void slideInLayerWillClose(SlideInLayer* layer) {}
};

class SlideInLayer : public cocos2d::CCLayerColor {
public:
	SlideInLayer();

	static SlideInLayer* create();
	virtual bool init();
	virtual void draw();

	virtual bool ccTouchBegan(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent);
	virtual void ccTouchMoved(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent);
	virtual void ccTouchEnded(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent);
	virtual void ccTouchCancelled(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent);
	virtual void registerWithTouchDispatcher();
	virtual void keyBackClicked();

	virtual void customSetup();
	virtual void enterLayer();
	virtual void exitLayer(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	virtual void showLayer(bool instant);
	virtual void hideLayer(bool instant);
	virtual void layerVisible();
	virtual void layerHidden();
	virtual void enterAnimFinished();
	virtual void disableUI();
	virtual void enableUI();

	cocos2d::CCLayer* m_mainLayer; // 0x188
	cocos2d::CCMenu* m_buttonMenu; // 0x18c
	cocos2d::CCSprite* m_buttonSprite; // 0x190
	CCMenuItemSpriteExtra* m_button; // 0x194
	cocos2d::CCPoint m_endPosition; // 0x198
	cocos2d::CCPoint m_startPosition; // 0x1a0
	CC_SYNTHESIZE(SlideInLayerDelegate*, m_delegate, Delegate); // 0x1a8
	CC_SYNTHESIZE(bool, m_removeOnExit, RemoveOnExit); // 0x1ac
};

#endif
