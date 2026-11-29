#ifndef __GeometryDash__NodePoint__
#define __GeometryDash__NodePoint__

#include "cocos2d.h"

// size 0x20 (operator new in NodePoint::create); a CCPoint wrapped in a CCObject so it can go into a CCArray
class NodePoint : public cocos2d::CCObject {
public:
	virtual ~NodePoint() {}
	static NodePoint* create(cocos2d::CCPoint point);
	bool init(cocos2d::CCPoint point);

	CC_SYNTHESIZE_READONLY(cocos2d::CCPoint, m_point, Point); // 0x18
};

#endif /* defined(__GeometryDash__NodePoint__) */
