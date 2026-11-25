#include "CCScrollLayerExt.h"
#include "GameToolbox.h"
#include "CCContentLayer.h"
USING_NS_CC;

CCScrollLayerExt::CCScrollLayerExt(CCRect rect)
{
	m_clipsToBounds = true;
	m_touchDispatch = false;
	setTouchEnabled(true);
	m_lockVertical = false;
	m_lockHorizontal = false;
	setContentSize(rect.size);
	setPosition(rect.origin);
	m_showsHorizontalScrollIndicator = false;
	m_showsVerticalScrollIndicator = false;
	m_scrollDelegate = NULL;
	m_maxOffsetTop = 50.0f;
	m_maxOffsetBottom = 50.0f;
	m_bottomPadding = 0.0f;
	m_topPadding = 0.0f;
	m_touch = NULL;
	m_touchPosition = CCPointZero;
	m_touchStartPosition = CCPointZero;
	m_isTouch = false;
	m_isScrolling = false;

	m_contentLayer = CCContentLayer::create(ccc4(128, 128, 128, 0), rect.size.width, 0.0f);
	m_contentLayer->setAnchorPoint(CCPoint(0.0f, 0.0f));
	addChild(m_contentLayer);

	m_verticalScrollIndicator = NULL;
	float height = rect.size.height;
	CCSize size(4.0f, height * height / m_contentLayer->getContentSize().height);
	m_verticalScrollIndicator = CCLayerColor::create(ccc4(50, 50, 50, 180), size.width, size.height);
	m_verticalScrollIndicator->setPosition(CCPoint(
		getContentSize().width - size.width * 0.5,
		getContentSize().height - size.height * 0.5));
	m_verticalScrollIndicator->setTouchEnabled(false);
	addChild(m_verticalScrollIndicator);
	m_verticalScrollIndicator->setVisible(false);

	m_horizontalScrollIndicator = NULL;
	float width = rect.size.width;
	size = CCSize(width * width / m_contentLayer->getContentSize().width, 4.0f);
	m_horizontalScrollIndicator = CCLayerColor::create(ccc4(50, 50, 50, 180), size.width, size.height);
	m_horizontalScrollIndicator->setPosition(CCPoint(size.width * 0.5f, size.height * 0.5f));
	m_horizontalScrollIndicator->setTouchEnabled(false);
	addChild(m_horizontalScrollIndicator);
	m_horizontalScrollIndicator->setVisible(false);

	schedule(schedule_selector(CCScrollLayerExt::updateIndicators));
}

CCScrollLayerExt::~CCScrollLayerExt()
{
	removeAllChildrenWithCleanup(true);
}

float CCScrollLayerExt::getMaxY()
{
	return m_bottomPadding;
}

float CCScrollLayerExt::getMinY()
{
	return getContentSize().height - m_contentLayer->getContentSize().height - m_topPadding;
}

void CCScrollLayerExt::moveToTop()
{
	m_contentLayer->setPosition(CCPoint(m_contentLayer->getPosition().x, getMinY()));
}

void CCScrollLayerExt::moveToTopWithOffset(float offset)
{
	m_contentLayer->setPosition(CCPoint(m_contentLayer->getPosition().x, getMinY() + offset));
}

void CCScrollLayerExt::visit()
{
	if (getClipsToBounds()) {
		CCRect rect(
			-getContentSize().width * getAnchorPoint().x,
			-getContentSize().height * getAnchorPoint().y,
			getContentSize().width * getScaleX(),
			getContentSize().height * getScaleY());
		preVisitWithClippingRect(rect);
	}

	CCNode::visit();

	if (getClipsToBounds())
		postVisit();

	GameToolbox::postClipVisit();
}

