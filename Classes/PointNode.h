#ifndef __GeometryDash__PointNode__
#define __GeometryDash__PointNode__

#include "cocos2d.h"

// size 0x20 (operator new in PointNode::create); a CCPoint wrapped in a CCObject so it can go into a CCArray
class PointNode : public cocos2d::CCObject {
public:
	virtual ~PointNode() {}
	static PointNode* create(cocos2d::CCPoint point);
	bool init(cocos2d::CCPoint point);

	CC_SYNTHESIZE(cocos2d::CCPoint, m_point, Point); // 0x18; getPoint vtable 0x28, setPoint 0x2c
};

#endif /* defined(__GeometryDash__PointNode__) */
