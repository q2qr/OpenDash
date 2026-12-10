#ifndef __GeometryDash__SetupOpacityPopup__
#define __GeometryDash__SetupOpacityPopup__

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "RT_COCOS/CCMenuItemToggler.h"
#include "RT_COCOS/CCTextInputNode.h"

class EffectGameObject;
class Slider;

// 2.011: sizeof 0x204 (operator new in SetupOpacityPopup::create @0x404270). Edits an alpha trigger
// (one EffectGameObject or several): target group ID, fade time, opacity, touch / spawn triggered.
// vptrs: TextInputDelegate 0x1c8
class SetupOpacityPopup : public FLAlertLayer, public TextInputDelegate {
public:
	SetupOpacityPopup();
	virtual ~SetupOpacityPopup();
	static SetupOpacityPopup* create(EffectGameObject* target, cocos2d::CCArray* targets);
	bool init(EffectGameObject* target, cocos2d::CCArray* targets);
	virtual void keyBackClicked();
	virtual void show();

	// declaration order = vtable order (0x2b4..0x2c0)
	virtual void textInputClosed(CCTextInputNode* input);
	virtual void textChanged(CCTextInputNode* input);
	virtual void textInputShouldOffset(CCTextInputNode* input, float offset);
	virtual void textInputReturn(CCTextInputNode* input);

	void determineStartValues();
	void onClose(cocos2d::CCObject* sender);
	void onSpawnedByTrigger(cocos2d::CCObject* sender);
	void onTargetIDArrow(cocos2d::CCObject* sender);
	void onTouchTriggered(cocos2d::CCObject* sender);
	void sliderChanged(cocos2d::CCObject* sender);
	void updateDurLabel();
	void updateDuration();
	void updateEditorLabel();
	void updateOpacity();
	void updateOpacityLabel();
	void updateSpawnedByTrigger();
	void updateTargetID();
	void updateTextInputLabel();
	void updateTouchTriggered();

	EffectGameObject* m_targetObject; // 0x1cc (retained)
	cocos2d::CCArray* m_targetObjects; // 0x1d0 (retained)
	CCTextInputNode* m_targetIDInput; // 0x1d4
	cocos2d::CCLabelBMFont* m_durLabel; // 0x1d8
	cocos2d::CCLabelBMFont* m_opacityLabel; // 0x1dc
	Slider* m_durSlider; // 0x1e0 (thumb tag 1)
	Slider* m_opacitySlider; // 0x1e4 (thumb tag 2)
	bool m_touchTriggered; // 0x1e8
	float m_opacity; // 0x1ec
	float m_duration; // 0x1f0
	int m_targetGroupID; // 0x1f4 (several triggers with different IDs: 0)
	bool m_spawnedByTrigger; // 0x1f8
	bool m_disableTextDelegate; // 0x1f9 (textChanged ignores input while set)
	CCMenuItemToggler* m_touchTriggerToggle; // 0x1fc
	CCMenuItemToggler* m_spawnTriggerToggle; // 0x200
};

#endif
