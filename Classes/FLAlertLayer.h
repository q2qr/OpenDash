// decompiled by ItzZyann
#ifndef _FL_ALERT_LAYER_H_
#define _FL_ALERT_LAYER_H_

#include "cocos2d.h"
#include "cocos-ext.h"

class FLAlertLayer;
class ScrollingLayer;
class ButtonSprite;

class FLAlertLayerProtocol {
public:
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked);
};

class FLAlertLayer : public cocos2d::CCLayerColor {
public:
	FLAlertLayer();
	virtual ~FLAlertLayer();

	// 2.011: the caption is a std::string
	static FLAlertLayer* create(FLAlertLayerProtocol* protocol, char const* title, std::string caption, char const* button1, char const* button2);
	static FLAlertLayer* create(FLAlertLayerProtocol* protocol, char const* title, std::string caption, char const* button1, char const* button2, float width);
	static FLAlertLayer* create(FLAlertLayerProtocol* protocol, char const* title, std::string caption, char const* button1, char const* button2, float width, bool scrollable, float height);

	bool init(FLAlertLayerProtocol* protocol, char const* title, std::string caption, char const* button1, char const* button2, float width, bool scrollable, float height);

	virtual void onEnter();

	virtual bool ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	virtual void ccTouchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	virtual void ccTouchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	virtual void ccTouchCancelled(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);

	virtual void registerWithTouchDispatcher();
	virtual void keyBackClicked();
	virtual void show(); // 0x274
	virtual void keyDown(cocos2d::enumKeyCodes key);

	void onBtn1(cocos2d::CCObject* sender);
	void onBtn2(cocos2d::CCObject* sender);

	// 2.011 offsets (size 0x1c8)
	cocos2d::CCMenu* m_buttonMenu; // 0x194
	int m_controlTouchID; // 0x198

	// accessors declared in vtable order
	CC_SYNTHESIZE(FLAlertLayerProtocol*, m_pParent, PParent); // 0x19c
	CC_SYNTHESIZE(cocos2d::CCNode*, m_targetScene, TargetScene); // 0x1a0
	CC_SYNTHESIZE(bool, m_reverseKeyBack, ReverseKeyBack); // 0x1a4
	CC_SYNTHESIZE_READONLY(cocos2d::CCLayer*, m_internalLayer, InternalLayer); // 0x1a8
	CC_SYNTHESIZE(int, m_zOrderPriority, ZValue); // 0x1ac, z order show() adds the layer with (name kept: subclasses use it)
	CC_SYNTHESIZE(bool, m_showInstant, ShowInstant); // 0x1b0, show() skips the scale/fade in
	CC_SYNTHESIZE(ButtonSprite*, m_btn1, Btn1); // 0x1b4
	CC_SYNTHESIZE(ButtonSprite*, m_btn2, Btn2); // 0x1b8
	ScrollingLayer* m_scrollingLayer; // 0x1bc, only created when scrollable
	int m_scrollTouchID; // 0x1c0, touch forwarded to m_scrollingLayer (-1 = none)
	bool m_scrollable; // 0x1c4, init's bool argument
	bool m_noButton2; // 0x1c5, set when init gets no button2 text
};

#endif
