#ifndef __GeometryDash__EditButtonBar__
#define __GeometryDash__EditButtonBar__

#include "cocos2d.h"
#include "BoomScrollLayer.h"

// size 0xf0 (operator new in EditButtonBar::create @0x2131e0; ctor inlined there)
// pages a list of buttons into ButtonPages (12 per page) inside a BoomScrollLayer
class EditButtonBar : public cocos2d::CCNode {
public:
	EditButtonBar() : m_scrollLayer(NULL), m_pages(NULL) {}
	virtual ~EditButtonBar();
	static EditButtonBar* create(cocos2d::CCArray* buttons, cocos2d::CCPoint pos, int tab, bool createItems);
	bool init(cocos2d::CCArray* buttons, cocos2d::CCPoint pos, int tab, bool createItems);

	int getPage();
	void goToPage(int page);
	void onLeft(cocos2d::CCObject* sender);
	void onRight(cocos2d::CCObject* sender);

	BoomScrollLayer* m_scrollLayer; // 0xe8
	cocos2d::CCArray* m_pages; // 0xec (ButtonPages, retained)
};

#endif /* defined(__GeometryDash__EditButtonBar__) */
