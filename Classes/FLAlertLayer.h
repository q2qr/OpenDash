// decompiled by ItzZyann
#ifndef _FL_ALERT_LAYER_H_
#define _FL_ALERT_LAYER_H_

#include "cocos2d.h"
#include "cocos-ext.h"

class FLAlertLayer;
class ScrollingLayer;

class FLAlertLayerProtocol {
public:
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked);
};

class FLAlertLayer : public cocos2d::CCLayerColor {
public:
	FLAlertLayer();
	virtual ~FLAlertLayer();

	static FLAlertLayer* create(FLAlertLayerProtocol* protocol, char const* title, char const* caption, char const* button1, char const* button2);
	static FLAlertLayer* create(FLAlertLayerProtocol* protocol, char const* title, char const* caption, char const* button1, char const* button2, float width);
	static FLAlertLayer* create(FLAlertLayerProtocol* protocol, char const* title, char const* caption, char const* button1, char const* button2, float width, bool scrollable, float height);

	bool init(FLAlertLayerProtocol* protocol, char const* title, char const* caption, char const* button1, char const* button2, float width, bool scrollable, float height);

	virtual bool ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	virtual void ccTouchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	virtual void ccTouchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	virtual void ccTouchCancelled(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);

	virtual void registerWithTouchDispatcher();
	virtual void keyBackClicked();
	virtual void show(); // 0x270
	virtual void keyDown(cocos2d::enumKeyCodes key);

	void onBtn1(cocos2d::CCObject* sender);
	void onBtn2(cocos2d::CCObject* sender);

	// offsets are 1.93's (size 0x1bc)
	cocos2d::CCMenu* m_buttonMenu; // 0x194
	int m_controlTouchID; // 0x198
	int m_zOrderPriority; // 0x19c

	CC_SYNTHESIZE(FLAlertLayerProtocol*, m_pParent, PParent); // 0x1a0
	CC_SYNTHESIZE(cocos2d::CCNode*, m_targetScene, TargetScene); // 0x1a4
	CC_SYNTHESIZE(bool, m_reverseKeyBack, ReverseKeyBack); // 0x1a8
	CC_SYNTHESIZE_READONLY(cocos2d::CCLayer*, m_internalLayer, InternalLayer); // 0x1ac
	ScrollingLayer* m_scrollingLayer; // 0x1b0, only created when scrollable
	int m_unk1b4; // 0x1b4, the ctor sets -1; no other use seen in this class
	bool m_scrollable; // 0x1b8, init's bool argument
	bool m_noButton2; // 0x1b9, set when init gets no button2 text
};

#endif
