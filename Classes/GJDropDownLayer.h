#ifndef _GJ_DROP_DOWN_LAYER_
#define _GJ_DROP_DOWN_LAYER_
#include "cocos2d.h"
#include "GJListLayer.h"
using cocos2d::SEL_CallFunc;
using cocos2d::SEL_MenuHandler;

class GJDropDownLayer;

class GJDropDownLayerDelegate {
public:
	virtual void dropDownLayerWillClose(GJDropDownLayer* layer) {}
};

// size 0x1bc (1.93)
class GJDropDownLayer : public cocos2d::CCLayerColor {
public:
	GJDropDownLayer();
	virtual ~GJDropDownLayer();

	static GJDropDownLayer* create(const char* title, float height);
	static GJDropDownLayer* create(const char* title);

	bool init(const char* title, float height);
	bool init(const char* title);
	virtual void draw();
	virtual void keyBackClicked();
	virtual void registerWithTouchDispatcher();

	virtual bool ccTouchBegan(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent);
	virtual void ccTouchMoved(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent);
	virtual void ccTouchEnded(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent);
	virtual void ccTouchCancelled(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent);

	// vtable 0x274..0x298
	virtual void customSetup();
	virtual void enterLayer();
	virtual void exitLayer(cocos2d::CCObject* sender);
	virtual void showLayer(bool instantShow);
	virtual void hideLayer(bool instantHide);
	virtual void layerVisible();
	virtual void layerHidden();
	virtual void enterAnimFinished();
	virtual void disableUI();
	virtual void enableUI();

	cocos2d::CCPoint m_endPosition; // 0x194
	cocos2d::CCPoint m_startPosition; // 0x19c
	cocos2d::CCMenu* m_uiMenu; // 0x1a4
	GJListLayer* m_listLayer; // 0x1a8

	CC_SYNTHESIZE(bool, m_hideBackButton, HideBackButton); // 0x1ac
	CC_SYNTHESIZE_READONLY(cocos2d::CCLayer*, m_internalLayer, InternalLayer); // 0x1b0
	CC_SYNTHESIZE(bool, m_removeOnExit, RemoveOnExit); // 0x1b4
	CC_SYNTHESIZE(GJDropDownLayerDelegate*, m_delegate, Delegate); // 0x1b8
};

#endif
