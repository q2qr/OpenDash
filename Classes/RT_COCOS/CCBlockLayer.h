#ifndef _CC_BLOCK_LAYER_H
#define _CC_BLOCK_LAYER_H

#include "cocos2d.h"

class CCBlockLayer : public cocos2d::CCLayerColor {
public:
	CCBlockLayer() : m_removeOnExit(false), m_forcePrioRegistered(false) {}
	virtual ~CCBlockLayer();

	static CCBlockLayer* create();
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
	virtual void exitLayer();
	virtual void showLayer(bool instant);
	virtual void hideLayer(bool instant);
	virtual void layerVisible();
	virtual void layerHidden();
	virtual void enterAnimFinished();
	virtual void disableUI();
	virtual void enableUI();

	CC_SYNTHESIZE(bool, m_removeOnExit, RemoveOnExit); // 0x194 (1.93)
	bool m_forcePrioRegistered; // 0x195: set once init has called incrementForcePrio, so the dtor undoes it
};
#endif
