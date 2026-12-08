#ifndef _PLAY_LAYER_H
#define _PLAY_LAYER_H

#include "cocos2d.h"
#include "GJGameLevel.h"
#include "LevelSettingsObject.h"
#include "PlayerObject.h"
#include "GJGroundLayer.h"
#include "UILayer.h"
#include "ColorAction.h"
#include "EndPortalObject.h"
#include "CCCircleWave.h"
#include "CheckpointObject.h"
#include "StartPosObject.h"
#include "GameplayDelegate.h"

class AudioEffectsLayer;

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

// global comparator used by resetLevel's qsort (0x199d50)
int xComp(void const* a, void const* b);

// sizeof == 0x318 (operator new in PlayLayer::create @0x1ea2f0)
class PlayLayer : public cocos2d::CCLayer, public CCCircleWaveDelegate, public GameplayDelegate {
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
	virtual void circleWaveWillBeRemoved(CCCircleWave* wave);
	virtual void flipGravity(PlayerObject* player, bool flipped, bool instant);

	void createObjectsFromSetup(std::string setup);
	void setupLevelStart(LevelSettingsObject* settings);
	void setStartPosObject(StartPosObject* obj);
	void removeAllObjects();
	void addToSection(GameObject* obj);
	void removeObjectFromSection(GameObject* obj);
	void reorderObjectSection(GameObject* obj);
	int sectionForPos(cocos2d::CCPoint pos);
	void addToSpeedObjects(GameObject* obj);
	void registerActiveObject(GameObject* obj);
	void unregisterActiveObject(GameObject* obj);
	void registerStateObject(GameObject* obj);
	void unregisterStateObject(GameObject* obj);

	void startGame();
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
	void updateTimeMod(float timeMod);
	void incrementJumps();
	float timeForXPos(float xPos, bool useStartSpeedObjects);
	float getRelativeMod(cocos2d::CCPoint pos, float rightMod, float leftMod, float offset);
	float getRelativeModSpecial(cocos2d::CCPoint pos, float rightMod, float leftMod, float offset);
	void applyEnterEffect(GameObject* obj);
	void setActiveEnterEffect(EnterEffect effect);
	void colorObject(int colorID, cocos2d::ccColor3B color);

	void moveCameraToPos(cocos2d::CCPoint pos);
	void cameraMoveX(float value, float duration, float rate);
	void cameraMoveY(float value, float duration, float rate);
	void shakeCamera(float duration);
	void stopCameraShake();

	void playerWillSwitchMode(PlayerObject* player, GameObject* portal);
	void switchToFlyMode(PlayerObject* player, GameObject* portal, bool instant, int mode);
	void switchToRollMode(PlayerObject* player, GameObject* portal, bool instant);
	void exitAirMode();
	void exitBirdMode(PlayerObject* player);
	void exitDartMode(PlayerObject* player);
	void exitFlyMode(PlayerObject* player);
	void exitRollMode(PlayerObject* player);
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

	void updateColor(cocos2d::ccColor3B color, float duration, int colorID);
	void updateCustomColorBlend(int colorID, bool blend);
	cocos2d::ccColor3B getBGColor();
	cocos2d::ccColor3B getGColor();
	cocos2d::ccColor3B getLineColor();
	cocos2d::ccColor3B getObjColor();
	cocos2d::ccColor3B get3DLineColor();
	cocos2d::ccColor3B getCustom01Color();
	cocos2d::ccColor3B getCustom02Color();
	cocos2d::ccColor3B getCustom03Color();
	cocos2d::ccColor3B getCustom04Color();
	cocos2d::ccColor3B getLightBGColor();
	cocos2d::ccColor3B transformColor(cocos2d::ccColor3B color, float vAdd, float sSub, float sMin);
	cocos2d::ccColor3B getMixedColor(cocos2d::ccColor3B color1, cocos2d::ccColor3B color2, float ratio);

	void lightningFlash(cocos2d::CCPoint pos, cocos2d::ccColor3B color);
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

