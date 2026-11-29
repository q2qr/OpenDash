#ifndef _OBB2D_H_
#define _OBB2D_H_
#include "cocos2d.h"

// Oriented bounding box (separating-axis test).
// sizeof == 0x160 (operator new in OBB2D::create @0x1ab4d0); create value-initialises it (new OBB2D()).
class OBB2D : public cocos2d::CCNode {
public:
	virtual ~OBB2D();
	static OBB2D* create(cocos2d::CCPoint center, float width, float height, float angle);
	bool init(cocos2d::CCPoint center, float width, float height, float angle);

	void calculateWithCenter(cocos2d::CCPoint center, float width, float height, float angle);
	void computeAxes();
	void orderCorners();
	bool overlaps(OBB2D* other);
	bool overlaps1Way(OBB2D* other);
	cocos2d::CCRect getBoundingRect();

	cocos2d::CCPoint m_corners[4]; // 0xe8
	cocos2d::CCPoint m_orderedCorners[4]; // 0x108 (set by orderCorners: top-left, top-right, bottom-right, bottom-left)
	cocos2d::CCPoint m_axis[4]; // 0x128 (create constructs 4 points here; only [0] and [1] are used)
	double m_origin[2]; // 0x148
	cocos2d::CCPoint m_center; // 0x158
};

#endif // _OBB2D_H_
