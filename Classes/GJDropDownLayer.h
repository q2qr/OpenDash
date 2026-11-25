#ifndef _GJ_DROP_DOWN_LAYER_
#define _GJ_DROP_DOWN_LAYER_
#include "cocos2d.h"
#include "GJListLayer.h"
using cocos2d::SEL_CallFunc;
using cocos2d::SEL_MenuHandler;

class GJDropDownLayer : public cocos2d::CCLayerColor {
public:
	GJDropDownLayer();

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

	// vtable 0x25c..0x280
	virtual void customSetup();
	virtual void enterLayer();
	virtual void exitLayer(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	virtual void showLayer(bool instantShow);
	virtual void hideLayer(bool instantHide);
	virtual void layerVisible();
	virtual void layerHidden();
	virtual void enterAnimFinished();
	virtual void disableUI();
	virtual void enableUI();

	cocos2d::CCPoint m_endPosition; // 0x188
	cocos2d::CCPoint m_startPosition; // 0x190
	cocos2d::CCMenu* m_uiMenu; // 0x198
	GJListLayer* m_listLayer; // 0x19c

	CC_SYNTHESIZE_READONLY(cocos2d::CCLayer*, m_internalLayer, InternalLayer); // 0x1a0
	CC_SYNTHESIZE(bool, m_removeOnExit, RemoveOnExit); // 0x1a4
};

#endif
