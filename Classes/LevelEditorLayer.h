#ifndef __GeometryDash__LevelEditorLayer__
#define __GeometryDash__LevelEditorLayer__

#include "cocos2d.h"
#include "GJGameLevel.h"
#include "LevelSettingsObject.h"
#include "GameObject.h"
#include "GJBaseGameLayer.h"
#include <vector>

class DrawGridLayer;
class UndoObject;
class EditorUI;
class PlayerObject;
class StartPosObject;
class OBB2D;
class EffectGameObject;
class ColorActionSprite;
class GJEffectManager;
class GJGroundLayer;

// LevelSettingsDelegate: secondary base at 0x178 (vptr set in LevelEditorLayer::create), only method levelSettingsUpdated()
#ifndef __GeometryDash__LevelSettingsDelegate__
#define __GeometryDash__LevelSettingsDelegate__
class LevelSettingsDelegate {
public:
	virtual void levelSettingsUpdated() {}
};
#endif

// size 0x2b8 (2.011: operator new in LevelEditorLayer::create @0x2b3d60)
class LevelEditorLayer : public GJBaseGameLayer, public LevelSettingsDelegate {
public:
	LevelEditorLayer();
	virtual ~LevelEditorLayer();
	static cocos2d::CCScene* scene(GJGameLevel* level);
	static LevelEditorLayer* create(GJGameLevel* level);
	bool init(GJGameLevel* level);
	void createBackground();
	void removeBackground();
	void createGroundLayer();
	void removeGroundLayer();
	bool shouldBlend(int colorID);
	void updateGround(float dt);
	void updateGroundWidth();
	void toggleGround(bool visible);
	void toggleGrid(bool visible);
	void updateEditorMode();
	void updateLevelColors();
	void updateLevelFont(int fontID);
	void updateGameObjects();

	virtual void draw();
	virtual void update(float dt);
	virtual void flipGravity(PlayerObject* player, bool flip, bool instant);
	virtual float timeForXPos(float xPos);
	virtual void calculateColorValues(EffectGameObject* obj, EffectGameObject* next, int colorID, float time, ColorActionSprite* sprite, GJEffectManager* manager);

	void sortBatchnodeChildren(float dt);
	void updateVisibility(float dt);
	int sectionForPos(float x);
	void addToSection(GameObject* obj);
	cocos2d::CCPoint getGridPos(cocos2d::CCPoint pos);
	bool typeExistsAtPosition(int key, cocos2d::CCPoint pos, bool flipX, bool flipY, float rotation);
	cocos2d::CCPoint getRelativeOffset(GameObject* obj);
	cocos2d::CCRect getObjectRect(GameObject* obj, bool unk);
	void updateOBB2(cocos2d::CCRect rect);
	cocos2d::CCArray* getAllObjects();
	float getLastObjectX();
	bool validGroup(GameObject* obj);
	cocos2d::CCArray* objectsAtPosition(cocos2d::CCPoint pos);
	GameObject* objectAtPosition(cocos2d::CCPoint pos);
	cocos2d::CCArray* objectsInRect(cocos2d::CCRect rect, bool ignoreLayer);
	float rotationForSlopeNearObject(GameObject* obj);
	void removeObjectFromSection(GameObject* obj);
	void reorderObjectSection(GameObject* obj);
	void objectMoved(GameObject* obj);
	void removeAllObjects();
	void addToRedoList(UndoObject* obj);
	bool hasAction(bool undo);
	void addToUndoList(UndoObject* obj, bool keepRedo);
	int getSectionCount();
	void removeSpecial(GameObject* obj);
	void removeObject(GameObject* obj, bool noUndo);
	void removeAllObjectsOfType(int type);
	void addSpecial(GameObject* obj);
	void breakApartTextObject(GameObject* obj);
	void handleAction(bool undo, cocos2d::CCArray* actions);
	void undoLastAction();
	void redoLastAction();
	GameObject* createObject(int key, cocos2d::CCPoint pos, bool noUndo);
	GameObject* addObjectFromString(std::string str);
	cocos2d::CCArray* createObjectsFromString(std::string str, bool noUndo);
	std::string getLevelString();
	void createObjectsFromSetup(std::string str);
	bool canPasteState();
	void copyObjectState(GameObject* obj);
	void pasteColorState(GameObject* obj, cocos2d::CCArray* objects);
	void pasteAtributeState(GameObject* obj, cocos2d::CCArray* objects);

