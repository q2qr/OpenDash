#ifndef __GeometryDash__CCMoveCNode__
#define __GeometryDash__CCMoveCNode__

#include "cocos2d.h"

class GJEffectManager;

// 2.011: sizeof 0xf0 (CCMoveCNode::create @0x3e5430); one per moved group in
// GJEffectManager's delta-move dict (prepareMoveActions adds each frame's move delta to it)
class CCMoveCNode : public cocos2d::CCNode {
	friend class GJEffectManager; // prepareMoveActions adds to 0xe8/0xec directly
	friend class PlayLayer; // processMoveActionsStep reads 0xe8/0xec directly
	friend class LevelEditorLayer; // processMoveActionsStep reads 0xe8/0xec directly
public:
	CCMoveCNode();
	static CCMoveCNode* create();
	virtual bool init();

protected:
	// TODO: names unknown (no accessors in 2.011); x/y of the accumulated move delta
	float m_moveOffsetX; // 0xe8
	float m_moveOffsetY; // 0xec
};

#endif
