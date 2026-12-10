#ifndef __GeometryDash__GJMoveCommandLayer__
#define __GeometryDash__GJMoveCommandLayer__

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "RT_COCOS/CCMenuItemToggler.h"
#include "RT_COCOS/CCTextInputNode.h"

class EffectGameObject;
class Slider;

// 2.011: sizeof 0x218 (operator new in GJMoveCommandLayer::create @0x4005b0). Edits a move trigger
// (one EffectGameObject or several): move X / Y, move time, easing, lock to player X / Y, target group,
// touch / spawn triggered. -99999 marks a value that differs between several triggers ("Mixed").
// vptrs: TextInputDelegate 0x1c8
class GJMoveCommandLayer : public FLAlertLayer, public TextInputDelegate {
public:
	GJMoveCommandLayer();
	virtual ~GJMoveCommandLayer();
	static GJMoveCommandLayer* create(EffectGameObject* target, cocos2d::CCArray* targets);
	bool init(EffectGameObject* target, cocos2d::CCArray* targets);
	virtual void keyBackClicked();

	// declaration order = vtable order
	virtual void textInputClosed(CCTextInputNode* input);
	virtual void textChanged(CCTextInputNode* input);
	virtual void textInputShouldOffset(CCTextInputNode* input, float offset);
	virtual void textInputReturn(CCTextInputNode* input);

	void determineStartValues();
	void onClose(cocos2d::CCObject* sender);
	void onEasing(cocos2d::CCObject* sender);
	void onLockPlayerX(cocos2d::CCObject* sender);
	void onLockPlayerY(cocos2d::CCObject* sender);
	void onSpawnedByTrigger(cocos2d::CCObject* sender);
	void onTouchTriggered(cocos2d::CCObject* sender);
	void onUpdateGroupID(cocos2d::CCObject* sender);
	int posFromSliderValue(float value);
	float sliderValueFromPos(int pos);
	void sliderChanged(cocos2d::CCObject* sender);
	void sliderXChanged(cocos2d::CCObject* sender);
	void sliderYChanged(cocos2d::CCObject* sender);
	void updateDurLabel(bool forceDecimals);
	void updateDuration();
	void updateEasingLabel();
	void updateEditorLabel();
	void updateMoveCommandEasing();
	void updateMoveCommandPosX();
	void updateMoveCommandPosY();
	void updateSpawnedByTrigger();
	void updateTargetGroupID();
	void updateTextInputLabel();
	void updateTouchTriggered();
	void updateValueXLabel();
	void updateValueYLabel();

	cocos2d::CCArray* m_targetObjects; // 0x1cc (retained)
	EffectGameObject* m_targetObject; // 0x1d0 (retained)
	CCTextInputNode* m_durationInput; // 0x1d4 (tag 3)
	Slider* m_durationSlider; // 0x1d8
	float m_duration; // 0x1dc
	cocos2d::CCLabelBMFont* m_easingLabel; // 0x1e0
	int m_easing; // 0x1e4
	CCTextInputNode* m_xInput; // 0x1e8 (tag 0)
	CCTextInputNode* m_yInput; // 0x1ec (tag 1)
	CCMenuItemToggler* m_touchTriggerToggle; // 0x1f0
	CCMenuItemToggler* m_spawnTriggerToggle; // 0x1f4
	Slider* m_xSlider; // 0x1f8
	Slider* m_ySlider; // 0x1fc
	int m_posX; // 0x200 (the inputs show it / 3)
	int m_posY; // 0x204
	CCTextInputNode* m_targetGroupIDInput; // 0x208 (tag 2)
	bool m_disableTextDelegate; // 0x20c (textChanged ignores input while set)
	int m_targetGroupID; // 0x210
	bool m_touchTriggered; // 0x214
	bool m_spawnedByTrigger; // 0x215
	bool m_lockX; // 0x216
	bool m_lockY; // 0x217
};

#endif
