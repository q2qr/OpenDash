#include "PointNode.h"

USING_NS_CC;

PointNode* PointNode::create(CCPoint point)
{
	PointNode* pRet = new PointNode();
	if (pRet->init(point))
	{
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

bool PointNode::init(CCPoint point)
{
	m_point = point;
	return true;
}
