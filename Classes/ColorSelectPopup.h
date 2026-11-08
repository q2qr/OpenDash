#ifndef __GeometryDash__ColorSelectPopup__
#define __GeometryDash__ColorSelectPopup__

#include "cocos2d.h"
#include "cocos-ext.h"
#include "FLAlertLayer.h"
#include "GameObject.h"
#include "RT_COCOS/CCMenuItemToggler.h"

class ColorSelectPopup;
class Slider;

class ColorSelectDelegate {
public:
	virtual void colorSelectClosed(ColorSelectPopup* popup) {}
};

// size 0x1c8
class ColorSelectPopup : public FLAlertLayer {
public:
	ColorSelectPopup();
	virtual ~ColorSelectPopup();
	static ColorSelectPopup* create(GameObject* obj);
	bool init(GameObject* obj);
	virtual void keyBackClicked();
	virtual void show();

	void closeColorSelect(cocos2d::CCObject* sender);
	CCMenuItemToggler* createToggleButton(std::string label, cocos2d::SEL_MenuHandler selector, bool toggled, cocos2d::CCMenu* menu, cocos2d::CCPoint pos);
	cocos2d::ccColor3B getColorValue();
	void onCopy(cocos2d::CCObject* sender);
	void onPaste(cocos2d::CCObject* sender);
	void onPlayerColor1(cocos2d::CCObject* sender);
	void onPlayerColor2(cocos2d::CCObject* sender);
	void onTintGround(cocos2d::CCObject* sender);
	void onToggleTintMode(cocos2d::CCObject* sender);
	void onTouchTriggered(cocos2d::CCObject* sender);
	void selectColor(cocos2d::ccColor3B color);
	void sliderChanged(cocos2d::CCObject* sender);
	void updateDurLabel();

	cocos2d::extension::CCControlColourPicker* m_colorPicker; // 0x1a4
	bool m_unk1a8; // 0x1a8 TODO: only zeroed in the ctor, no other use in ColorSelectPopup
	cocos2d::CCLabelBMFont* m_durLabel; // 0x1ac
	Slider* m_durSlider; // 0x1b0
	GameObject* m_targetObject; // 0x1b4 (retained)
	CCMenuItemToggler* m_playerColor1Toggle; // 0x1b8
	CCMenuItemToggler* m_playerColor2Toggle; // 0x1bc
	CC_SYNTHESIZE(ColorSelectDelegate*, m_delegate, Delegate); // 0x1c0
	CC_SYNTHESIZE_READONLY(float, m_duration, Duration); // 0x1c4
};

#endif /* defined(__GeometryDash__ColorSelectPopup__) */
