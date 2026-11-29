#include "GJRotationControl.h"
#include <math.h>

USING_NS_CC;

// inlined into create
GJRotationControl::GJRotationControl()
{
	m_startValue = 0.0f;
	m_currentValue = 0.0f;
	m_touchID = -1;
	m_delegate = nullptr;
}

GJRotationControl* GJRotationControl::create()
{
	GJRotationControl* pRet = new GJRotationControl();
	if (pRet->init())
	{
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

bool GJRotationControl::init()
{
	if (!CCLayer::init())
		return false;

	setTouchEnabled(true);
	m_controlPosition = ccp(60.0f, 0.0f);
	setAnchorPoint(CCPointZero);

	m_controlSprite = CCSprite::createWithSpriteFrameName("GJ_rotationControlBtn01_001.png");
	addChild(m_controlSprite, 1);

	setAngle(0.0f);
	return true;
}

void GJRotationControl::draw()
{
	ccDrawColor4B(255, 255, 255, 50);
	glLineWidth(1.0f);
	ccDrawCircle(ccp(0.0f, 0.0f), 60.0f, 0.0f, 80, false, 1.0f, 1.0f);
}

void GJRotationControl::setAngle(float angle)
{
	m_startValue = angle;
	m_currentValue = angle;
	float rad = -angle * 0.0174533f;
	m_controlPosition = ccp(cosf(rad) * 60.0f, sinf(rad) * 60.0f);
	m_controlSprite->setPosition(m_controlPosition);
}

void GJRotationControl::updateSliderPosition(CCPoint pos)
{
	float rad = atan2f(pos.y - m_cursorDifference.y, pos.x - m_cursorDifference.x);
	m_controlPosition = ccp(cosf(rad) * 60.0f + 0.0f, sinf(rad) * 60.0f + 0.0f);
	m_controlSprite->setPosition(m_controlPosition);

	float angle = roundf(-(rad * 57.2958f));
	if (angle != m_currentValue)
	{
		float old = m_currentValue;
		m_currentValue = angle;
		if (m_delegate)
			m_delegate->angleChanged(angle - old);
	}
}

void GJRotationControl::finishTouch()
{
	if (m_touchID == -1)
		return;
	m_touchID = -1;
	m_controlSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("GJ_rotationControlBtn01_001.png"));
	if (m_delegate)
		m_delegate->angleChangeEnded();
}

bool GJRotationControl::ccTouchBegan(CCTouch* touch, CCEvent* event)
{
	if (m_touchID != -1)
		return false;

	CCPoint pos = touch->getLocation();
	pos = convertToNodeSpace(pos);
	if (ccpDistance(pos, m_controlPosition) >= 24.0f)
		return false;

	m_startValue = m_currentValue;
	m_cursorDifference = pos - m_controlPosition;
	m_touchID = touch->getID();
	if (m_delegate)
		m_delegate->angleChangeBegin();
	m_controlSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("GJ_rotationControlBtn02_001.png"));
	return true;
}

void GJRotationControl::ccTouchMoved(CCTouch* touch, CCEvent* event)
{
	if (m_touchID != touch->getID())
		return;
	CCPoint pos = touch->getLocation();
	pos = convertToNodeSpace(pos);
	updateSliderPosition(pos);
}

void GJRotationControl::ccTouchEnded(CCTouch* touch, CCEvent* event)
{
	if (m_touchID == touch->getID())
		finishTouch();
}

void GJRotationControl::ccTouchCancelled(CCTouch* touch, CCEvent* event)
{
	ccTouchEnded(touch, event);
}
