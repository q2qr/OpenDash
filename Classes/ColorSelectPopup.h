#ifndef __GeometryDash__ColorSelectPopup__
#define __GeometryDash__ColorSelectPopup__

#include "cocos2d.h"
#include "cocos-ext.h"
#include "FLAlertLayer.h"
#include "GameObject.h"

class ColorSelectPopup;
class Slider;
class SliderThumb;

class ColorSelectDelegate {
public:
	virtual void colorSelectClosed(ColorSelectPopup* popup) {}
};

// 1.3: size 0x1e8 (operator new in ColorSelectPopup::create @0x16e758); offsets below are the 1.3 ones
class ColorSelectPopup : public FLAlertLayer {
public:
	ColorSelectPopup();
	virtual ~ColorSelectPopup();
	static ColorSelectPopup* create(GameObject* obj);
	bool init(GameObject* obj);
	virtual void keyBackClicked();
	virtual void show();

	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void closeColorSelect(cocos2d::CCObject* = nullptr);
	cocos2d::ccColor3B getColorValue();
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onCopy(cocos2d::CCObject* = nullptr);
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onPaste(cocos2d::CCObject* = nullptr);
	void selectColor(cocos2d::ccColor3B color);
	void sliderChanged(SliderThumb* thumb);
	void updateDurLabel();

	cocos2d::extension::CCControlColourPicker* m_colorPicker; // 0x1cc
	bool m_unk1a8; // 0x1d0 TODO: only zeroed by the memset in create, no other use in ColorSelectPopup
	cocos2d::CCLabelBMFont* m_durLabel; // 0x1d4
	Slider* m_durSlider; // 0x1d8
	GameObject* m_targetObject; // 0x1dc (retained)
	CC_SYNTHESIZE(ColorSelectDelegate*, m_delegate, Delegate); // 0x1e0
	CC_SYNTHESIZE_READONLY(float, m_duration, Duration); // 0x1e4
};

#endif /* defined(__GeometryDash__ColorSelectPopup__) */