	bool unk_0x120; // 0x120 debug hitbox drawing in draw(); only ever cleared (ctor, init, removeAllObjects)
	cocos2d::CCDrawNode* unk_0x124; // 0x124 created and added in init, not otherwise used
	float unk_0x128; // 0x128 target of the running cameraMoveY
	float unk_0x12c; // 0x12c
	float unk_0x130; // 0x130
	float unk_0x134; // 0x134
	float unk_0x138; // 0x138
	bool unk_0x13c; // 0x13c set before the first updateVisibility, cleared by it
	bool unk_0x13d; // 0x13d
	int unk_0x140; // 0x140 only zeroed by the ctor
	int unk_0x144; // 0x144 not accessed by any 1.93 function (keeps the layout)
	StartPosObject* m_startPosObject; // 0x148
	LevelSettingsObject* m_levelSettings; // 0x14c
	EndPortalObject* m_endObject; // 0x150
	cocos2d::CCArray* m_checkpoints; // 0x154
	cocos2d::CCArray* m_speedObjects; // 0x158 SpeedObjects added by addToSpeedObjects
	cocos2d::CCArray* m_startSpeedObjects; // 0x15c SpeedObjects built by createObjectsFromSetup
	EnterEffect m_activeEnterEffect; // 0x160
	cocos2d::CCSprite* m_background; // 0x164
	float unk_0x168; // 0x168 background texture width * scale (wrap distance)
	bool unk_0x16c; // 0x16c ground animated in
	cocos2d::CCArray* m_sections; // 0x170
	cocos2d::CCArray* m_hazards; // 0x174
	cocos2d::CCArray* m_activeObjects; // 0x178
	cocos2d::CCArray* m_spawnObjects; // 0x17c
	cocos2d::CCArray* m_sortedSpawnObjects; // 0x180
	cocos2d::CCArray* m_objects; // 0x184
	cocos2d::CCArray* m_stateObjects; // 0x188
	cocos2d::CCParticleSystemQuad* m_glitter; // 0x18c
	cocos2d::CCDictionary* m_pickedUpItems; // 0x190
	cocos2d::CCArray* m_circleWaves; // 0x194
	AudioEffectsLayer* m_audioEffectsLayer; // 0x198
	float unk_0x19c; // 0x19c bottom ground target y
	float unk_0x1a0; // 0x1a0 top ground target y
	GJGroundLayer* m_groundBottom; // 0x1a4
	GJGroundLayer* m_groundTop; // 0x1a8 (scaleY -1)
	int unk_0x1ac; // 0x1ac not accessed by any 1.93 function (keeps the layout)
	int unk_0x1b0; // 0x1b0 not accessed by any 1.93 function (keeps the layout)
	bool m_playerDead; // 0x1b4
	bool unk_0x1b5; // 0x1b5 clamp camera x to >= 15
	bool m_cameraMovingX; // 0x1b6
	bool m_cameraMovingY; // 0x1b7
	bool unk_0x1b8; // 0x1b8
	int unk_0x1bc; // 0x1bc first visible section
	int unk_0x1c0; // 0x1c0 last visible section
	int unk_0x1c4; // 0x1c4 ball frame for rod objects
	float unk_0x1c8; // 0x1c8 bottom ground y that follows the camera (1 - camera y)
	bool unk_0x1cc; // 0x1cc bottom ground is moving
	float m_levelLength; // 0x1d0
	float unk_0x1d4; // 0x1d4 largest object start x
	cocos2d::CCLabelBMFont* m_attemptLabel; // 0x1d8
	bool m_shaking; // 0x1dc
	float m_shakeStrength; // 0x1e0
	bool m_showingHint; // 0x1e4
	float unk_0x1e8; // 0x1e8 previous camera offset
	float unk_0x1ec; // 0x1ec 1 or -1 (mirror)
	int unk_0x1f0; // 0x1f0 20, or 10 on low memory / FPS-trick devices
	cocos2d::CCDictionary* m_particles; // 0x1f4
	cocos2d::CCDictionary* m_claimedParticles; // 0x1f8
	cocos2d::CCArray* unk_0x1fc; // 0x1fc
	cocos2d::CCNode* unk_0x200; // 0x200 visible while visitWithColorFlash runs
	cocos2d::CCSprite* m_lineColorRef; // 0x204
	cocos2d::CCSprite* m_objColorRef; // 0x208
	cocos2d::CCSprite* m_gColorRef; // 0x20c
	cocos2d::CCSprite* m_3DLineColorRef; // 0x210
	cocos2d::CCSprite* m_custom01ColorRef; // 0x214
	cocos2d::CCSprite* m_custom02ColorRef; // 0x218
	cocos2d::CCSprite* m_custom03ColorRef; // 0x21c
	cocos2d::CCSprite* m_custom04ColorRef; // 0x220
	cocos2d::CCSprite* m_progressBar; // 0x224
	cocos2d::CCSprite* m_progressFill; // 0x228
	float unk_0x22c; // 0x22c progress fill width
	float unk_0x230; // 0x230 progress fill height
	float unk_0x234; // 0x234 third argument of playFlashEffect
	int unk_0x238; // 0x238 number of GravityEffectSprites (4, or 2 on low memory / FPS-trick devices)
	int unk_0x23c; // 0x23c running gravity effect count
	int unk_0x240; // 0x240
	cocos2d::CCArray* unk_0x244; // 0x244 GravityEffectSprites
	bool m_recordActions; // 0x248 level type == 2
	bool unk_0x249; // 0x249 pending press record (player 1)
	bool unk_0x24a; // 0x24a pending release record (player 1)
	bool unk_0x24b; // 0x24b pending press record (player 2)
	bool unk_0x24c; // 0x24c pending release record (player 2)
	std::string m_recordString; // 0x250
	cocos2d::CCArray* m_replayActions; // 0x254
	double m_replayTime; // 0x258
	// set by updateCustomColorBlend when the blend of that colour changes; handled by updateVisibility
	bool m_custom01BlendDirty; // 0x260
	bool m_custom02BlendDirty; // 0x261
	bool m_custom03BlendDirty; // 0x262
	bool m_custom04BlendDirty; // 0x263
	bool m_3DLineBlendDirty; // 0x264
	float unk_0x268; // 0x268 last bottom ground target y
	int unk_0x26c; // 0x26c
	bool unk_0x270; // 0x270 set by updateCamera when the mirror state changes
	bool m_meteringEnabled; // 0x271 the level uses a custom song (init enables GameSoundManager metering)
	CC_SYNTHESIZE(bool, m_playbackMode, PlaybackMode); // 0x272
	CC_SYNTHESIZE_READONLY(GameObject*, m_cameraPortal, CameraPortal); // 0x274
	CC_SYNTHESIZE_READONLY(GameObject*, m_dualModeCamera, DualModeCamera); // 0x278
	CC_SYNTHESIZE_READONLY(bool, m_isFlipped, IsFlipped); // 0x27c
	CC_SYNTHESIZE_READONLY(float, m_flipValue, FlipValue); // 0x280
	CC_SYNTHESIZE_READONLY(bool, m_dualMode, DualMode); // 0x284
	CC_SYNTHESIZE_READONLY(UILayer*, m_uiLayer, UILayer); // 0x288
	CC_SYNTHESIZE_READONLY(PlayerObject*, m_player, Player); // 0x28c
	CC_SYNTHESIZE_READONLY(PlayerObject*, m_player2, Player2); // 0x290
	CC_SYNTHESIZE_READONLY(GJGameLevel*, m_level, Level); // 0x294
	CC_SYNTHESIZE_READONLY(cocos2d::CCPoint, m_cameraPos, CameraPos); // 0x298
	CC_SYNTHESIZE_READONLY(bool, m_testMode, TestMode); // 0x2a0
	CC_SYNTHESIZE_READONLY(bool, m_practiceMode, PracticeMode); // 0x2a1
	CC_SYNTHESIZE(bool, m_isResetting, IsResetting); // 0x2a2
	CC_SYNTHESIZE_READONLY(cocos2d::CCSpriteBatchNode*, m_batchNode, BatchNode); // 0x2a4
	CC_SYNTHESIZE_READONLY(cocos2d::CCSpriteBatchNode*, m_batchNodeBottom, BatchNodeBottom); // 0x2a8
	CC_SYNTHESIZE_READONLY(cocos2d::CCSpriteBatchNode*, m_batchNodeAdd, BatchNodeAdd); // 0x2ac
	CC_SYNTHESIZE_READONLY(cocos2d::CCSpriteBatchNode*, m_batchNodeAddBottom, BatchNodeAddBottom); // 0x2b0
	CC_SYNTHESIZE_READONLY(cocos2d::CCSpriteBatchNode*, m_batchNodePlayer, BatchNodePlayer); // 0x2b4
	CC_SYNTHESIZE_READONLY(cocos2d::CCSpriteBatchNode*, m_batchNodeAddPlayer, BatchNodeAddPlayer); // 0x2b8
	CC_SYNTHESIZE_READONLY(cocos2d::CCLayer*, m_gameLayer, GameLayer); // 0x2bc
	CC_SYNTHESIZE_READONLY(cocos2d::CCArray*, m_bigActionContainer, BigActionContainer); // 0x2c0
	CC_SYNTHESIZE(bool, m_cleanReset, CleanReset); // 0x2c4
	CC_SYNTHESIZE(cocos2d::CCPoint, m_startPos, StartPos); // 0x2c8
	CC_SYNTHESIZE_READONLY(int, m_attempts, Attempts); // 0x2d0
	CC_SYNTHESIZE_READONLY(int, m_jumps, Jumps); // 0x2d4
	CC_SYNTHESIZE_READONLY(bool, m_didJump, DidJump); // 0x2d8
	CC_SYNTHESIZE_READONLY(float, m_clkTimer, ClkTimer); // 0x2dc
	CC_SYNTHESIZE(bool, m_showingEndLayer, ShowingEndLayer); // 0x2e0
	CC_SYNTHESIZE(bool, m_endTriggered, EndTriggered); // 0x2e1
	CC_SYNTHESIZE(bool, m_resetQueued, ResetQueued); // 0x2e2
	CC_SYNTHESIZE(int, m_lastRunPercent, LastRunPercent); // 0x2e4
	CC_SYNTHESIZE_READONLY(bool, m_didAwardStars, DidAwardStars); // 0x2e8
	// the ColorAction setters retain the new action and release the old one
	protected:
	ColorAction* m_activeBGColorAction; // 0x2ec
public:
	virtual ColorAction* getActiveBGColorAction() const;
	virtual void setActiveBGColorAction(ColorAction* action);
	protected:
	ColorAction* m_activeGColorAction; // 0x2f0
public:
	virtual ColorAction* getActiveGColorAction() const;
	virtual void setActiveGColorAction(ColorAction* action);
	protected:
	ColorAction* m_activeLineColorAction; // 0x2f4
public:
	virtual ColorAction* getActiveLineColorAction() const;
	virtual void setActiveLineColorAction(ColorAction* action);
	protected:
	ColorAction* m_activeObjColorAction; // 0x2f8
public:
	virtual ColorAction* getActiveObjColorAction() const;
	virtual void setActiveObjColorAction(ColorAction* action);
	protected:
	ColorAction* m_active3DLineColorAction; // 0x2fc
public:
	virtual ColorAction* getActive3DLineColorAction() const;
	virtual void setActive3DLineColorAction(ColorAction* action);
	protected:
	ColorAction* m_activeColor01Action; // 0x300
public:
	virtual ColorAction* getActiveColor01Action() const;
	virtual void setActiveColor01Action(ColorAction* action);
	protected:
	ColorAction* m_activeColor02Action; // 0x304
public:
	virtual ColorAction* getActiveColor02Action() const;
	virtual void setActiveColor02Action(ColorAction* action);
	protected:
	ColorAction* m_activeColor03Action; // 0x308
public:
	virtual ColorAction* getActiveColor03Action() const;
	virtual void setActiveColor03Action(ColorAction* action);
	protected:
	ColorAction* m_activeColor04Action; // 0x30c
public:
	virtual ColorAction* getActiveColor04Action() const;
	virtual void setActiveColor04Action(ColorAction* action);
	CC_SYNTHESIZE(bool, m_shouldRestartAfterStopped, ShouldRestartAfterStopped); // 0x310
	CC_SYNTHESIZE_READONLY(bool, m_customColor01Blend, CustomColor01Blend); // 0x311
	CC_SYNTHESIZE_READONLY(bool, m_customColor02Blend, CustomColor02Blend); // 0x312
	CC_SYNTHESIZE_READONLY(bool, m_customColor03Blend, CustomColor03Blend); // 0x313
	CC_SYNTHESIZE_READONLY(bool, m_customColor04Blend, CustomColor04Blend); // 0x314
	CC_SYNTHESIZE_READONLY(bool, m_customColor3DBlend, CustomColor3DBlend); // 0x315
};

#endif
