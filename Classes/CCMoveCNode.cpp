#include "CCMoveCNode.h"
USING_NS_CC;

// inlined into CCMoveCNode::create @0x3e5430
CCMoveCNode::CCMoveCNode()
{
	m_moveOffsetX = 0.0f;
	m_moveOffsetY = 0.0f;
}

// 0x3e5430
CCMoveCNode* CCMoveCNode::create()
{
	CCMoveCNode* pRet = new CCMoveCNode();
	if (pRet && pRet->init())
	{
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

// 0x3dcac0
bool CCMoveCNode::init()
{
	return CCNode::init();
}
