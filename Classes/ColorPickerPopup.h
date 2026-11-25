#ifndef __GeometryDash__ColorPickerPopup__
#define __GeometryDash__ColorPickerPopup__

#include "cocos2d.h"
#include "cocos-ext.h"
#include "FLAlertLayer.h"

class ColorPickerPopup;

class ColorPickerDelegate {
public:
	virtual void colorPickerClosed(ColorPickerPopup* popup) {}
};

// 1.3: size 0x1dc (operator new in ColorPickerPopup::create @0x16eb14); offsets below are the 1.3 ones
class ColorPickerPopup : public FLAlertLayer {
public:
	ColorPickerPopup();
	virtual ~ColorPickerPopup();
	static ColorPickerPopup* create();
	virtual bool init(); // 1.3: overrides the CCLayer::init vtable slot (create calls it virtually)
	virtual void show();
	virtual void keyBackClicked();

	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void closeColorSelect(cocos2d::CCObject* = nullptr);
	cocos2d::ccColor3B getColorValue();
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onCopy(cocos2d::CCObject* = nullptr);
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onPaste(cocos2d::CCObject* = nullptr);
	void selectColor(cocos2d::ccColor3B color);

	cocos2d::extension::CCControlColourPicker* m_colorPicker; // 0x1cc
	bool m_unk1b0; // 0x1d0 TODO: only zeroed by the memset in create, never read in 1.3
	int m_unk1b4; // 0x1d4 TODO: only zeroed by the memset in create, never read in 1.3
	CC_SYNTHESIZE(ColorPickerDelegate*, m_delegate, Delegate); // 0x1d8
};

#endif /* defined(__GeometryDash__ColorPickerPopup__) */
