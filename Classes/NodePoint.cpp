#include "NodePoint.h"

USING_NS_CC;

NodePoint* NodePoint::create(CCPoint point)
{
	NodePoint* pRet = new NodePoint();
	if (pRet->init(point))
	{
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

bool NodePoint::init(CCPoint point)
{
	m_point = point;
	return true;
}
