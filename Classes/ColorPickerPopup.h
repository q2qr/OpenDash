#ifndef __GeometryDash__ColorPickerPopup__
#define __GeometryDash__ColorPickerPopup__

#include "cocos2d.h"
#include "cocos-ext.h"
#include "FLAlertLayer.h"

class ColorPickerPopup;
class CCMenuItemToggler;

class ColorPickerDelegate {
public:
	virtual void colorPickerClosed(ColorPickerPopup* popup) {}
};

// size 0x1c4 (operator new in ColorPickerPopup::create @0x215ca0)
class ColorPickerPopup : public FLAlertLayer {
public:
	ColorPickerPopup();
	virtual ~ColorPickerPopup();
	// init stores custom -> m_custom, custom2 -> m_custom2 and calls setTag(tag);
	// tag 4 (tint objects) also gets the "Use Blending" toggle
	static ColorPickerPopup* create(int tag, int custom, int custom2);
	bool init(int tag, int custom, int custom2);
	virtual void keyBackClicked();
	virtual void show();

	void closeColorSelect(cocos2d::CCObject* sender);
	CCMenuItemToggler* createToggleButton(std::string label, cocos2d::SEL_MenuHandler selector, bool toggled, cocos2d::CCMenu* menu, cocos2d::CCPoint pos);
	cocos2d::ccColor3B getColorValue();
	void onCopy(cocos2d::CCObject* sender);
	void onPaste(cocos2d::CCObject* sender);
	void onPlayerColor1(cocos2d::CCObject* sender);
	void onPlayerColor2(cocos2d::CCObject* sender);
	void onToggleTintMode(cocos2d::CCObject* sender);
	void selectColor(cocos2d::ccColor3B color);

	CCMenuItemToggler* m_playerColor1Toggle; // 0x1a4
	CCMenuItemToggler* m_playerColor2Toggle; // 0x1a8
	cocos2d::extension::CCControlColourPicker* m_colorPicker; // 0x1ac
	bool m_unk1b0; // 0x1b0 TODO: only zeroed by the (inlined) ctor, never read in 1.71
	int m_unk1b4; // 0x1b4 TODO: only zeroed by the (inlined) ctor, never read in 1.71
	// declaration order = vtable order (0x27c..0x288)
	CC_SYNTHESIZE(ColorPickerDelegate*, m_delegate, Delegate); // 0x1b8
	CC_SYNTHESIZE_READONLY(int, m_custom, Custom); // 0x1bc (0 = own color, 1/2 = player color 1/2)
	CC_SYNTHESIZE_READONLY(int, m_custom2, Custom2); // 0x1c0 (1 = "Use Blending" on)
};

#endif /* defined(__GeometryDash__ColorPickerPopup__) */
