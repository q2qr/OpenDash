#ifndef __GeometryDash__HSVWidgetPopup__
#define __GeometryDash__HSVWidgetPopup__

#include "cocos2d.h"
#include "FLAlertLayer.h"

class HSVWidgetPopup;
class ConfigureHSVWidget;

class HSVWidgetPopupDelegate {
public:
	virtual void hsvPopupClosed(HSVWidgetPopup* popup, cocos2d::ccHSVValue hsv) {}
};

// 2.011: sizeof 0x1d0 (operator new in HSVWidgetPopup::create @0x3fbdf0)
class HSVWidgetPopup : public FLAlertLayer {
public:
	HSVWidgetPopup();
	virtual ~HSVWidgetPopup();
	static HSVWidgetPopup* create(cocos2d::ccHSVValue hsv, HSVWidgetPopupDelegate* delegate, std::string title);
	bool init(cocos2d::ccHSVValue hsv, HSVWidgetPopupDelegate* delegate, std::string title);
	virtual void keyBackClicked();

	void onClose(cocos2d::CCObject* sender);

	ConfigureHSVWidget* m_widget; // 0x1c8
	HSVWidgetPopupDelegate* m_delegate; // 0x1cc
};

#endif
