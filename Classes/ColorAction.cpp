#include "ColorAction.h"
USING_NS_CC;

// 0x1e12d0
ColorAction* ColorAction::create(ccColor3B fromColor, ccColor3B toColor, float duration, double timeStamp, bool blend)
{
	ColorAction* pRet = new ColorAction();
	if (pRet && pRet->init(fromColor, toColor, duration, timeStamp, blend))
	{
		pRet->autorelease();
		return pRet;
	}
	else
	{
		delete pRet;
		pRet = NULL;
		return NULL;
	}
}

// 0x1e1270
bool ColorAction::init(ccColor3B fromColor, ccColor3B toColor, float duration, double timeStamp, bool blend)
{
	m_fromColor = fromColor;
	m_toColor = toColor;
	m_duration = duration;
	m_timeStamp = timeStamp;
	m_blend = blend;
	return true;
}