void CCScrollLayerExt::preVisitWithClippingRect(CCRect rect)
{
	if (!isVisible())
		return;

	// 1.3 binary: cocos2d-x 2.0.1 has no CCEGLView::setScissorInPoints; it calls glScissor itself, converting the
	// rect with an AppDelegate::get() virtual (vtable +0x44, likely getIsIOS), CCDirector::getContentScaleFactorHD()/getContentScaleFactor() and the
	// GL view's getScreenScaleFactor(). setScissorInPoints is the 2.2.3 equivalent (it applies the view scale itself).
	glEnable(GL_SCISSOR_TEST);
	CCPoint worldPos = getParent()->convertToWorldSpace(getPosition());
	CCEGLView::sharedOpenGLView()->setScissorInPoints(worldPos.x, worldPos.y, rect.size.width, rect.size.height);
}

void CCScrollLayerExt::postVisit()
{
	glDisable(GL_SCISSOR_TEST);
}

void CCScrollLayerExt::scrollingEnd()
{
	m_contentLayer->stopAllActions();
	setIsScrolling(false);
	if (m_scrollDelegate)
		m_scrollDelegate->scrollViewDidEndDecelerating(this);
}

void CCScrollLayerExt::registerWithTouchDispatcher()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, -128, false);
}

void CCScrollLayerExt::updateIndicators(float dt)
{
	m_horizontalScrollIndicator->setVisible(getShowsHorizontalScrollIndicator());
	m_verticalScrollIndicator->setVisible(getShowsVerticalScrollIndicator());

	CCSize contentSize = m_contentLayer->getContentSize();
	CCSize viewSize = getContentSize();

	if (getShowsVerticalScrollIndicator()) {
		CCSize size(4.0f, viewSize.height * viewSize.height / contentSize.height);
		m_verticalScrollIndicator->setContentSize(size);
		float offset = (m_contentLayer->getPosition().y - viewSize.height) * size.height / viewSize.height;
		CCPoint pos(m_verticalScrollIndicator->getPosition());
		m_verticalScrollIndicator->setPosition(CCPoint(pos.x, (viewSize.height - offset) - size.height * 0.5));
	}

	if (getShowsHorizontalScrollIndicator()) {
		CCSize size(viewSize.width * viewSize.width / contentSize.width, 4.0f);
		m_horizontalScrollIndicator->setContentSize(size);
		float offset = (m_contentLayer->getPosition().x - viewSize.width) * size.width / viewSize.width;
		CCPoint pos(m_horizontalScrollIndicator->getPosition());
		m_horizontalScrollIndicator->setPosition(CCPoint(-offset + viewSize.width * 0.5 - size.width * 0.5, pos.y));
	}
}

bool CCScrollLayerExt::ccTouchBegan(CCTouch* pTouch, CCEvent* pEvent)
{
	if (m_touchDispatch)
		return false;

	m_touch = pTouch;
	CCPoint location = pTouch->getLocationInView();
	m_touchStartPosition = m_touchPosition = CCDirector::sharedDirector()->convertToGL(location);
	location = convertToNodeSpace(m_touchPosition);

	CCRect rect;
	rect.origin = CCPointZero;
	rect.size = getContentSize();
	if (!rect.containsPoint(location))
		return false;

	m_contentLayer->stopAllActions();
	CCTime::gettimeofdayCocos2d(&m_timeValue, NULL);
	setIsTouch(true);
	return !m_touchDispatch;
}

void CCScrollLayerExt::ccTouchMoved(CCTouch* pTouch, CCEvent* pEvent)
{
	setIsTouch(true);
	CCPoint location = pTouch->getLocationInView();
	location = CCDirector::sharedDirector()->convertToGL(location);

	if (m_touch != pTouch)
		return;

	CCPoint delta = location - m_touchPosition;
	if (getLockVertical())
		delta.y = 0.0f;
	else if (getLockHorizontal())
		delta.x = 0.0f;

	CCPoint newPos = m_contentLayer->getPosition() + delta;
	float minY = getMinY() - m_maxOffsetTop;
	float maxY = getMaxY();
	if (minY > newPos.y) {
		newPos.y = minY;
	}
	else {
		float limit = m_maxOffsetBottom + maxY;
		if (newPos.y > limit)
			newPos.y = limit;
	}

	m_contentLayer->setPosition(newPos);
	setIsScrolling(true);
	m_touchPosition = location;

	if (m_scrollDelegate)
		m_scrollDelegate->scrollViewTouchMoving(this);
}

