#ifndef __SCROLLING_LAYER_H__
#define __SCROLLING_LAYER_H__

#include "cocos2d.h"

// 1.93: vertically draggable, scissor-clipped area (FLAlertLayer's scrollable text)
class ScrollingLayer : public cocos2d::CCLayerColor {
public:
	virtual ~ScrollingLayer() {}

	static ScrollingLayer* create(cocos2d::CCSize size, cocos2d::CCPoint position, float scrollHeight);
	bool init(cocos2d::CCSize size, cocos2d::CCPoint position, float scrollHeight);

	virtual void draw();
	virtual void visit();

	virtual bool ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	virtual void ccTouchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	virtual void ccTouchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	virtual void ccTouchCancelled(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);

	cocos2d::CCRect getViewRect();
	void setStartOffset(cocos2d::CCPoint offset);

protected:
	cocos2d::CCPoint m_position; // 0x194, centre of the view
	cocos2d::CCSize m_size; // 0x19c
	cocos2d::CCPoint m_touchStart; // 0x1a4
	cocos2d::CCPoint m_touchLast; // 0x1ac
	cocos2d::CCPoint m_startOffset; // 0x1b4
	float m_scrollHeight; // 0x1bc
	int m_touchID; // 0x1c0
	CC_SYNTHESIZE_READONLY(cocos2d::CCLayer*, m_internalLayer, InternalLayer); // 0x1c4
	CC_SYNTHESIZE(cocos2d::CCNode*, m_scaleParent, ScaleParent); // 0x1c8
};

#endif
