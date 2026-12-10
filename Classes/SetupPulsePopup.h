#ifndef __GeometryDash__SetupPulsePopup__
#define __GeometryDash__SetupPulsePopup__

#include "cocos2d.h"
#include "cocos-ext.h"
#include "FLAlertLayer.h"
#include "RT_COCOS/CCMenuItemToggler.h"
#include "RT_COCOS/CCTextInputNode.h"
#include "GJSpecialColorSelect.h"

class EffectGameObject;
class ConfigureHSVWidget;
class Slider;
class CCMenuItemSpriteExtra;

// 2.011: sizeof 0x290 (operator new in SetupPulsePopup::create @0x40ed60). Edits a pulse trigger
// (one EffectGameObject or several): fade in / hold / fade out, color or HSV mode, channel or group target.
// vptrs: extension::ColorPickerDelegate 0x1c8, TextInputDelegate 0x1cc, GJSpecialColorSelectDelegate 0x1d0
class SetupPulsePopup : public FLAlertLayer, public cocos2d::extension::ColorPickerDelegate,
	public TextInputDelegate, public GJSpecialColorSelectDelegate {
public:
	SetupPulsePopup();
	virtual ~SetupPulsePopup();
	static SetupPulsePopup* create(EffectGameObject* target, cocos2d::CCArray* targets);
	bool init(EffectGameObject* target, cocos2d::CCArray* targets);
	virtual void keyBackClicked();
	virtual void show();

	// declaration order = vtable order (0x2b4..0x2cc)
	virtual void colorValueChanged(cocos2d::ccColor3B color);
	virtual void textInputOpened(CCTextInputNode* input);
	virtual void textInputClosed(CCTextInputNode* input);
	virtual void textChanged(CCTextInputNode* input);
	virtual void colorSelectClosed(GJSpecialColorSelect* select, int colorID);
	virtual void textInputShouldOffset(CCTextInputNode* input, float offset);
	virtual void textInputReturn(CCTextInputNode* input);

	void closeColorSelect(cocos2d::CCObject* sender);
	void determineStartValues();
	cocos2d::ccColor3B getColorValue();
	void onCopy(cocos2d::CCObject* sender);
	void onGroupMainOnly(cocos2d::CCObject* sender);
	void onGroupSecondaryOnly(cocos2d::CCObject* sender);
	void onPaste(cocos2d::CCObject* sender);
	void onSelectPulseMode(cocos2d::CCObject* sender);
	void onSelectSpecialColor(cocos2d::CCObject* sender);
	void onSelectSpecialTargetID(cocos2d::CCObject* sender);
	void onSelectTargetMode(cocos2d::CCObject* sender);
	void onSpawnedByTrigger(cocos2d::CCObject* sender);
	void onTouchTriggered(cocos2d::CCObject* sender);
	void onUpdateCopyColor(cocos2d::CCObject* sender);
	void onUpdateCustomColor(cocos2d::CCObject* sender);
	void selectColor(cocos2d::ccColor3B color);
	void sliderChanged(cocos2d::CCObject* sender);
	void updateColorValue();
	void updateCopyColor();
	void updateCopyColorTextInputLabel();
	void updateEditorLabel();
	void updateFadeInLabel(bool forceDecimal);
	void updateFadeInTime();
	void updateFadeOutLabel(bool forceDecimal);
	void updateFadeOutTime();
	void updateGroupMainOnly();
	void updateGroupSecondaryOnly();
	void updateHSVValue();
	void updateHoldLabel(bool forceDecimal);
	void updateHoldTime();
	void updatePulseMode();
	void updatePulseTargetType();
	void updateSpawnedByTrigger();
	void updateTargetID();
	void updateTextInputLabel();
	void updateTouchTriggered();

	cocos2d::extension::CCControlColourPicker* m_colorPicker; // 0x1d4
	bool m_unk1d8; // 0x1d8 (TODO: only zeroed by create in 2.011)
	cocos2d::CCArray* m_colorNodes; // 0x1dc (retained; shown in color mode)
	cocos2d::CCArray* m_hsvNodes; // 0x1e0 (retained; shown in HSV mode)
	EffectGameObject* m_targetObject; // 0x1e4 (retained)
	cocos2d::CCArray* m_targetObjects; // 0x1e8 (retained)
	Slider* m_fadeInSlider; // 0x1ec (thumb tag 1)
	Slider* m_holdSlider; // 0x1f0 (thumb tag 2)
	Slider* m_fadeOutSlider; // 0x1f4 (thumb tag 3)
	CCMenuItemSpriteExtra* m_channelButton; // 0x1f8 (target type tag 0)
	CCMenuItemSpriteExtra* m_groupButton; // 0x1fc (target type tag 1)
	cocos2d::CCLabelBMFont* m_targetIDLabel; // 0x200
	cocos2d::ccColor3B m_originalColor; // 0x204 (picker color when shown)
	cocos2d::CCSprite* m_currentColorSprite; // 0x208
	cocos2d::CCSprite* m_originalColorSprite; // 0x20c
	cocos2d::ccColor3B m_color; // 0x210
	CCMenuItemSpriteExtra* m_colorModeButton; // 0x214 (pulse mode tag 0)
	CCMenuItemSpriteExtra* m_hsvModeButton; // 0x218 (pulse mode tag 1)
	ConfigureHSVWidget* m_hsvWidget; // 0x21c
	CCMenuItemSpriteExtra* m_specialTargetButton; // 0x220 (channel target only)
	CCTextInputNode* m_fadeInInput; // 0x224 (tag 8)
	CCTextInputNode* m_holdInput; // 0x228 (tag 9)
	CCTextInputNode* m_fadeOutInput; // 0x22c (tag 10)
	CCTextInputNode* m_targetIDInput; // 0x230 (tag 4)
	CCTextInputNode* m_copyColorInput; // 0x234 (tag 5)
	bool m_disableTextDelegate; // 0x238 (textChanged ignores input while set)
	CCMenuItemToggler* m_touchTriggerToggle; // 0x23c
	CCMenuItemToggler* m_spawnTriggerToggle; // 0x240
	bool m_touchTriggered; // 0x244
	bool m_spawnedByTrigger; // 0x245
	CCMenuItemToggler* m_mainOnlyToggle; // 0x248 (group target only)
	CCMenuItemToggler* m_detailOnlyToggle; // 0x24c (group target only)
	cocos2d::CCNode* m_mainOnlyLabel; // 0x250 (m_internalLayer child tag 1100)
	cocos2d::CCNode* m_detailOnlyLabel; // 0x254 (m_internalLayer child tag 1200)
	bool m_groupMainOnly; // 0x258
	bool m_groupSecondaryOnly; // 0x259
	int m_targetID; // 0x25c (channel or group; > 999 = special channel)
	int m_copyColorID; // 0x260 (HSV base channel; > 999 = special channel)
	bool m_ignoreColorChange; // 0x264 (set while init / show run: updateColorValue does nothing)
	float m_fadeInTime; // 0x268 (-0.1 = mixed)
	float m_holdTime; // 0x26c (-0.1 = mixed)
	float m_fadeOutTime; // 0x270 (-0.1 = mixed)
	int m_pulseMode; // 0x274 (0 color, 1 HSV, -1 mixed)
	int m_pulseTargetType; // 0x278 (0 channel, 1 group, -1 mixed)
	bool m_isInitializing; // 0x27c (set while init runs: the mode buttons don't write to the triggers)
	cocos2d::ccHSVValue m_hsvValue; // 0x280
};

#endif /* defined(__GeometryDash__SetupPulsePopup__) */
