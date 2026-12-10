#ifndef __GeometryDash__InheritanceNode__
#define __GeometryDash__InheritanceNode__

#include "cocos2d.h"

// 2.011: sizeof 0x24 (InheritanceNode::create @0x3debd0); one link of a color-copy chain
// (GJEffectManager::processInheritedColors keeps them in a dict keyed by color index)
class InheritanceNode : public cocos2d::CCObject {
public:
	InheritanceNode();
	static InheritanceNode* create(int index, InheritanceNode* target);
	bool init(int index, InheritanceNode* target);

	// declaration order = vtable order (0x28..0x3c)
	CC_SYNTHESIZE(int, m_index, Index); // 0x18
	CC_SYNTHESIZE(InheritanceNode*, m_target, Target); // 0x1c
	CC_SYNTHESIZE(bool, m_isStart, IsStart); // 0x20
};

#endif