void CCScrollLayerExt::ccTouchEnded(CCTouch* pTouch, CCEvent* pEvent)
{
	CCPoint location = pTouch->getLocationInView();
	location = CCDirector::sharedDirector()->convertToGL(location);

	if (m_touch == pTouch) {
		cc_timeval now;
		CCTime::gettimeofdayCocos2d(&now, NULL);
		float distance = ccpDistance(location, m_touchStartPosition);
		float time = (float)CCTime::timersubCocos2d(&m_timeValue, &now);

		// 0x16d148: ucomiss + jb, so an unordered result (0/0 on a tap) also takes this branch
		if (!(distance / time >= 0.5f)) {
			constraintContent();
		}
		else {
			m_contentLayer->stopAllActions();

			CCPoint delta = location - m_touchStartPosition;
			if (getLockVertical())
				delta.y = 0.0f;
			else if (getLockHorizontal())
				delta.x = 0.0f;

			float minY = getMinY();
			float maxOffsetTop = m_maxOffsetTop;
			float maxY = getMaxY() + m_maxOffsetBottom;
			CCPoint pos(m_contentLayer->getPosition());

			float duration = 0.3f;
			float newY = delta.y + pos.y;
			if (newY > maxY) {
				delta.y = maxY - pos.y;
				duration = 0.1f;
			}
			else if (minY - maxOffsetTop > newY) {
				delta.y = (minY - maxOffsetTop) - pos.y;
				duration = 0.1f;
			}

			if (m_scrollDelegate)
				m_scrollDelegate->scrllViewWillBeginDecelerating(this);

			// 1.3 binary: cocos2d-x 2.0.1 CCSequence::actionOneTwo / CCEaseOut::actionWithAction / CCMoveBy::actionWithDuration / CCCallFunc::actionWithTarget
			m_contentLayer->runAction(CCSequence::create(
				CCEaseOut::create(CCMoveBy::create(duration, delta), 2.0f),
				CCCallFunc::create(this, callfunc_selector(CCScrollLayerExt::constraintContent)),
				NULL));
			setIsScrolling(true);
		}
	}

	setIsTouch(false);
	m_touchPosition = CCPointZero;
}

void CCScrollLayerExt::ccTouchCancelled(CCTouch* pTouch, CCEvent* pEvent)
{
	constraintContent();
	m_touchPosition = CCPointZero;
}

void CCScrollLayerExt::constraintContent()
{
	float x = m_contentLayer->getPosition().x;
	float y = m_contentLayer->getPosition().y;
	float minY = getMinY();
	float maxY = getMaxY();

	float target;
	if (y > maxY) {
		target = maxY;
	}
	else if (minY > y) {
		target = minY;
	}
	else {
		if (m_scrollDelegate)
			m_scrollDelegate->scrollViewDidEndMoving(this);
		return;
	}

	m_contentLayer->stopAllActions();
	if (m_scrollDelegate)
		m_scrollDelegate->scrllViewWillBeginDecelerating(this);

	m_contentLayer->runAction(CCSequence::create(
		CCEaseInOut::create(CCMoveTo::create(0.3f, CCPoint(x, target)), 2.0f),
		CCCallFunc::create(this, callfunc_selector(CCScrollLayerExt::scrollingEnd)),
		NULL));
}

void CCScrollLayerExt::setContentLayerSize(CCSize size)
{
	m_contentLayer->setContentSize(size);
}

void CCScrollLayerExt::setContentOffset(CCPoint offset, bool animated)
{
	if (!animated) {
		m_contentLayer->setPosition(offset);
		constraintContent();
	}
	else {
		m_contentLayer->runAction(CCSequence::create(
			CCEaseOut::create(CCMoveTo::create(0.3f, offset), 3.0f),
			CCCallFunc::create(this, callfunc_selector(CCScrollLayerExt::constraintContent)),
			NULL));
	}
}
