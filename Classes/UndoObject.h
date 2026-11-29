#ifndef __GeometryDash__UndoObject__
#define __GeometryDash__UndoObject__

#include "cocos2d.h"
#include "GameObject.h"
#include "GameObjectCopy.h"

enum UndoCommand {
	kUndoCommandDelete = 1, // LevelEditorLayer::removeObject; undo re-adds the object
	kUndoCommandNew = 2, // LevelEditorLayer::createObject / createObjectsFromString; undo removes the object
	kUndoCommandPaste = 3, // array of new objects; undo removes them (LevelEditorLayer::handleAction)
	kUndoCommandDeleteMulti = 4, // LevelEditorLayer::removeAllObjectsOfType; undo re-adds the objects
	kUndoCommandTransform = 5, // GameObjectCopy(s) of the old state; undo/redo swaps them with the current state
	kUndoCommandSelect = 6 // previous selection; undo/redo swaps it with EditorUI's current selection
};

// size 0x28 (operator new in UndoObject::create); a CCObject since 1.8 (was a CCNode in 1.71)
class UndoObject : public cocos2d::CCObject {
public:
	UndoObject();
	virtual ~UndoObject();
	static UndoObject* create(GameObject* obj, UndoCommand command);
	static UndoObject* createWithArray(cocos2d::CCArray* objects, UndoCommand command);
	static UndoObject* createWithTransformObjects(cocos2d::CCArray* objects, UndoCommand command);
	bool init(GameObject* obj, UndoCommand command);
	bool init(cocos2d::CCArray* objects, UndoCommand command);
	bool initWithTransformObjects(cocos2d::CCArray* objects, UndoCommand command);

	CC_SYNTHESIZE_READONLY(GameObjectCopy*, m_objectCopy, Object); // 0x18 (retained)
	CC_SYNTHESIZE_READONLY(UndoCommand, m_command, Command); // 0x1c
	void setObjects(cocos2d::CCArray* objects); // non-virtual in the binary (0x20eec0)
	CC_SYNTHESIZE_READONLY(cocos2d::CCArray*, m_objects, Objects); // 0x20 (retained; GameObjects, or GameObjectCopys for transforms)
	CC_SYNTHESIZE(bool, m_isLinked, IsLinked); // 0x24
};

#endif /* defined(__GeometryDash__UndoObject__) */
