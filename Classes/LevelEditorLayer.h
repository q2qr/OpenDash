#ifndef __GeometryDash__LevelEditorLayer__
#define __GeometryDash__LevelEditorLayer__

#include "cocos2d.h"
#include "GJGameLevel.h"
#include "LevelSettingsObject.h"
#include "GameObject.h"

class DrawGridLayer;
class UndoObject;
class EditorUI;
class PlayerObject;
class StartPosObject;
class OBB2D;

// LevelSettingsDelegate: vtable slot 0x10c in LevelEditorLayer::create, only method levelSettingsUpdated()
#ifndef __GeometryDash__LevelSettingsDelegate__
#define __GeometryDash__LevelSettingsDelegate__
class LevelSettingsDelegate {
public:
	virtual void levelSettingsUpdated() {}
};
#endif

// size 0x1a4 (operator new in LevelEditorLayer::create @0x2181c0)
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
	virtual void draw();
	virtual void update(float dt);

	void sortBatchnodeChildren(float dt);
	void updateVisibility(float dt);
	int sectionForPos(cocos2d::CCPoint pos);
	void addToSection(GameObject* obj);
	cocos2d::CCPoint getGridPos(cocos2d::CCPoint pos);
	bool typeExistsAtPosition(std::string frame, cocos2d::CCPoint pos, bool flipX, bool flipY, float rotation);
	cocos2d::CCPoint getRelativeOffset(GameObject* obj);
	cocos2d::CCRect getObjectRect(GameObject* obj);
	cocos2d::CCArray* objectsAtPosition(cocos2d::CCPoint pos);
	GameObject* objectAtPosition(cocos2d::CCPoint pos);
	cocos2d::CCArray* objectsInRect(cocos2d::CCRect rect);
	float rotationForSlopeNearObject(GameObject* obj);
	void removeObjectFromSection(GameObject* obj);
	void reorderObjectSection(GameObject* obj);
	void removeAllObjects();
	void addToRedoList(UndoObject* obj);
	bool hasAction(bool undo);
	void addToUndoList(UndoObject* obj, bool keepRedo);
	int getSectionCount();
	void removeSpecial(GameObject* obj);
	void removeObject(GameObject* obj, bool noUndo);
	void removeAllObjectsOfType(int type);
	void addSpecial(GameObject* obj);
	void handleAction(bool undo, cocos2d::CCArray* actions);
	void undoLastAction();
	void redoLastAction();
	GameObject* createObject(char const* frame, cocos2d::CCPoint pos);
	GameObject* addObjectFromString(std::string str);
	cocos2d::CCArray* createObjectsFromString(std::string str, bool noUndo);
	std::string getLevelString();
	void createObjectsFromSetup(std::string str);

	// playtest
	bool objectIntersectsCircle(GameObject* obj1, GameObject* obj2);
	void flipGravity(PlayerObject* player, bool flip, bool instant);
	void switchToFlyMode(PlayerObject* player, GameObject* portal, bool instant, bool birdMode);
	void switchToRollMode(PlayerObject* player, GameObject* portal, bool instant);
	void pushButton(int button, bool player1);
	void releaseButton(int button, bool player1);
	void onPlaytest();
	void onPausePlaytest();
	void onResumePlaytest();
	void onStopPlaytest();
	void setStartPosObject(StartPosObject* obj);
	void spawnPlayer2();
	void removePlayer2();
	void enterDualMode(GameObject* portal, bool instant);
	void animateInDualGround(GameObject* portal, float height, bool instant);
	float getGroundHeightForMode(int mode);
	PlayerObject* getOtherPlayer(PlayerObject* player);
	void updateDualGround(PlayerObject* player, int mode, bool instant);
	void playerWillSwitchMode(PlayerObject* player, GameObject* portal);
	void toggleDualMode(GameObject* portal, bool dual, PlayerObject* player, bool instant);
	void updateTimeMod(float timeMod);
	void setupLevelStart(LevelSettingsObject* settings);
	int checkCollisions(PlayerObject* player, float dt);

	bool unk_0x11c; // 0x11c (updateVisibility skips re-hiding the last visible sections while set; it clears it)
	int m_lastStartSection; // 0x120 (first section updateVisibility showed)
	int m_lastEndSection; // 0x124 (last section updateVisibility showed)
	StartPosObject* m_startPosObject; // 0x128 (retained)
	float m_lastEditorScale; // 0x12c (game layer scale when the playtest started)
	OBB2D* m_objectBox; // 0x130 (used by getObjectRect for rotated objects)
	cocos2d::CCSprite* m_deathCross; // 0x134 (d_cross_01_001.png, shown where the player died)
	float m_snapCamera; // 0x138 (onPlaytest sets 1; while non-zero the follow camera jumps instead of easing)
	float m_sectionCenterY; // 0x13c (center of the ship/ball/dual section, set by animateInDualGround)
	float m_pointTimer; // 0x140 (time since the last playtest path point)
	bool m_newPlayer2Segment; // 0x144 (next player 2 path point starts a new segment)
	GameObject* m_cameraPortal; // 0x148
	GameObject* m_dualModeCamera; // 0x14c
	CC_SYNTHESIZE_READONLY(EditorUI*, m_uiLayer, UILayer); // 0x150
	cocos2d::CCSprite* m_bgSprite; // 0x154
	cocos2d::CCSpriteBatchNode* m_batchNode; // 0x158 (GJ_GameSheet.png, added to m_gameLayer)
	cocos2d::CCArray* m_sections; // 0x15c (array of CCArray, one per section)
	cocos2d::CCArray* m_undoList; // 0x160
	cocos2d::CCArray* m_redoList; // 0x164
	cocos2d::CCPoint m_cameraPos; // 0x168 (follow camera position while playtesting)
	CC_SYNTHESIZE(int, m_objectCount, ObjectCount); // 0x170
	CC_SYNTHESIZE_READONLY(DrawGridLayer*, m_gridLayer, GridLayer); // 0x174
	CC_SYNTHESIZE_READONLY(cocos2d::CCLayer*, m_gameLayer, GameLayer); // 0x178
	CC_SYNTHESIZE_READONLY(GJGameLevel*, m_level, Level); // 0x17c
	CC_SYNTHESIZE_READONLY(LevelSettingsObject*, m_levelSettings, LevelSettings); // 0x180
	CC_SYNTHESIZE_READONLY(int, m_levelDistance, LevelDistance); // 0x184
	CC_SYNTHESIZE_READONLY(int, m_playerState, PlayerState); // 0x188 (0 editing, 1 playtesting, 2 playtest paused)
	CC_SYNTHESIZE_READONLY(PlayerObject*, m_player, Player); // 0x18c
	CC_SYNTHESIZE_READONLY(PlayerObject*, m_player2, Player2); // 0x190 (retained)
	CC_SYNTHESIZE_READONLY(bool, m_dualMode, DualMode); // 0x194
	CC_SYNTHESIZE_READONLY(float, m_minPortalY, MinPortalY); // 0x198
	CC_SYNTHESIZE_READONLY(float, m_maxPortalY, MaxPortalY); // 0x19c
	CC_SYNTHESIZE_READONLY(float, m_clkTimer, ClkTimer); // 0x1a0
};

#endif /* defined(__GeometryDash__LevelEditorLayer__) */
