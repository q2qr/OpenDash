#ifndef __GeometryDash__ConfigureHSVWidget__
#define __GeometryDash__ConfigureHSVWidget__

#include "cocos2d.h"

class Slider;

// 2.011: sizeof 0x114 (operator new in ConfigureHSVWidget::create @0x3fb8c0). Hue / saturation /
// brightness sliders with the two "absolute" toggles; HSVWidgetPopup and SetupPulsePopup use it.
class ConfigureHSVWidget : public cocos2d::CCNode {
public:
	ConfigureHSVWidget();
	virtual ~ConfigureHSVWidget();
	static ConfigureHSVWidget* create(cocos2d::ccHSVValue hsv, bool hideBG);
	bool init(cocos2d::ccHSVValue hsv, bool hideBG);

	void onResetHSV(cocos2d::CCObject* sender);
	void onToggleSConst(cocos2d::CCObject* sender);
	void onToggleVConst(cocos2d::CCObject* sender);
	void sliderChanged(cocos2d::CCObject* sender);
	void updateLabels();

	cocos2d::CCLabelBMFont* m_hueLabel; // 0xe8
	cocos2d::CCLabelBMFont* m_saturationLabel; // 0xec
	cocos2d::CCLabelBMFont* m_brightnessLabel; // 0xf0
	Slider* m_hueSlider; // 0xf4 (thumb tag 1)
	Slider* m_saturationSlider; // 0xf8 (thumb tag 2)
	Slider* m_brightnessSlider; // 0xfc (thumb tag 3)

	// declaration order = vtable order (0x1b0, 0x1b4)
	CC_SYNTHESIZE_READONLY(cocos2d::ccHSVValue, m_hsvValue, HSVVal); // 0x100
	CC_SYNTHESIZE_READONLY(bool, m_isMixed, IsMixed); // 0x110 (init got hue -0.001: several objects with different values)
};

#endif
