#ifndef __CC_SCROLL_LAYER_EXT_H__
#define __CC_SCROLL_LAYER_EXT_H__

#include "cocos2d.h"

class CCScrollLayerExt;

class CCScrollLayerExtDelegate {
public:
	virtual void scrllViewWillBeginDecelerating(CCScrollLayerExt* layer) {}
	virtual void scrollViewDidEndDecelerating(CCScrollLayerExt* layer) {}
	virtual void scrollViewTouchMoving(CCScrollLayerExt* layer) {}
	virtual void scrollViewDidEndMoving(CCScrollLayerExt* layer) {}
	virtual void scrollViewTouchBegin(CCScrollLayerExt* layer) {}
	virtual void scrollViewTouchEnd(CCScrollLayerExt* layer) {}
};

// RobTop's global CCScrollLayerExt (not cocos2d::extension::CCScrollView)
class CCScrollLayerExt : public cocos2d::CCLayer {
public:
	CCScrollLayerExt(cocos2d::CCRect rect);
	virtual ~CCScrollLayerExt();

	virtual void visit();
	virtual bool ccTouchBegan(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent);
	virtual void ccTouchMoved(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent);
	virtual void ccTouchEnded(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent);
	virtual void ccTouchCancelled(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent);
	virtual void registerWithTouchDispatcher();

	virtual void preVisitWithClippingRect(cocos2d::CCRect rect);
	virtual void postVisit();

	void constraintContent();
	float getMaxY();
	float getMinY();
	void moveToTop();
	void moveToTopWithOffset(float offset);
	void scrollLayer(float dy);
	void scrollingEnd();
	void setContentLayerSize(cocos2d::CCSize size);
	void setContentOffset(cocos2d::CCPoint offset, bool animated);
	void updateIndicators(float dt);

	cocos2d::CCTouch* m_touch; // 0x10c
	cocos2d::CCPoint m_touchPosition; // 0x110
	cocos2d::CCPoint m_touchStartPosition; // 0x118
	cocos2d::cc_timeval m_timeValue; // 0x120

	CC_SYNTHESIZE(bool, m_isTouch, IsTouch); // 0x128
	CC_SYNTHESIZE(bool, m_isScrolling, IsScrolling); // 0x129
	CC_SYNTHESIZE(cocos2d::CCLayerColor*, m_verticalScrollIndicator, VerticalScrollIndicator); // 0x12c
	CC_SYNTHESIZE(cocos2d::CCLayerColor*, m_horizontalScrollIndicator, HorizontalScrollIndicator); // 0x130
	CC_SYNTHESIZE(CCScrollLayerExtDelegate*, m_scrollDelegate, ScrollDelegate); // 0x134
	CC_SYNTHESIZE(cocos2d::CCLayerColor*, m_contentLayer, ContentLayer); // 0x138
	CC_SYNTHESIZE(bool, m_clipsToBounds, ClipsToBounds); // 0x13c
	CC_SYNTHESIZE(bool, m_showsHorizontalScrollIndicator, ShowsHorizontalScrollIndicator); // 0x13d
	CC_SYNTHESIZE(bool, m_showsVerticalScrollIndicator, ShowsVerticalScrollIndicator); // 0x13e
	CC_SYNTHESIZE(bool, m_lockHorizontal, LockHorizontal); // 0x13f
	CC_SYNTHESIZE(bool, m_lockVertical, LockVertical); // 0x140
	CC_SYNTHESIZE(bool, m_touchDispatch, TouchDispatch); // 0x141
	CC_SYNTHESIZE(float, m_topPadding, TopPadding); // 0x144
	CC_SYNTHESIZE(float, m_bottomPadding, BottomPadding); // 0x148
	CC_SYNTHESIZE(float, m_maxOffsetTop, MaxOffsetTop); // 0x14c
	CC_SYNTHESIZE(float, m_maxOffsetBottom, MaxOffsetBottom); // 0x150
};

#endif /* __CC_SCROLL_LAYER_EXT_H__ */
