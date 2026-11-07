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

class AudioEffectsLayer;
class GameEffectsManager;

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

// sizeof == 0x2ac (operator new in PlayLayer::create @0x1a95a0)
class PlayLayer : public cocos2d::CCLayer, public CCCircleWaveDelegate {
public:
	PlayLayer();
	virtual ~PlayLayer();
	static cocos2d::CCScene* scene(GJGameLevel* level);
	static PlayLayer* create(GJGameLevel* level);
	bool init(GJGameLevel* level);

	virtual void update(float dt);
	virtual void onEnterTransitionDidFinish();
	virtual void onExit();
	virtual void visit();
	virtual void updateTweenAction(float value, const char* key);
	virtual void circleWaveWillBeRemoved(CCCircleWave* wave);

	void createObjectsFromSetup(std::string setup);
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
	void pauseGame();
	void resume();
	void resumeAndRestart();
	void onQuit();
	void resetLevel();
	void fullReset();
	void delayedResetLevel();
	void destroyPlayer();
	void levelComplete();
	void showRetryLayer();
	void showEndLayer();
	void showHint();
	void showNewBest();
	void showCompleteText();
	void showCompleteEffect();
	void spawnFirework();
	void spawnCircle();
	void addCircle(CCCircleWave* wave);

	void checkCollisions(float dt);
	bool objectIntersectsCircle(GameObject* obj1, GameObject* obj2);
	void checkSpawnObjects();
	void updateCamera(float dt);
	void updateVisibility();
	void updateLevelColors();
	void updateProgressbar();
	void updateAttempts();
	void updateEffectPositions();
	void updateTintObjectsUseBlend(bool use);
	void incrementJumps();
	float timeForXPos(float xPos, bool useStartSpeedObjects);
	float getRelativeMod(cocos2d::CCPoint pos, float rightMod, float leftMod, float offset);
	float getRelativeModSpecial(cocos2d::CCPoint pos, float rightMod, float leftMod, float offset);
	void applyEnterEffect(GameObject* obj);
	void setActiveEnterEffect(EnterEffect effect);

	void moveCameraToPos(cocos2d::CCPoint pos);
	void cameraMoveX(float value, float duration, float rate);
	void cameraMoveY(float value, float duration, float rate);
	void shakeCamera(float duration);
	void stopCameraShake();

	void switchToFlyMode(GameObject* portal, bool instant, bool birdMode);
	void switchToRollMode(GameObject* portal, bool instant);
	void exitAirMode();
	void exitBirdMode();
	void exitFlyMode();
	void exitRollMode();
	void animateInFlyGround(bool instant);
	void animateOutFlyGround(bool instant);
	void animateOutFlyGroundFinished();
	void animateInRollGround(bool instant);
	void animateOutRollGround(bool instant);
	void animateOutRollGroundFinished();
	void toggleFlipped(bool flipped, bool instant);
	bool isFlipping();
	void flipFinished();
	void playGravityEffect(bool flipped);
	void gravityEffectFinished();

	void toggleGlitter(bool visible);
	void togglePracticeMode(bool practice);
	void toggleProgressbar();
	void toggleAudioRain(bool active);

	void tintBackground(cocos2d::ccColor3B color, float duration);
	void tintGround(cocos2d::ccColor3B color, float duration);
	void tintLine(cocos2d::ccColor3B color, float duration);
	void tintObjects(cocos2d::ccColor3B color, float duration);
	void tintColorObjects(cocos2d::ccColor3B color, float duration);
	cocos2d::ccColor3B getBGColor();
	cocos2d::ccColor3B getGColor();
	cocos2d::ccColor3B getLineColor();
	cocos2d::ccColor3B getObjColor();
	cocos2d::ccColor3B getTintObjColor();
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

	void recordAction(bool pressed);
	void saveRecordAction(bool pressed);
	void setupReplay(std::string replay);
	void updateReplay(float time);
	void startRecording();
	void tryStartRecord();

