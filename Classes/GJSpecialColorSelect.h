#ifndef __GeometryDash__GJSpecialColorSelect__
#define __GeometryDash__GJSpecialColorSelect__

#include "cocos2d.h"
#include "FLAlertLayer.h"

class GJSpecialColorSelect;
class ButtonSprite;

class GJSpecialColorSelectDelegate {
public:
	virtual void colorSelectClosed(GJSpecialColorSelect* select, int colorID) {}
};

// 2.011: sizeof 0x1d4 (operator new in GJSpecialColorSelect::create @0x402500). Picks one of the
// special color channels (BG, G1, G2, Line, Obj, 3DL, P1, P2) as a trigger's target / copy color.
class GJSpecialColorSelect : public FLAlertLayer {
public:
	GJSpecialColorSelect();
	virtual ~GJSpecialColorSelect();
	static GJSpecialColorSelect* create(int colorID, GJSpecialColorSelectDelegate* delegate);
	bool init(int colorID, GJSpecialColorSelectDelegate* delegate);
	virtual void keyBackClicked();

	static const char* textForColorIdx(int colorIdx);
	ButtonSprite* getButtonByTag(int tag);
	void highlightSelected(ButtonSprite* button);
	void onClose(cocos2d::CCObject* sender);
	void onSelectColor(cocos2d::CCObject* sender);

	GJSpecialColorSelectDelegate* m_delegate; // 0x1c8
	int m_colorID; // 0x1cc
	cocos2d::CCArray* m_buttons; // 0x1d0 (retained, ButtonSprite tagged with their color index)
};

#endif
