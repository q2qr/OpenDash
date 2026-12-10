#ifndef __GeometryDash__EditButtonBar__
#define __GeometryDash__EditButtonBar__

#include "cocos2d.h"
#include "BoomScrollLayer.h"

// 2.011: size 0x104 (operator new in EditButtonBar::create @0x321370; ctor inlined there)
// pages a list of buttons into ButtonPages (buttonsPerRow * rows per page) inside a BoomScrollLayer
class EditButtonBar : public cocos2d::CCNode {
public:
	EditButtonBar() : m_buttonArray(NULL), m_scrollLayer(NULL), m_pages(NULL) {}
	virtual ~EditButtonBar();
	static EditButtonBar* create(cocos2d::CCArray* buttons, cocos2d::CCPoint pos, int tab, bool createItems, int buttonsPerRow, int rows);
	bool init(cocos2d::CCArray* buttons, cocos2d::CCPoint pos, int tab, bool createItems, int buttonsPerRow, int rows);
	void loadFromItems(cocos2d::CCArray* items, int buttonsPerRow, int rows, bool keepPage);
	void reloadItems(int buttonsPerRow, int rows);

	int getPage();
	void goToPage(int page);
	void onLeft(cocos2d::CCObject* sender);
	void onRight(cocos2d::CCObject* sender);

	cocos2d::CCPoint m_position; // 0xe8
	int m_tab; // 0xf0
	bool m_createItems; // 0xf4
	cocos2d::CCArray* m_buttonArray; // 0xf8 (retained)
	BoomScrollLayer* m_scrollLayer; // 0xfc
	cocos2d::CCArray* m_pages; // 0x100 (ButtonPages, retained)
};

#endif /* defined(__GeometryDash__EditButtonBar__) */
