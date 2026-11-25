#ifndef __GeometryDash__EditButtonBar__
#define __GeometryDash__EditButtonBar__

#include "cocos2d.h"
#include "BoomScrollLayer.h"

// 1.3: size 0x130 (operator new in EditButtonBar::create @0x16da9c; ctor inlined there)
// pages a list of buttons into ButtonPages (12 per page) inside a BoomScrollLayer
class EditButtonBar : public cocos2d::CCNode {
public:
	EditButtonBar() : m_scrollLayer(NULL), m_pages(NULL) {}
	virtual ~EditButtonBar();
	static EditButtonBar* create(cocos2d::CCArray* buttons, cocos2d::CCPoint pos);
	bool init(cocos2d::CCArray* buttons, cocos2d::CCPoint pos);

	// Win32 port: the binary has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onLeft(cocos2d::CCObject* = nullptr);
	void onRight(cocos2d::CCObject* = nullptr); // Win32 port: see onLeft

	BoomScrollLayer* m_scrollLayer; // 0x128 (1.3)
	cocos2d::CCArray* m_pages; // 0x12c (ButtonPages, retained)
};

#endif /* defined(__GeometryDash__EditButtonBar__) */
