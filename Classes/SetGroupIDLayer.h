#ifndef _SET_GROUP_ID_LAYER_H_
#define _SET_GROUP_ID_LAYER_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "RT_COCOS/CCTextInputNode.h"

class GameObject;

// 2.011: size 0x210 (operator new in SetGroupIDLayer::create @0x4247c0; ctor inlined there).
// vptr: TextInputDelegate 0x1c8
class SetGroupIDLayer : public FLAlertLayer, public TextInputDelegate {
public:
	SetGroupIDLayer();
	virtual ~SetGroupIDLayer();
	static SetGroupIDLayer* create(GameObject* object, cocos2d::CCArray* objects);
	bool init(GameObject* object, cocos2d::CCArray* objects);

	virtual void keyBackClicked();

	// declaration order = vtable order (0x2b4..0x2c0)
	virtual void textInputClosed(CCTextInputNode* input);
	virtual void textChanged(CCTextInputNode* input);

	void onClose(cocos2d::CCObject* sender);
	void onCopy(cocos2d::CCObject* sender);
	void onPaste(cocos2d::CCObject* sender);
	void onSmoothEase(cocos2d::CCObject* sender);
	void onDontFade(cocos2d::CCObject* sender);
	void onToggleGroupParent(cocos2d::CCObject* sender);
	void onRemoveFromGroup(cocos2d::CCObject* sender);
	void onAddGroup(cocos2d::CCObject* sender);
	void onEditorLayer(cocos2d::CCObject* sender);
	void onEditorLayer2(cocos2d::CCObject* sender);
	void onGroupID(cocos2d::CCObject* sender);
	void onNextGroupID1(cocos2d::CCObject* sender);
	void onZOrder(cocos2d::CCObject* sender);
	void onZLayer(cocos2d::CCObject* sender);
	void determineStartValues();
	void updateGroupIDButtons();
	void updateEditorLayerID();
	void updateEditorLayerID2();
	void addGroupID(int group);
	void removeGroupID(int group);
	void callRemoveFromGroup(float dt);
	void updateZOrder();
	void updateEditorLabel();
	void updateEditorLabel2();
	void updateGroupIDLabel();
	void updateZOrderLabel();
	void updateZLayerButtons();

	GameObject* m_targetObject; // 0x1cc (not retained)
	cocos2d::CCArray* m_targetObjects; // 0x1d0 (retained; only set when m_targetObject is NULL)
	cocos2d::CCArray* m_zLayerButtons; // 0x1d4 (retained; the 4 z layer ButtonSprites)
	cocos2d::CCArray* m_groupIDButtons; // 0x1d8 (retained; one CCMenuItemSpriteExtra per group)
	cocos2d::CCLabelBMFont* m_editorLayerLabel; // 0x1dc
	cocos2d::CCLabelBMFont* m_editorLayer2Label; // 0x1e0
	cocos2d::CCLabelBMFont* m_zOrderLabel; // 0x1e4
	CCTextInputNode* m_groupIDInput; // 0x1e8 (tag 1)
	int m_groupIDValue; // 0x1ec (GameManager last group ID)
	int m_editorLayerValue; // 0x1f0 (-1: mixed)
	int m_editorLayer2Value; // 0x1f4 (-1: mixed)
	int m_zOrderValue; // 0x1f8 (-1000: mixed)
	int m_zLayerValue; // 0x1fc
	bool m_blockTextUpdates; // 0x200 (set while the input text is changed from code)
	bool m_removeGroupScheduled; // 0x201
	bool m_dontFade; // 0x202
	int m_groupIDToRemove; // 0x204
	bool m_groupParent; // 0x208
	CC_SYNTHESIZE(int, m_nextFreeGroupID, NextFreeGroupID); // 0x20c (vtable 0x2bc/0x2c0)
};

#endif
