#ifndef __GeometryDash__ColorSelectPopup__
#define __GeometryDash__ColorSelectPopup__

#include "cocos2d.h"
#include "cocos-ext.h"
#include "FLAlertLayer.h"
#include "RT_COCOS/CCMenuItemToggler.h"
#include "RT_COCOS/CCTextInputNode.h"
#include "GJSpecialColorSelect.h"

class ColorSelectPopup;
class EffectGameObject;
class ColorAction;
class ConfigureHSVWidget;
class Slider;

class ColorSelectDelegate {
public:
	virtual void colorSelectClosed(ColorSelectPopup* popup) {}
};

// 2.011: sizeof 0x274 (operator new in ColorSelectPopup::create @0x326830). Edits a color trigger
// (one EffectGameObject or several), or a level color channel (ColorAction) without a trigger.
// vptrs: extension::ColorPickerDelegate 0x1c8, TextInputDelegate 0x1cc, GJSpecialColorSelectDelegate 0x1d0
class ColorSelectPopup : public FLAlertLayer, public cocos2d::extension::ColorPickerDelegate,
	public TextInputDelegate, public GJSpecialColorSelectDelegate {
public:
	ColorSelectPopup();
	virtual ~ColorSelectPopup();
	static ColorSelectPopup* create(EffectGameObject* target, cocos2d::CCArray* targets, ColorAction* action);
	static ColorSelectPopup* create(EffectGameObject* target, cocos2d::CCArray* targets);
	static ColorSelectPopup* create(ColorAction* action);
	bool init(EffectGameObject* target, cocos2d::CCArray* targets, ColorAction* action);
	virtual void keyBackClicked();
	virtual void show();

	// declaration order = vtable order (0x2b4..0x2e4)
	virtual void colorValueChanged(cocos2d::ccColor3B color);
	virtual void textInputClosed(CCTextInputNode* input);
	virtual void textChanged(CCTextInputNode* input);
	virtual void colorSelectClosed(GJSpecialColorSelect* select, int colorID);
	virtual void textInputShouldOffset(CCTextInputNode* input, float offset);
	virtual void textInputReturn(CCTextInputNode* input);
	CC_SYNTHESIZE(ColorSelectDelegate*, m_delegate, Delegate); // 0x208
	CC_SYNTHESIZE_READONLY(float, m_duration, Duration); // 0x20c
	CC_SYNTHESIZE_READONLY(int, m_custom, Custom); // 0x210 (copy player color: 0 none, 1 / 2 = P1 / P2, -1 mixed)
	CC_SYNTHESIZE_READONLY(int, m_custom2, Custom2); // 0x214 (1 = blending)
	CC_SYNTHESIZE_READONLY(float, m_targetOpacity, TargetOpacity); // 0x218
	CC_SYNTHESIZE_READONLY(ColorAction*, m_colorAction, Action); // 0x21c (retained)

	void closeColorSelect(cocos2d::CCObject* sender);
	CCMenuItemToggler* createToggleButton(std::string label, cocos2d::SEL_MenuHandler selector, bool toggled, cocos2d::CCMenu* menu, cocos2d::CCPoint pos);
	void determineStartValues();
	cocos2d::ccColor3B getColorValue();
	void onCopy(cocos2d::CCObject* sender);
	void onCopyOpacity(cocos2d::CCObject* sender);
	void onPaste(cocos2d::CCObject* sender);
	void onPlayerColor1(cocos2d::CCObject* sender);
	void onPlayerColor2(cocos2d::CCObject* sender);
	void onSelectSpecialColor(cocos2d::CCObject* sender);
	void onSpawnedByTrigger(cocos2d::CCObject* sender);
	void onTintGround(cocos2d::CCObject* sender);
	void onToggleHSVMode(cocos2d::CCObject* sender);
	void onToggleTintMode(cocos2d::CCObject* sender);
	void onTouchTriggered(cocos2d::CCObject* sender);
	void onUpdateCopyColor(cocos2d::CCObject* sender);
	void onUpdateCustomColor(cocos2d::CCObject* sender);
	void selectColor(cocos2d::ccColor3B color);
	void sliderChanged(cocos2d::CCObject* sender);
	void updateColorValue();
	void updateCopyColor();
	void updateCopyColorTextInputLabel();
	void updateCustomColorIdx();
	void updateDuration();
	void updateDurLabel();
	void updateEditorLabel();
	void updateHSVMode();
	void updateHSVValue();
	void updateOpacity();
	void updateOpacityLabel();
	void updateSpawnedByTrigger();
	void updateTextInputLabel();
	void updateTouchTriggered();

	cocos2d::extension::CCControlColourPicker* m_colorPicker; // 0x1d4
	bool m_unk1d8; // 0x1d8 (TODO: only zeroed by create in 2.011)
	cocos2d::CCLabelBMFont* m_opacityLabel; // 0x1dc
	Slider* m_durSlider; // 0x1e0 (thumb tag 1)
	Slider* m_opacitySlider; // 0x1e4 (thumb tag 2)
	EffectGameObject* m_targetObject; // 0x1e8 (retained)
	cocos2d::CCArray* m_targetObjects; // 0x1ec (retained)
	CCMenuItemToggler* m_playerColor1Toggle; // 0x1f0
	CCMenuItemToggler* m_playerColor2Toggle; // 0x1f4
	cocos2d::ccColor3B m_originalColor; // 0x1f8 (picker color when shown)
	cocos2d::CCSprite* m_currentColorSprite; // 0x1fc
	cocos2d::CCSprite* m_originalColorSprite; // 0x200
	cocos2d::ccColor3B m_color; // 0x204
	CCTextInputNode* m_customColorInput; // 0x220 (tag 3; color triggers only)
	bool m_disableTextDelegate; // 0x224 (textChanged ignores input while set)
	bool m_touchTriggered; // 0x225
	bool m_isBGTrigger; // 0x226 (object key 29: shows "Tint Ground")
	bool m_tintGround; // 0x227
	bool m_showOpacity; // 0x228 (object keys 744 / 899 / 915, or channels 1..999 / 1002 / 1003)
	bool m_isColorTrigger; // 0x229 (object key 899: shows "Color ID")
	int m_targetColorID; // 0x22c (custom color index of the triggers)
	bool m_ignoreColorChange; // 0x230 (set while init / show run: updateColorValue does nothing)
	int m_copyColorIdx; // 0x234
	bool m_copyOpacity; // 0x238
	ConfigureHSVWidget* m_hsvWidget; // 0x23c
	cocos2d::ccHSVValue m_hsvValue; // 0x240
	cocos2d::CCArray* m_colorNodes; // 0x250 (retained; hidden in copy color mode)
	cocos2d::CCArray* m_copyColorNodes; // 0x254 (retained; shown in copy color mode)
	CCTextInputNode* m_copyColorInput; // 0x258 (tag 4)
	CCTextInputNode* m_durInput; // 0x25c (tag 5)
	CCMenuItemToggler* m_touchTriggerToggle; // 0x260
	CCMenuItemToggler* m_spawnTriggerToggle; // 0x264
	bool m_spawnedByTrigger; // 0x270
	bool m_copyColor; // 0x271 (copy color mode)
};

#endif /* defined(__GeometryDash__ColorSelectPopup__) */
