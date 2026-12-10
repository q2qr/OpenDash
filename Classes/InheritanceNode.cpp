#include "InheritanceNode.h"
USING_NS_CC;

// inlined into InheritanceNode::create @0x3debd0
InheritanceNode::InheritanceNode()
{
	m_index = 0;
	m_target = nullptr;
	m_isStart = true;
}

// 0x3debd0
InheritanceNode* InheritanceNode::create(int index, InheritanceNode* target)
{
	InheritanceNode* pRet = new InheritanceNode();
	if (pRet && pRet->init(index, target))
	{
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

// 0x3debb0
bool InheritanceNode::init(int index, InheritanceNode* target)
{
	m_index = index;
	m_target = target;
	return true;
}
