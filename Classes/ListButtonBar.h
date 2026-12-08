#ifndef __LIST_BUTTON_BAR_H__
#define __LIST_BUTTON_BAR_H__

#include "cocos2d.h"

class ListButtonBar;
class BoomScrollLayer;

class ListButtonBarDelegate {
public:
	virtual void listButtonBarSwitchedPage(ListButtonBar* bar, int page) {}
};

// 1.93: buttons split into ListButtonPages inside a BoomScrollLayer, with optional arrows
class ListButtonBar : public cocos2d::CCNode {
public:
	virtual ~ListButtonBar();

	static ListButtonBar* create(cocos2d::CCArray* buttons, cocos2d::CCPoint position, int columns, int rows,
		float spacingX, float spacingY, float buttonSize, float arrowOffset, int arrowType);
	bool init(cocos2d::CCArray* buttons, cocos2d::CCPoint position, int columns, int rows,
		float spacingX, float spacingY, float buttonSize, float arrowOffset, int arrowType);

	int getPage();
	void goToPage(int page);

	void onLeft(cocos2d::CCObject* sender);
	void onRight(cocos2d::CCObject* sender);

	// read directly by GaragePage::init
	BoomScrollLayer* m_scrollLayer; // 0xe8

protected:
	cocos2d::CCArray* m_pages; // 0xec, ListButtonPages
	CC_SYNTHESIZE(ListButtonBarDelegate*, m_delegate, Delegate); // 0xf0
};

#endif
