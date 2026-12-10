#ifndef _PLAY_LAYER_H
#define _PLAY_LAYER_H

#include "cocos2d.h"
#include "GJGameLevel.h"
#include "LevelSettingsObject.h"
#include "PlayerObject.h"
#include "GJGroundLayer.h"
#include "UILayer.h"
#include "EndPortalObject.h"
#include "CCCircleWave.h"
#include "CheckpointObject.h"
#include "StartPosObject.h"
#include "GJBaseGameLayer.h"
#include "GJEffectManager.h" // SpawnTriggerDelegate
#include <map>
#include <vector>

class AudioEffectsLayer;
class GJEffectManager;
class EffectGameObject;
class ColorActionSprite;

// values passed to setActiveEnterEffect by GameObject::triggerObject; meaning not named in the binary
enum class EnterEffect {
	unk1 = 1,
	unk2 = 2,
	unk3 = 3,
	unk4 = 4,
	unk5 = 5,
	unk6 = 6,
	unk7 = 7,
	unk8 = 8,
	unk9 = 9,
	unk10 = 10,
	unk11 = 11,
	unk12 = 12
};

// global comparator used by resetLevel's qsort
int xComp(void const* a, void const* b);
// global comparator used by sortGroups' qsort (xCompRealPos, 2.011)
int xCompRealPos(void const* a, void const* b);
// global comparator used by createObjectsFromSetup's qsort of the start speed objects (2.011)
int xCompSpeed(void const* a, void const* b);

// sizeof == 0x378 (operator new in PlayLayer::create @0x233df0)
// GJBaseGameLayer ends at 0x178; CCCircleWaveDelegate vptr at 0x178, SpawnTriggerDelegate vptr at 0x17c
class PlayLayer : public GJBaseGameLayer, public CCCircleWaveDelegate, public SpawnTriggerDelegate {
public:
	PlayLayer();
	virtual ~PlayLayer();
	static cocos2d::CCScene* scene(GJGameLevel* level);
	static PlayLayer* create(GJGameLevel* level);
	bool init(GJGameLevel* level);

	virtual void update(float dt);
	virtual void onEnterTransitionDidFinish();
	virtual void onExit();
	virtual void draw();
	virtual void visit();
	virtual void updateTweenAction(float value, const char* key);
	virtual void flipGravity(PlayerObject* player, bool flipped, bool instant);
	virtual float timeForXPos(float xPos);
	virtual void calculateColorValues(EffectGameObject* obj, EffectGameObject* next, int colorID, float time, ColorActionSprite* sprite, GJEffectManager* manager);
	virtual void spawnGroup(int groupID);
	virtual void circleWaveWillBeRemoved(CCCircleWave* wave);
	virtual bool getResetTriggered() const;

	void createObjectsFromSetup(std::string setup);
	void addObject(GameObject* obj);
	void setupLevelStart(LevelSettingsObject* settings);
	void setStartPosObject(StartPosObject* obj);
	void removeAllObjects();
	void addToSection(GameObject* obj);
	void removeObjectFromSection(GameObject* obj);
	void reorderObjectSection(GameObject* obj);
	int sectionForPos(float xPos);
	void addToSpeedObjects(GameObject* obj);
	void registerActiveObject(GameObject* obj);
	void unregisterActiveObject(GameObject* obj);
	void registerStateObject(GameObject* obj);
	void unregisterStateObject(GameObject* obj);

	cocos2d::CCArray* getGroup(int groupID);
	void addToGroup(GameObject* obj);
	void removeFromGroup(GameObject* obj);
	void sortGroups();
	void toggleGroup(int groupID, bool enable);
	void spawnGroup(int groupID, float delay);
	bool shouldBlend(int colorID);
	void loadDefaultColors();
	void preloadActions();
	void preloadMoveActions();
	void processLoadedMoveActions();
	void processMoveActionsStep();