	// groups / triggers
	int getNextFreeGroupID();
	int getNextColorChannel();
	void resetUnusedColorChannels();
	void fullUpdateDisabledGroups();
	void fastUpdateDisabledGroups();
	void resetObjectVector();
	void addObjectsRecursiveFromArray(cocos2d::CCArray* objects, int colorID);
	cocos2d::CCArray* getGroup(int group);
	void removeFromGroup(GameObject* obj, int group);
	void removeFromGroup(GameObject* obj);
	void addToGroup(GameObject* obj, int group);
	void addToGroup(GameObject* obj);
	void recreateGroups();
	void dirtifyTriggers();
	void processMoveActionsStep();
	void processLoadedMoveActions();
	void preloadMoveActions();
	void resetMovingObjects();
	void triggerMoveCommand(EffectGameObject* obj);
	void checkSpawnObjects();
	void spawnGroup(int group, float spawnPos);

	// playtest
	bool objectIntersectsCircle(GameObject* obj1, GameObject* obj2);
	void willSwitchToMode(int mode, PlayerObject* player);
	void switchToFlyMode(PlayerObject* player, GameObject* portal, bool instant, int mode);
	void switchToRollMode(PlayerObject* player, GameObject* portal, bool instant);
	void switchToRobotMode(PlayerObject* player, GameObject* portal, bool instant);
	void pushButton(int button, bool player1);
	void releaseButton(int button, bool player1);
	void playMusic();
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
	void updateTimeMod(float timeMod, bool apply);
	void setupLevelStart(LevelSettingsObject* settings);
	int checkCollisions(PlayerObject* player, float dt);

	virtual void levelSettingsUpdated(); // vtable 0x294 (+ thunk in the LevelSettingsDelegate vtable)

