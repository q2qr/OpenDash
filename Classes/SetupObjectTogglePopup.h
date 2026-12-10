#ifndef __GeometryDash__SetupObjectTogglePopup__
#define __GeometryDash__SetupObjectTogglePopup__

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "RT_COCOS/CCMenuItemToggler.h"
#include "RT_COCOS/CCTextInputNode.h"

class EffectGameObject;

// 2.011: sizeof 0x1ec (operator new in SetupObjectTogglePopup::create @0x406690). Edits a toggle trigger
// (one EffectGameObject or several): target group ID, activate / deactivate, touch / spawn triggered.
// vptrs: TextInputDelegate 0x1c8
class SetupObjectTogglePopup : public FLAlertLayer, public TextInputDelegate {
public:
	SetupObjectTogglePopup();
	virtual ~SetupObjectTogglePopup();
	static SetupObjectTogglePopup* create(EffectGameObject* target, cocos2d::CCArray* targets);
	bool init(EffectGameObject* target, cocos2d::CCArray* targets);
	virtual void keyBackClicked();
	virtual void show();

	// declaration order = vtable order (0x2b4..0x2c0)
	virtual void textInputClosed(CCTextInputNode* input);
	virtual void textChanged(CCTextInputNode* input);
	virtual void textInputShouldOffset(CCTextInputNode* input, float offset);
	virtual void textInputReturn(CCTextInputNode* input);

	CCMenuItemToggler* createToggleButton(std::string label, cocos2d::SEL_MenuHandler selector, bool toggled, cocos2d::CCMenu* menu, cocos2d::CCPoint pos);
	void determineStartValues();
	void onClose(cocos2d::CCObject* sender);
	void onTargetIDArrow(cocos2d::CCObject* sender);
	void onEnableGroup(cocos2d::CCObject* sender);
	void onSpawnedByTrigger(cocos2d::CCObject* sender);
	void onTouchTriggered(cocos2d::CCObject* sender);
	void updateEditorLabel();
	void updateSpawnedByTrigger();
	void updateTargetID();
	void updateTextInputLabel();
	void updateTouchTriggered();

	EffectGameObject* m_targetObject; // 0x1cc (retained)
	cocos2d::CCArray* m_targetObjects; // 0x1d0 (retained)
	CCTextInputNode* m_targetIDInput; // 0x1d4
	bool m_touchTriggered; // 0x1d8
	bool m_spawnedByTrigger; // 0x1d9
	bool m_enableGroup; // 0x1da ("Activate Group": the toggle turns the group on, else off)
	int m_targetGroupID; // 0x1dc (several triggers with different IDs: 0)
	CCMenuItemToggler* m_touchTriggerToggle; // 0x1e0
	CCMenuItemToggler* m_spawnTriggerToggle; // 0x1e4
	bool m_disableTextDelegate; // 0x1e8 (textChanged ignores input while set)
};

#endif
