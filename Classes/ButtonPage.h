#ifndef __GeometryDash__ButtonPage__
#define __GeometryDash__ButtonPage__

#include "cocos2d.h"

// no members of its own
// one page of an EditButtonBar: lays its buttons out in rows of perRow (2.011: was a fixed 6)
class ButtonPage : public cocos2d::CCLayer {
public:
	virtual ~ButtonPage();
	static ButtonPage* create(cocos2d::CCArray* buttons, cocos2d::CCPoint pos, int perRow, float buttonSize);
	bool init(cocos2d::CCArray* buttons, cocos2d::CCPoint pos, int perRow, float buttonSize);

};

#endif /* defined(__GeometryDash__ButtonPage__) */
