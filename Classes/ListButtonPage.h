#ifndef __LIST_BUTTON_PAGE_H__
#define __LIST_BUTTON_PAGE_H__

#include "cocos2d.h"

// 1.93: one page of a ListButtonBar, lays its buttons out in a centred grid
class ListButtonPage : public cocos2d::CCLayer {
public:
	virtual ~ListButtonPage() {}

	static ListButtonPage* create(cocos2d::CCArray* buttons, cocos2d::CCPoint position, int columns, int rows,
		float spacingX, float spacingY, float buttonSize);
	bool init(cocos2d::CCArray* buttons, cocos2d::CCPoint position, int columns, int rows,
		float spacingX, float spacingY, float buttonSize);
};

#endif
