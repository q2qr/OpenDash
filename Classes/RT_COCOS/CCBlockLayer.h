#ifndef _CC_BLOCK_LAYER_H
#define _CC_BLOCK_LAYER_H

#include "cocos2d.h"

class CCBlockLayer : public cocos2d::CCLayerColor {
public:
	CCBlockLayer() : m_removeOnExit(false) {}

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
	virtual void keyDown(int key);
	virtual void keyUp(int key);

	CC_SYNTHESIZE(bool, m_removeOnExit, RemoveOnExit); // 0x188
};
#endif
