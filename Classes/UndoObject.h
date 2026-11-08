#ifndef __GeometryDash__UndoObject__
#define __GeometryDash__UndoObject__

#include "cocos2d.h"
#include "GameObject.h"

// values as used by LevelEditorLayer (the only creator in 1.71)
enum UndoCommand {
	kUndoCommandDelete = 1, // LevelEditorLayer::removeObject; undo re-adds the object
	kUndoCommandNew = 2 // LevelEditorLayer::createObject / createObjectsFromString; undo removes the object
};

// size 0xf0 (operator new in UndoObject::create @0x1d0190)
class UndoObject : public cocos2d::CCNode {
public:
	UndoObject();
	virtual ~UndoObject();
	static UndoObject* create(GameObject* obj, UndoCommand command);
	bool init(GameObject* obj, UndoCommand command);

	CC_SYNTHESIZE_READONLY(GameObject*, m_object, Object); // 0xe8
	CC_SYNTHESIZE_READONLY(UndoCommand, m_command, Command); // 0xec
};

#endif /* defined(__GeometryDash__UndoObject__) */
