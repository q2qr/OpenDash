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

// size 0x13c (operator new in LevelEditorLayer::create @0x1d6640)
class LevelEditorLayer : public cocos2d::CCLayer, public LevelSettingsDelegate {
public:
	LevelEditorLayer();
	virtual ~LevelEditorLayer();
	static cocos2d::CCScene* scene(GJGameLevel* level);
	static LevelEditorLayer* create(GJGameLevel* level);
	bool init(GJGameLevel* level);
	void createBackground();
	void removeBackground();

	virtual void levelSettingsUpdated();

	int sectionForPos(cocos2d::CCPoint pos);
	void addToSection(GameObject* obj);
	cocos2d::CCPoint getGridPos(cocos2d::CCPoint pos);
	bool typeExistsAtPosition(std::string frame, cocos2d::CCPoint pos, bool flipX, bool flipY, float rotation);
	GameObject* objectAtPosition(cocos2d::CCPoint pos);
	cocos2d::CCArray* objectsInRect(cocos2d::CCRect rect);
	void removeObjectFromSection(GameObject* obj);
	void reorderObjectSection(GameObject* obj);
	void removeAllObjects();
	void addToRedoList(UndoObject* obj);
	void addToUndoList(UndoObject* obj);
	int getSectionCount();
	void removeSpecial(GameObject* obj);
	void removeObject(GameObject* obj);
	void removeAllObjectsOfType(int type);
	void addSpecial(GameObject* obj);
	void undoLastAction();
	void redoLastAction();
	GameObject* createObject(char const* frame, cocos2d::CCPoint pos);
	GameObject* addObjectFromString(std::string str);
	cocos2d::CCArray* createObjectsFromString(std::string str);
	std::string getLevelString();
	void createObjectsFromSetup(std::string str);

	cocos2d::CCSprite* m_bgSprite; // 0x110 (only read/cleared by removeBackground; createBackground in the binary never stores it)
	cocos2d::CCSpriteBatchNode* m_batchNode; // 0x114 (GJ_GameSheet.png, added to m_gameLayer)
	cocos2d::CCArray* m_sections; // 0x118 (array of CCArray, one per section)
	cocos2d::CCArray* m_undoList; // 0x11c
	cocos2d::CCArray* m_redoList; // 0x120
	CC_SYNTHESIZE(int, m_objectCount, ObjectCount); // 0x124
	CC_SYNTHESIZE_READONLY(DrawGridLayer*, m_gridLayer, GridLayer); // 0x128
	CC_SYNTHESIZE_READONLY(cocos2d::CCLayer*, m_gameLayer, GameLayer); // 0x12c
	CC_SYNTHESIZE_READONLY(GJGameLevel*, m_level, Level); // 0x130
	CC_SYNTHESIZE_READONLY(LevelSettingsObject*, m_levelSettings, LevelSettings); // 0x134
	CC_SYNTHESIZE_READONLY(int, m_levelDistance, LevelDistance); // 0x138
};

#endif /* defined(__GeometryDash__LevelEditorLayer__) */
