#include "ScrollingLayer.h"
USING_NS_CC;

ScrollingLayer* ScrollingLayer::create(CCSize size, CCPoint position, float scrollHeight)
{
	ScrollingLayer* pRet = new ScrollingLayer();
	pRet->m_scrollHeight = 0.0f;
	pRet->m_touchID = -1;
	pRet->m_internalLayer = NULL;
	pRet->m_scaleParent = NULL;
	if (pRet->init(size, position, scrollHeight))
	{
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return NULL;
}

bool ScrollingLayer::init(CCSize size, CCPoint position, float scrollHeight)
{
	if (!CCLayerColor::initWithColor(ccc4(0, 0, 0, 0)))
		return false;

	m_scrollHeight = scrollHeight;
	m_position = position;

	addChild(CCLayerColor::create(ccc4(0, 0, 0, 50)), -2);

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer, -1);

	m_size = size;
	return true;
}

CCRect ScrollingLayer::getViewRect()
{
	CCPoint world = convertToWorldSpace(CCPointZero);

	float scaleX = 1.0f;
	float scaleY = 1.0f;
	if (m_scaleParent)
	{
		scaleX = m_scaleParent->getScaleX();
		if (m_scaleParent)
			scaleY = m_scaleParent->getScaleY();
	}

	return CCRect(m_position.x * scaleX + world.x - m_size.width * 0.5f * scaleX,
		m_position.y * scaleY + world.y - m_size.height * 0.5f * scaleY,
		scaleX * m_size.width,
		scaleY * m_size.height);
}

void ScrollingLayer::draw()
{
	ccDrawColor4B(0, 20, 40, 255);
	glLineWidth(6.0f);
	CCPoint origin(m_position.x - m_size.width * 0.5f + 1.0f, m_position.y - m_size.height * 0.5f + 1.0f);
	ccDrawRect(origin, origin + CCPoint(m_size.width - 2.0f, m_size.height - 2.0f));
}

void ScrollingLayer::visit()
{
	CCRect rect = getViewRect();
	glEnable(GL_SCISSOR_TEST);
	CCEGLView::sharedOpenGLView()->setScissorInPoints(rect.origin.x, rect.origin.y, rect.size.width, rect.size.height);
	CCNode::visit();
	glDisable(GL_SCISSOR_TEST);
}

bool ScrollingLayer::ccTouchBegan(CCTouch* touch, CCEvent* event)
{
	if (!isVisible())
		return false;

	CCRect rect = getViewRect();
	CCPoint location = CCDirector::sharedDirector()->convertToGL(touch->getLocationInView());
	if (m_touchID == -1 && rect.containsPoint(location))
	{
		m_touchID = touch->getID();
		m_touchStart = location;
		m_touchLast = m_touchStart;
		return true;
	}
	return false;
}

void ScrollingLayer::ccTouchMoved(CCTouch* touch, CCEvent* event)
{
	CCPoint location = CCDirector::sharedDirector()->convertToGL(touch->getLocationInView());
	if (location.equals(m_touchLast))
		return;

	CCPoint pos = m_internalLayer->getPosition() + CCPoint(0.0f, location.y - m_touchLast.y);
	pos.y = MIN(MAX(pos.y, m_startOffset.y), m_startOffset.y + m_scrollHeight);
	m_internalLayer->setPosition(pos);
	m_touchLast = location;
}

void ScrollingLayer::ccTouchEnded(CCTouch* touch, CCEvent* event)
{
	if (m_touchID == touch->getID())
		m_touchID = -1;
}

void ScrollingLayer::ccTouchCancelled(CCTouch* touch, CCEvent* event)
{
	ccTouchEnded(touch, event);
}

void ScrollingLayer::setStartOffset(CCPoint offset)
{
	m_startOffset = offset;
	m_internalLayer->setPosition(offset);
}
