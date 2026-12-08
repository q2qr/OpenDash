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

// 1.93: size 0x1f8 (operator new in ColorSelectPopup::create @0x2878d0). Also replaces 1.8's ColorPickerPopup:
// without a target object it edits a level colour (tag/custom/custom2), read back by the delegate.
// extension::ColorPickerDelegate vptr at 0x1bc
class ColorSelectPopup : public FLAlertLayer, public cocos2d::extension::ColorPickerDelegate {
public:
	ColorSelectPopup();
	virtual ~ColorSelectPopup();
	static ColorSelectPopup* create(GameObject* obj);
	static ColorSelectPopup* create(int tag, int custom, int custom2);
	static ColorSelectPopup* create(GameObject* obj, int tag, int custom, int custom2);
	bool init(GameObject* obj, int tag, int custom, int custom2);
	virtual void keyBackClicked();
	virtual void show();
	// declaration order = vtable order (0x294..0x2a8)
	virtual void colorValueChanged(cocos2d::ccColor3B color);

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

	cocos2d::extension::CCControlColourPicker* m_colorPicker; // 0x1c0
	bool m_unk1c4; // 0x1c4 TODO: only zeroed in the ctor, no other use in ColorSelectPopup
	cocos2d::CCLabelBMFont* m_durLabel; // 0x1c8 (only with a target object)
	Slider* m_durSlider; // 0x1cc (only with a target object)
	GameObject* m_targetObject; // 0x1d0 (retained; NULL when editing a level colour)
	CCMenuItemToggler* m_playerColor1Toggle; // 0x1d4
	CCMenuItemToggler* m_playerColor2Toggle; // 0x1d8
	cocos2d::ccColor3B m_originalColor; // 0x1dc (picker colour when shown)
	cocos2d::CCSprite* m_currentColorSprite; // 0x1e0
	cocos2d::CCSprite* m_originalColorSprite; // 0x1e4
	CC_SYNTHESIZE(ColorSelectDelegate*, m_delegate, Delegate); // 0x1e8
	CC_SYNTHESIZE_READONLY(float, m_duration, Duration); // 0x1ec
	CC_SYNTHESIZE_READONLY(int, m_custom, Custom); // 0x1f0 (0 = own colour, 1/2 = player colour 1/2)
	CC_SYNTHESIZE_READONLY(int, m_custom2, Custom2); // 0x1f4 (1 = "Use Blending" on)
};

#endif /* defined(__GeometryDash__ColorSelectPopup__) */