	// 0x178: LevelSettingsDelegate vptr
	bool unk_0x17c; // 0x17c (fullUpdateDisabledGroups / updateGameObjects)
	cocos2d::CCArray* m_objects; // 0x180 every object (getAllObjects)
	cocos2d::CCArray* m_pulseTriggers; // 0x184 key 1006
	cocos2d::CCArray* m_colorTriggers; // 0x188 GameObject::isColorTrigger
	cocos2d::CCArray* m_alphaTriggers; // 0x18c key 1007
	cocos2d::CCArray* m_spawnTriggers; // 0x190 key 1268
	cocos2d::CCArray* m_toggleTriggers; // 0x194 key 1049
	cocos2d::CCArray* m_moveTriggers; // 0x198 key 901
	cocos2d::CCDictionary* unk_0x19c; // 0x19c (created in init; TODO: no other use found)
	cocos2d::CCArray* m_visibleObjects; // 0x1a0 (capacity 100; updateVisibility's objects in view)
	GameObject* m_copyStateObject; // 0x1a4 (copyObjectState; retained)
	cocos2d::CCDictionary* unk_0x1a8; // 0x1a8 (updateLevelColors)
	cocos2d::CCArray* unk_0x1ac; // 0x1ac (updateLevelColors)
	cocos2d::CCNode* unk_0x1b0; // 0x1b0 (created in init, retained)
	CC_SYNTHESIZE(bool, m_dontApplyLayerFilter, DontApplyLayerFilter); // 0x1b4
	CC_SYNTHESIZE_READONLY(int, m_coinCount, CoinCount); // 0x1b8 (key 1329)
	bool m_toggleTriggersDirty; // 0x1bc
	bool m_colorTriggersDirty; // 0x1bd
	bool m_pulseTriggersDirty; // 0x1be
	bool m_alphaTriggersDirty; // 0x1bf
	bool m_spawnTriggersDirty; // 0x1c0
	bool m_isLoading; // 0x1c1 (init: createObjectsFromString skips the object limit while set)
	bool m_dontHideSections; // 0x1c2 (updateVisibility skips deactivating the last visible sections while set; it clears it)
	int m_lastStartSection; // 0x1c4 (first section updateVisibility showed)
	int m_lastEndSection; // 0x1c8 (last section updateVisibility showed)
	float m_pendingTimeMod; // 0x1cc (updateTimeMod(x, false) stores it; update applies it)
	cocos2d::CCArray* m_activatedObjects; // 0x1d0 (updateVisibility deactivates the ones outside the view, then clears it)
	cocos2d::CCArray* m_spawnObjects; // 0x1d4 (move triggers waiting for the player, sorted with xComp2)
	CC_SYNTHESIZE(int, m_groupIDFilter, GroupIDFilter); // 0x1d8 (validGroup: the editor layer; -1 = every layer)
	StartPosObject* m_startPosObject; // 0x1dc (retained)
	float m_lastEditorScale; // 0x1e0 (game layer scale when the playtest started)
	OBB2D* m_objectBox; // 0x1e4 (used by getObjectRect for rotated objects)
	OBB2D* m_objectBox2; // 0x1e8 (updateOBB2)
	cocos2d::CCSprite* m_deathCross; // 0x1ec (d_cross_01_001.png, shown where the player died)
	float m_snapCamera; // 0x1f0 (onPlaytest sets 1; while non-zero the follow camera jumps instead of easing)
	float m_sectionCenterY; // 0x1f4 (center of the ship/ball/dual section, set by animateInDualGround)
	float m_pointTimer; // 0x1f8 (time since the last playtest path point)
	bool m_newPlayer2Segment; // 0x1fc (next player 2 path point starts a new segment)
	bool m_objectRectRotated; // 0x1fd (getObjectRect used m_objectBox)
	GameObject* m_cameraPortal; // 0x200
	GameObject* m_dualModeCamera; // 0x204
	CC_SYNTHESIZE_READONLY(EditorUI*, m_uiLayer, UILayer); // 0x208
	cocos2d::CCSprite* m_bgSprite; // 0x20c
	cocos2d::CCArray* m_sections; // 0x210 (array of CCArray, one per section)
	cocos2d::CCArray* m_undoList; // 0x214
	cocos2d::CCArray* m_redoList; // 0x218
	cocos2d::CCPoint m_cameraPos; // 0x21c (follow camera position while playtesting)
	CC_SYNTHESIZE(int, m_objectCount, ObjectCount); // 0x224
	CC_SYNTHESIZE_READONLY(DrawGridLayer*, m_gridLayer, GridLayer); // 0x228
	CC_SYNTHESIZE_READONLY(GJGameLevel*, m_level, Level); // 0x22c
	CC_SYNTHESIZE_READONLY(int, m_levelDistance, LevelDistance); // 0x230
	CC_SYNTHESIZE_READONLY(int, m_playerState, PlayerState); // 0x234 (0 editing, 1 playtesting, 2 playtest paused)
	CC_SYNTHESIZE_READONLY(bool, m_dualMode, DualMode); // 0x238
	CC_SYNTHESIZE_READONLY(float, m_minPortalY, MinPortalY); // 0x23c
	CC_SYNTHESIZE_READONLY(float, m_maxPortalY, MaxPortalY); // 0x240
	CC_SYNTHESIZE_READONLY(float, m_clkTimer, ClkTimer); // 0x244
	cocos2d::CCDictionary* m_changedColors; // 0x248 (color channels whose blending changed; updateVisibility re-parents their objects)
	bool m_reorderObjects; // 0x24c (updateVisibility re-parents every visible object; it clears it)
	bool m_previewMode; // 0x24d (game variable 0036)
	GJGroundLayer* m_groundLayer; // 0x250
	CC_SYNTHESIZE_READONLY(std::string, m_oldLevelString, OldLevelString); // 0x254 (decompressed level string at init)
	cocos2d::CCPoint* m_drawPoints; // 0x258 (new CCPoint[400]; draw's trigger outlines)
	std::vector<GameObject*> unk_0x25c; // 0x25c (objects processMoveActionsStep moved this step)
	std::vector<GameObject*> unk_0x268; // 0x268 (decoration objects processMoveActionsStep moved this step)
	std::vector<GameObject*> m_objectVector; // 0x274 (1101 entries; resetObjectVector)
	std::vector<GameObject*> unk_0x280; // 0x280 (scratch list: objects full/fastUpdateDisabledGroups and processLoadedMoveActions visited)
	std::vector<cocos2d::CCArray*> m_colorObjects; // 0x28c (1101 entries; addObjectsRecursiveFromArray)
	std::vector<cocos2d::CCArray*> m_groups; // 0x298 (1101 entries; getGroup)
	std::vector<bool> unk_0x2a4; // 0x2a4 (1101 entries; groups a toggle trigger targets, set by updateGameObjects)
};

#endif /* defined(__GeometryDash__LevelEditorLayer__) */