	void startGame();
	void startMusic();
	void pauseGame(bool unk);
	void resume();
	void resumeAndRestart();
	void onQuit();
	void resetLevel();
	void fullReset();
	void delayedResetLevel();
	void destroyPlayer(PlayerObject* player);
	void levelComplete();
	void playEndAnimationToPos(cocos2d::CCPoint pos);
	void showRetryLayer();
	void showEndLayer();
	void showHint();
	void showTwoPlayerGuide();
	void showNewBest();
	void showCompleteText();
	void showCompleteEffect();
	void spawnFirework();
	void spawnCircle();
	void addCircle(CCCircleWave* wave);

	void pushButton(int button, bool player1);
	void releaseButton(int button, bool player1);

	void checkCollisions(PlayerObject* player, float dt);
	bool objectIntersectsCircle(GameObject* obj1, GameObject* obj2);
	void checkSpawnObjects();
	void updateCamera(float dt);
	void updateVisibility();
	void updateLevelColors();
	void updateProgressbar();
	void updateAttempts();
	void updateEffectPositions();
	void updateTimeMod(float timeMod, bool unk);
	void incrementJumps();
	float timeForXPos2(float xPos, bool useStartSpeedObjects);
	double getTempMilliTime();
	float getRelativeMod(cocos2d::CCPoint pos, float rightMod, float leftMod, float offset);
	void applyEnterEffect(GameObject* obj);
	void setActiveEnterEffect(EnterEffect effect);
	void colorObject(int colorID, cocos2d::ccColor3B color);

	void moveCameraToPos(cocos2d::CCPoint pos);
	void cameraMoveX(float value, float duration, float rate);
	void cameraMoveY(float value, float duration, float rate);
	void shakeCamera(float duration);
	void stopCameraShake();

	void playerWillSwitchMode(PlayerObject* player, GameObject* portal);
	void willSwitchToMode(int mode, PlayerObject* player);
	void switchToFlyMode(PlayerObject* player, GameObject* portal, bool instant, int mode);
	void switchToRollMode(PlayerObject* player, GameObject* portal, bool instant);
	void switchToRobotMode(PlayerObject* player, GameObject* portal, bool instant);
	void exitAirMode();
	void exitBirdMode(PlayerObject* player);
	void exitDartMode(PlayerObject* player);
	void exitFlyMode(PlayerObject* player);
	void exitRollMode(PlayerObject* player);
	void exitRobotMode(PlayerObject* player);
	void animateInGround(bool instant);
	void animateOutGround(bool instant);
	void animateOutGroundFinished();
	void animateInDualGround(GameObject* portal, float duration, bool instant);
	void updateDualGround(PlayerObject* player, int mode, bool instant);
	float getGroundHeightForMode(int mode);
	float getMinPortalY();
	float getMaxPortalY();
	void toggleDualMode(GameObject* portal, bool dual, PlayerObject* player, bool instant);
	void enterDualMode(GameObject* portal, bool instant);
	void playExitDualEffect(PlayerObject* player);
	void spawnPlayer2();
	void removePlayer2();
	PlayerObject* getOtherPlayer(PlayerObject* player);
	void toggleFlipped(bool flipped, bool instant);
	bool isFlipping();
	void flipFinished();
	void flipObjects();
	void playGravityEffect(bool flipped);
	void gravityEffectFinished();
	void toggleGhostEffect(int state);

	void toggleGlitter(bool visible);
	void togglePracticeMode(bool practice);
	void toggleProgressbar();

	ColorAction* updateColor(cocos2d::ccColor3B color, float duration, int colorID, bool blending, float opacity, cocos2d::ccHSVValue hsv, int copyColorID, bool copyOpacity);

	void lightningFlash(cocos2d::CCPoint pos, cocos2d::ccColor3B color);
	void lightningFlash(cocos2d::CCPoint from, cocos2d::CCPoint to, cocos2d::ccColor3B color, float lineWidth, float duration, int displacement);
	void playFlashEffect(float duration, int, float);
	void visitWithColorFlash();