	float unk_0x110; // 0x110 fly mode camera center y (set by switchToFlyMode)
	float unk_0x114; // 0x114
	float unk_0x118; // 0x118 fly mode floor y
	float unk_0x11c; // 0x11c fly mode ceiling y
	bool unk_0x120; // 0x120 set before the first updateVisibility, cleared by it
	LevelSettingsObject* m_levelSettings; // 0x124
	EndPortalObject* m_endObject; // 0x128
	cocos2d::CCArray* m_checkpoints; // 0x12c
	cocos2d::CCArray* m_speedObjects; // 0x130 SpeedObjects added by addToSpeedObjects
	cocos2d::CCArray* m_startSpeedObjects; // 0x134 SpeedObjects built by createObjectsFromSetup
	EnterEffect m_activeEnterEffect; // 0x138
	cocos2d::CCSprite* m_background; // 0x13c
	cocos2d::CCSprite* unk_0x140; // 0x140 whiteSquare60_001.png in m_flyGroundBottom
	cocos2d::CCSprite* unk_0x144; // 0x144 whiteSquare60_001.png in m_flyGroundTop
	cocos2d::CCSprite* unk_0x148; // 0x148 floorLine_001.png in m_flyGroundBottom
	cocos2d::CCSprite* unk_0x14c; // 0x14c floorLine_001.png in m_flyGroundTop
	GJGroundLayer* m_ground; // 0x150
	GJFlyGroundLayer* m_flyGroundBottom; // 0x154
	GJFlyGroundLayer* m_flyGroundTop; // 0x158
	float unk_0x15c; // 0x15c background texture width * scale (wrap distance)
	bool unk_0x160; // 0x160 fly ground animated in
	bool unk_0x161; // 0x161 roll ground animated in
	cocos2d::CCArray* m_sections; // 0x164
	cocos2d::CCArray* m_hazards; // 0x168
	cocos2d::CCArray* m_activeObjects; // 0x16c
	cocos2d::CCArray* m_spawnObjects; // 0x170
	cocos2d::CCArray* m_sortedSpawnObjects; // 0x174
	cocos2d::CCArray* m_objects; // 0x178
	cocos2d::CCArray* m_stateObjects; // 0x17c
	cocos2d::CCParticleSystemQuad* m_glitter; // 0x180
	cocos2d::CCDictionary* m_pickedUpItems; // 0x184
	cocos2d::CCArray* m_circleWaves; // 0x188
	AudioEffectsLayer* m_audioEffectsLayer; // 0x18c
	float unk_0x190; // 0x190
	float unk_0x194; // 0x194
	GJGroundLayer* m_rollGroundBottom; // 0x198
	GJGroundLayer* m_rollGroundTop; // 0x19c
	float unk_0x1a0; // 0x1a0 m_flyGroundBottom y
	float unk_0x1a4; // 0x1a4 m_flyGroundTop y
	bool m_playerDead; // 0x1a8
	bool unk_0x1a9; // 0x1a9 clamp camera x to >= 15
	bool m_cameraMovingX; // 0x1aa
	bool m_cameraMovingY; // 0x1ab
	bool unk_0x1ac; // 0x1ac
	int unk_0x1b0; // 0x1b0 first visible section
	int unk_0x1b4; // 0x1b4 last visible section
	int unk_0x1b8; // 0x1b8 ball frame for rod objects
	float m_levelLength; // 0x1bc
	float unk_0x1c0; // 0x1c0 largest object start x
	cocos2d::CCLabelBMFont* m_attemptLabel; // 0x1c4
	bool m_shaking; // 0x1c8
	float m_shakeStrength; // 0x1cc
	bool m_showingHint; // 0x1d0
	float unk_0x1d4; // 0x1d4 previous camera offset
	float unk_0x1d8; // 0x1d8 1 or -1 (mirror)
	cocos2d::CCDictionary* m_particles; // 0x1dc
	cocos2d::CCDictionary* m_claimedParticles; // 0x1e0
	cocos2d::CCNode* unk_0x1e4; // 0x1e4 visible while visitWithColorFlash runs
	cocos2d::CCSprite* m_lineColorRef; // 0x1e8
	cocos2d::CCSprite* m_objColorRef; // 0x1ec
	cocos2d::CCSprite* m_gColorRef; // 0x1f0
	cocos2d::CCSprite* m_tintObjColorRef; // 0x1f4
	cocos2d::CCSprite* m_progressBar; // 0x1f8
	cocos2d::CCSprite* m_progressFill; // 0x1fc
	float unk_0x200; // 0x200 progress fill width
	float unk_0x204; // 0x204 progress fill height
	float unk_0x208; // 0x208 third argument of playFlashEffect
	int unk_0x20c; // 0x20c running gravity effect count
	bool m_recordActions; // 0x210 level type == 2
	bool unk_0x211; // 0x211 pending press record
	bool unk_0x212; // 0x212 pending release record
	std::string m_recordString; // 0x214
	cocos2d::CCArray* m_replayActions; // 0x218
	double m_replayTime; // 0x21c
	bool unk_0x224; // 0x224 colors dirty
	CC_SYNTHESIZE(bool, m_playbackMode, PlaybackMode); // 0x225
	CC_SYNTHESIZE_READONLY(cocos2d::CCPoint, m_realPlayerPos, RealPlayerPos); // 0x228
	CC_SYNTHESIZE_READONLY(GameObject*, m_cameraPortal, CameraPortal); // 0x230
	CC_SYNTHESIZE_READONLY(bool, m_isFlipped, IsFlipped); // 0x234
	CC_SYNTHESIZE_READONLY(float, m_flipValue, FlipValue); // 0x238
	CC_SYNTHESIZE_READONLY(GameEffectsManager*, m_GEM, GEM); // 0x23c
	CC_SYNTHESIZE_READONLY(UILayer*, m_uiLayer, UILayer); // 0x240
	CC_SYNTHESIZE_READONLY(PlayerObject*, m_player, Player); // 0x244
	CC_SYNTHESIZE_READONLY(GJGameLevel*, m_level, Level); // 0x248
	CC_SYNTHESIZE_READONLY(cocos2d::CCPoint, m_cameraPos, CameraPos); // 0x24c
	CC_SYNTHESIZE_READONLY(bool, m_testMode, TestMode); // 0x254
	CC_SYNTHESIZE_READONLY(bool, m_practiceMode, PracticeMode); // 0x255
	CC_SYNTHESIZE(bool, m_isResetting, IsResetting); // 0x256
	CC_SYNTHESIZE_READONLY(cocos2d::CCSpriteBatchNode*, m_batchNode, BatchNode); // 0x258
	CC_SYNTHESIZE_READONLY(cocos2d::CCSpriteBatchNode*, m_batchNodeBottom, BatchNodeBottom); // 0x25c
	CC_SYNTHESIZE_READONLY(cocos2d::CCSpriteBatchNode*, m_batchNodeAdd, BatchNodeAdd); // 0x260
	CC_SYNTHESIZE_READONLY(cocos2d::CCLayer*, m_gameLayer, GameLayer); // 0x264
	CC_SYNTHESIZE_READONLY(cocos2d::CCArray*, m_bigActionContainer, BigActionContainer); // 0x268
	CC_SYNTHESIZE(bool, m_cleanReset, CleanReset); // 0x26c
	CC_SYNTHESIZE(cocos2d::CCPoint, m_startPos, StartPos); // 0x270
	CC_SYNTHESIZE_READONLY(int, m_attempts, Attempts); // 0x278
	CC_SYNTHESIZE_READONLY(int, m_jumps, Jumps); // 0x27c
	CC_SYNTHESIZE_READONLY(bool, m_didJump, DidJump); // 0x280
	CC_SYNTHESIZE_READONLY(float, m_clkTimer, ClkTimer); // 0x284
	CC_SYNTHESIZE(bool, m_showingEndLayer, ShowingEndLayer); // 0x288
	CC_SYNTHESIZE(bool, m_endTriggered, EndTriggered); // 0x289
	CC_SYNTHESIZE(bool, m_resetQueued, ResetQueued); // 0x28a
	CC_SYNTHESIZE(int, m_lastRunPercent, LastRunPercent); // 0x28c
	CC_SYNTHESIZE_READONLY(bool, m_didAwardStars, DidAwardStars); // 0x290
	protected:
	ColorAction* m_activeBGColorAction; // 0x294
public:
	virtual ColorAction* getActiveBGColorAction() const;
	virtual void setActiveBGColorAction(ColorAction* action);
	protected:
	ColorAction* m_activeGColorAction; // 0x298
public:
	virtual ColorAction* getActiveGColorAction() const;
	virtual void setActiveGColorAction(ColorAction* action);
	protected:
	ColorAction* m_activeLineColorAction; // 0x29c
public:
	virtual ColorAction* getActiveLineColorAction() const;
	virtual void setActiveLineColorAction(ColorAction* action);
	protected:
	ColorAction* m_activeObjColorAction; // 0x2a0
public:
	virtual ColorAction* getActiveObjColorAction() const;
	virtual void setActiveObjColorAction(ColorAction* action);
	protected:
	ColorAction* m_activeTintObjColorAction; // 0x2a4
public:
	virtual ColorAction* getActiveTintObjColorAction() const;
	virtual void setActiveTintObjColorAction(ColorAction* action);
	CC_SYNTHESIZE(bool, m_shouldRestartAfterStopped, ShouldRestartAfterStopped); // 0x2a8
	CC_SYNTHESIZE_READONLY(bool, m_tintObjectsUseBlend, TintObjectsUseBlend); // 0x2a9
};

#endif
