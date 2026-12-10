#ifndef __GeometryDash__EditTriggersPopup__
#define __GeometryDash__EditTriggersPopup__

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "RT_COCOS/CCMenuItemToggler.h"

class EffectGameObject;

// 2.011: sizeof 0x1dc (operator new in EditTriggersPopup::create @0x3ef0c0). Edits the touch / spawn
// triggered flags of one trigger or several.
class EditTriggersPopup : public FLAlertLayer {
public:
	EditTriggersPopup();
	virtual ~EditTriggersPopup();
	static EditTriggersPopup* create(EffectGameObject* target, cocos2d::CCArray* targets);
	bool init(EffectGameObject* target, cocos2d::CCArray* targets);
	virtual void keyBackClicked();
	virtual void show();

	CCMenuItemToggler* createToggleButton(std::string label, cocos2d::SEL_MenuHandler selector, bool toggled, cocos2d::CCMenu* menu, cocos2d::CCPoint pos);
	void determineStartValues();
	void onClose(cocos2d::CCObject* sender);
	void onSpawnedByTrigger(cocos2d::CCObject* sender);
	void onTouchTriggered(cocos2d::CCObject* sender);
	void updateSpawnedByTrigger();
	void updateTouchTriggered();

	EffectGameObject* m_targetObject; // 0x1c8 (retained)
	cocos2d::CCArray* m_targetObjects; // 0x1cc (retained)
	CCMenuItemToggler* m_touchTriggerToggle; // 0x1d0
	CCMenuItemToggler* m_spawnTriggerToggle; // 0x1d4
	bool m_touchTriggered; // 0x1d8
	bool m_spawnedByTrigger; // 0x1d9
};

#endif