	std::string getParticleKey(int objType, const char* file, int zOrder, cocos2d::tCCPositionType positionType);
	std::string getParticleKey2(std::string key);
	cocos2d::CCParticleSystemQuad* spawnParticle(const char* file, int zOrder, cocos2d::tCCPositionType positionType, cocos2d::CCPoint pos);
	cocos2d::CCParticleSystemQuad* createParticle(int objType, const char* file, int zOrder, cocos2d::tCCPositionType positionType);
	cocos2d::CCParticleSystemQuad* claimParticle(std::string key);
	void unclaimParticle(const char* key, cocos2d::CCParticleSystemQuad* particle);
	void playSpeedParticle(float timeMod);

	CheckpointObject* createCheckpoint();
	void storeCheckpoint(CheckpointObject* checkpoint);
	void markCheckpoint();
	void removeLastCheckpoint();
	void loadLastCheckpoint();
	CheckpointObject* getLastCheckpoint();

	bool hasUniqueCoin(GameObject* obj);
	void pickupItem(GameObject* obj);
	bool hasItem(int uniqueID);
	void processItems();
	void clearPickedUpItems();

	void recordAction(bool pressed, PlayerObject* player);
	void saveRecordAction(bool pressed, PlayerObject* player);
	void setupReplay(std::string replay);
	void updateReplay(float time);
	void startRecording();
	void startRecordingDelayed();
	void stopRecording();
	void tryStartRecord();

