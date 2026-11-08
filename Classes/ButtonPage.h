#ifndef __GeometryDash__ButtonPage__
#define __GeometryDash__ButtonPage__

#include "cocos2d.h"

// size 0x10c (operator new in ButtonPage::create @0x212c40), no members of its own
// one page of an EditButtonBar: lays its buttons out in rows of 6
class ButtonPage : public cocos2d::CCLayer {
public:
	virtual ~ButtonPage();
	static ButtonPage* create(cocos2d::CCArray* buttons, cocos2d::CCPoint pos);
	bool init(cocos2d::CCArray* buttons, cocos2d::CCPoint pos);
};

#endif /* defined(__GeometryDash__ButtonPage__) */
