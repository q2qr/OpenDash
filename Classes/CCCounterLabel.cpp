#include "CCCounterLabel.h"
#include <cmath>
USING_NS_CC;

CCCounterLabel::CCCounterLabel()
{
	m_stepSize = 0;
	m_counterEnabled = false;
	m_formatType = (FormatterType)0;
	m_unk148 = false;
	m_targetCount = 0;
	m_currentCount = 0;
}

CCCounterLabel* CCCounterLabel::create(const char* str, const char* fntFile, int count, FormatterType formatType)
{
	CCCounterLabel* pRet = new CCCounterLabel();
	if (pRet->init(str, fntFile, count, formatType))
	{
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return NULL;
}

bool CCCounterLabel::init(const char* str, const char* fntFile, int count, FormatterType formatType)
{
	if (!initWithString(str, fntFile, kCCLabelAutomaticWidth, kCCTextAlignmentLeft, CCPointZero))
		return false;

	m_formatType = formatType;
	setupFormatter(formatType);
	m_counterEnabled = false;
	m_targetCount = count;
	fastUpdateCounter();

	return true;
}

void CCCounterLabel::setupFormatter(FormatterType formatType)
{
}

void CCCounterLabel::enableCounter()
{
	if (m_counterEnabled)
		return;

	m_counterEnabled = true;
	schedule(schedule_selector(CCCounterLabel::updateCounter), 1.0f / 30.0f);
}

void CCCounterLabel::disableCounter()
{
	if (!m_counterEnabled)
		return;

	m_counterEnabled = false;
	unscheduleAllSelectors();
}

void CCCounterLabel::updateCounter(float dt)
{
	if (m_currentCount < m_targetCount)
	{
		m_currentCount = (int)(MIN((float)m_stepSize, (float)(m_targetCount - m_currentCount)) + (float)m_currentCount);
		updateString();
	}
	else if (m_currentCount > m_targetCount)
	{
		m_currentCount = (int)(MAX((float)m_stepSize, (float)(m_targetCount - m_currentCount)) + (float)m_currentCount);
		updateString();
	}
	else
	{
		disableCounter();
	}
}

void CCCounterLabel::calculateStepSize()
{
	float diff = (float)m_targetCount - (float)m_currentCount;
	float steps = 10.0f;
	if (fabsf(diff) < 10.0f)
		steps = (int)fabsf(diff);

	m_stepSize = (int)(diff / steps);
}

int CCCounterLabel::getTargetCount()
{
	return m_targetCount;
}

void CCCounterLabel::setTargetCount(int count)
{
	m_targetCount = count;
	calculateStepSize();
	enableCounter();
}

void CCCounterLabel::updateString()
{
	CCString* str;
	if (m_formatType == 2)
		str = CCString::createWithFormat("%.2f", m_currentCount / 100.0f);
	else
		str = CCString::createWithFormat("%i", m_currentCount);

	setString(str->getCString());
}

void CCCounterLabel::fastUpdateCounter()
{
	m_currentCount = m_targetCount;
	updateString();
}