	bool unk_0x180; // 0x180 new in 2.0 (init, resetLevel, startGame, update)
	bool unk_0x181; // 0x181 new in 2.0 (updateCamera, checkCollisions, resetLevel)
	float unk_0x184; // 0x184 new in 2.0, counts down by dt/60 in updateCamera (fast camera while > 0; checkCollisions, resetLevel)
	bool unk_0x188; // 0x188 only ever cleared (ctor, init, removeAllObjects); 2.011 draw() no longer reads it
	cocos2d::CCDrawNode* unk_0x18c; // 0x18c created and added in init, not otherwise used
	float unk_0x190; // 0x190 target of the running cameraMoveY
	float unk_0x194; // 0x194
	float unk_0x198; // 0x198
	float unk_0x19c; // 0x19c
	float unk_0x1a0; // 0x1a0
	bool unk_0x1a4; // 0x1a4 set before the first updateVisibility, cleared by it
	bool unk_0x1a5; // 0x1a5
	int unk_0x1a8; // 0x1a8 only zeroed by the ctor
	int unk_0x1ac; // 0x1ac not accessed by any 2.011 PlayLayer function (keeps the layout)
	int unk_0x1b0; // 0x1b0 new in 2.0 (init, createObjectsFromSetup, preloadActions, loadDefaultColors, updateColor, ...)
	StartPosObject* m_startPosObject; // 0x1b4 retained (setStartPosObject)
	EndPortalObject* m_endObject; // 0x1b8
	cocos2d::CCArray* m_checkpoints; // 0x1bc
	cocos2d::CCArray* m_speedObjects; // 0x1c0 SpeedObjects added by addToSpeedObjects
	cocos2d::CCArray* m_startSpeedObjects; // 0x1c4 SpeedObjects built by addObject
	cocos2d::CCArray* unk_0x1c8; // 0x1c8 new in 2.0 (createWithCapacity in init)
	EnterEffect m_activeEnterEffect; // 0x1cc
	cocos2d::CCSprite* m_background; // 0x1d0
	float unk_0x1d4; // 0x1d4 background texture width * scale (wrap distance)
	bool unk_0x1d8; // 0x1d8 ground animated in
	cocos2d::CCArray* m_sections; // 0x1dc
	cocos2d::CCArray* m_hazards; // 0x1e0
	cocos2d::CCArray* m_activeObjects; // 0x1e4
	cocos2d::CCArray* unk_0x1e8; // 0x1e8 moved objects that left the visible sections (processLoadedMoveActions)
	cocos2d::CCArray* m_spawnObjects; // 0x1ec
	cocos2d::CCArray* m_sortedSpawnObjects; // 0x1f0
	cocos2d::CCArray* unk_0x1f4; // 0x1f4 new in 2.0 (createWithCapacity in init)
	cocos2d::CCArray* m_objects; // 0x1f8
	cocos2d::CCArray* unk_0x1fc; // 0x1fc moved objects whose last position is refreshed afterwards (processLoadedMoveActions, processMoveActionsStep)
	cocos2d::CCDictionary* m_groupDict; // 0x200 group ID -> CCArray of objects (getGroup)
	cocos2d::CCArray* m_stateObjects; // 0x204
	cocos2d::CCParticleSystemQuad* m_glitter; // 0x208
	cocos2d::CCDictionary* m_pickedUpItems; // 0x20c
	cocos2d::CCArray* m_circleWaves; // 0x210
	AudioEffectsLayer* m_audioEffectsLayer; // 0x214
	float unk_0x218; // 0x218 bottom ground target y
	float unk_0x21c; // 0x21c top ground target y
	GJGroundLayer* m_groundBottom; // 0x220
	GJGroundLayer* m_groundTop; // 0x224 (scaleY -1)
	int unk_0x228; // 0x228 TODO: type unclear (checkCollisions, animateInGround, lightningFlash)
	int unk_0x22c; // 0x22c TODO: type unclear (preloadActions, animateInGround, calculateColorValues)
	bool m_resetTriggered; // 0x230 (getResetTriggered; set when the player dies)
	bool unk_0x231; // 0x231 clamp camera x to >= 15
	bool m_cameraMovingX; // 0x232
	bool m_cameraMovingY; // 0x233
	bool unk_0x234; // 0x234
	int unk_0x238; // 0x238 first visible section
	int unk_0x23c; // 0x23c last visible section
	int unk_0x240; // 0x240 ball frame for rod objects
	float unk_0x244; // 0x244 bottom ground y that follows the camera (1 - camera y)
	bool unk_0x248; // 0x248 bottom ground is moving
	float unk_0x24c; // 0x24c new in 2.0 (updateTimeMod, resetLevel, update)
	float m_levelLength; // 0x250
	float unk_0x254; // 0x254 largest object start x
	cocos2d::CCLabelBMFont* m_attemptLabel; // 0x258
	cocos2d::CCLabelBMFont* m_percentLabel; // 0x25c "100%" next to the progress bar
	bool m_shaking; // 0x260
	float m_shakeStrength; // 0x264
	bool m_showingHint; // 0x268
	float unk_0x26c; // 0x26c previous camera offset
	float unk_0x270; // 0x270 1 or -1 (mirror)
	int unk_0x274; // 0x274 20, or 10 on low memory / FPS-trick devices
	cocos2d::CCDictionary* m_particles; // 0x278
	cocos2d::CCDictionary* m_claimedParticles; // 0x27c
	cocos2d::CCArray* unk_0x280; // 0x280
	cocos2d::CCNode* unk_0x284; // 0x284 visible while visitWithColorFlash runs
	cocos2d::CCSprite* m_progressBar; // 0x288
	cocos2d::CCSprite* m_progressFill; // 0x28c
	float unk_0x290; // 0x290 progress fill width
	float unk_0x294; // 0x294 progress fill height
	float unk_0x298; // 0x298 third argument of playFlashEffect
	int unk_0x29c; // 0x29c number of GravityEffectSprites (4, or 2 on low memory / FPS-trick devices)
	int unk_0x2a0; // 0x2a0 running gravity effect count
	int unk_0x2a4; // 0x2a4
	cocos2d::CCArray* unk_0x2a8; // 0x2a8 GravityEffectSprites
	bool m_recordActions; // 0x2ac level type == 2
	bool unk_0x2ad; // 0x2ad pending press record (player 1)
	bool unk_0x2ae; // 0x2ae pending release record (player 1)
	bool unk_0x2af; // 0x2af pending press record (player 2)
	bool unk_0x2b0; // 0x2b0 pending release record (player 2)
	std::string m_recordString; // 0x2b4
	cocos2d::CCArray* m_replayActions; // 0x2b8
	double m_replayTime; // 0x2bc
	float unk_0x2c4; // 0x2c4 last bottom ground target y
	int unk_0x2c8; // 0x2c8
	CC_SYNTHESIZE_READONLY(bool, m_resetFlipObjects, ResetFlipObjects); // 0x2cc set by updateCamera when the mirror state changes
	bool m_meteringEnabled; // 0x2cd the level uses a custom song (init enables GameSoundManager metering)
	cocos2d::CCDictionary* unk_0x2d0; // 0x2d0 color ID -> CCNode, set when a channel's blending changes (updateColor, loadDefaultColors)
	std::map<short, bool> unk_0x2d4; // 0x2d4 color IDs whose blending changed (updateColor, loadDefaultColors, updateVisibility)
	CC_SYNTHESIZE_READONLY(GJEffectManager*, m_colorManager, ColorManager); // 0x2ec
	CC_SYNTHESIZE(bool, m_playbackMode, PlaybackMode); // 0x2f0
	CC_SYNTHESIZE(bool, m_forcePlaybackControl, ForcePlaybackControl); // 0x2f1
	CC_SYNTHESIZE_READONLY(GameObject*, m_cameraPortal, CameraPortal); // 0x2f4
	CC_SYNTHESIZE_READONLY(GameObject*, m_dualModeCamera, DualModeCamera); // 0x2f8
	CC_SYNTHESIZE_READONLY(bool, m_isFlipped, IsFlipped); // 0x2fc
	CC_SYNTHESIZE_READONLY(float, m_flipValue, FlipValue); // 0x300
	CC_SYNTHESIZE_READONLY(bool, m_dualMode, DualMode); // 0x304
	CC_SYNTHESIZE_READONLY(UILayer*, m_uiLayer, UILayer); // 0x308
	CC_SYNTHESIZE_READONLY(GJGameLevel*, m_level, Level); // 0x30c
	CC_SYNTHESIZE_READONLY(cocos2d::CCPoint, m_cameraPos, CameraPos); // 0x310
	CC_SYNTHESIZE_READONLY(bool, m_testMode, TestMode); // 0x318
	CC_SYNTHESIZE_READONLY(bool, m_practiceMode, PracticeMode); // 0x319
	CC_SYNTHESIZE(bool, m_isResetting, IsResetting); // 0x31a
	CC_SYNTHESIZE_READONLY(cocos2d::CCArray*, m_bigActionContainer, BigActionContainer); // 0x31c
	CC_SYNTHESIZE(bool, m_cleanReset, CleanReset); // 0x320
	CC_SYNTHESIZE(cocos2d::CCPoint, m_startPos, StartPos); // 0x324
	CC_SYNTHESIZE_READONLY(int, m_attempts, Attempts); // 0x32c
	CC_SYNTHESIZE_READONLY(int, m_jumps, Jumps); // 0x330
	CC_SYNTHESIZE_READONLY(bool, m_didJump, DidJump); // 0x334
	CC_SYNTHESIZE_READONLY(float, m_clkTimer, ClkTimer); // 0x338
	CC_SYNTHESIZE(bool, m_showingEndLayer, ShowingEndLayer); // 0x33c
	CC_SYNTHESIZE(bool, m_endTriggered, EndTriggered); // 0x33d
	CC_SYNTHESIZE(bool, m_resetQueued, ResetQueued); // 0x33e
	CC_SYNTHESIZE(int, m_lastRunPercent, LastRunPercent); // 0x340
	CC_SYNTHESIZE_READONLY(bool, m_didAwardStars, DidAwardStars); // 0x344
	CC_SYNTHESIZE(bool, m_shouldRestartAfterStopped, ShouldRestartAfterStopped); // 0x345
	std::vector<GameObject*> unk_0x348; // 0x348 objects moved this step (processMoveActionsStep, std::vector<GameObject*>::_M_insert_aux)
	double unk_0x354; // 0x354 getTempMilliTime() when a slow frame streak started (update, pauseGame)
	double unk_0x35c; // 0x35c summed CCDirector::getActualDeltaTime() since then (update, pauseGame)
	double unk_0x364; // 0x364 last getTempMilliTime() (update, pauseGame)
	bool unk_0x36c; // 0x36c set once unk_0x374 passes 1; update then calls onQuit after unk_0x370 (update)
	float unk_0x370; // 0x370 random 0..5 (lrand48) delay (update)
	int unk_0x374; // 0x374 streak counter (update)
};

#endif
