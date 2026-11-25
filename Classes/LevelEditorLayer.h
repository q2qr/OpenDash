#ifndef __GeometryDash__LevelEditorLayer__
#define __GeometryDash__LevelEditorLayer__

#include "cocos2d.h"
#include "GJGameLevel.h"
#include "LevelSettingsObject.h"
#include "GameObject.h"

class DrawGridLayer;
class UndoObject;

// LevelSettingsDelegate: vtable slot 0x10c in LevelEditorLayer::create, only method levelSettingsUpdated()
#ifndef __GeometryDash__LevelSettingsDelegate__
#define __GeometryDash__LevelSettingsDelegate__
class LevelSettingsDelegate {
public:
	virtual void levelSettingsUpdated() {}
};
#endif

// 1.3: size 0x168 (operator new in LevelEditorLayer::create @0x153b78); offsets below are the 1.3 ones
class LevelEditorLayer : public cocos2d::CCLayer, public LevelSettingsDelegate {
public:
	LevelEditorLayer();
	virtual ~LevelEditorLayer();
	static cocos2d::CCScene* scene(GJGameLevel* level);
	static LevelEditorLayer* create(GJGameLevel* level);
	bool init(GJGameLevel* level);

	virtual void levelSettingsUpdated();

	int sectionForPos(cocos2d::CCPoint pos);
	void addToSection(GameObject* obj);
	bool typeExistsAtPosition(std::string frame, cocos2d::CCPoint pos, bool flipX, bool flipY, float rotation);
	GameObject* objectAtPosition(cocos2d::CCPoint pos);
	cocos2d::CCArray* objectsInRect(cocos2d::CCRect rect);
	void removeObjectFromSection(GameObject* obj);
	void reorderObjectSection(GameObject* obj);
	void removeAllObjects();
	void addToRedoList(UndoObject* obj);
	void addToUndoList(UndoObject* obj);
	int getSectionCount();
	void removeObject(GameObject* obj);
	void undoLastAction();
	void redoLastAction();
	GameObject* createObject(char const* frame, cocos2d::CCPoint pos);
	std::string getLevelString();
	void createObjectsFromSetup(std::string str);

	cocos2d::CCSpriteBatchNode* m_batchNode; // 0x140 (GJ_GameSheet.png, added to m_gameLayer)
	cocos2d::CCArray* m_sections; // 0x144 (array of CCArray, one per section)
	cocos2d::CCArray* m_undoList; // 0x148
	cocos2d::CCArray* m_redoList; // 0x14c
	DrawGridLayer* m_gridLayer; // 0x150 (no accessor in 1.3)
	CC_SYNTHESIZE(int, m_objectCount, ObjectCount); // 0x154
	CC_SYNTHESIZE_READONLY(cocos2d::CCLayer*, m_gameLayer, GameLayer); // 0x158
	CC_SYNTHESIZE_READONLY(GJGameLevel*, m_level, Level); // 0x15c
	CC_SYNTHESIZE_READONLY(LevelSettingsObject*, m_levelSettings, LevelSettings); // 0x160
	CC_SYNTHESIZE_READONLY(int, m_levelDistance, LevelDistance); // 0x164
};

#endif /* defined(__GeometryDash__LevelEditorLayer__) */
