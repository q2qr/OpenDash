#ifndef _PLAY_LAYER_H
#define _PLAY_LAYER_H

#include "cocos2d.h"
#include "GJGameLevel.h"
#include "LevelSettingsObject.h"
#include "PlayerObject.h"
#include "GJGroundLayer.h"
#include "UILayer.h"
#include "EndPortalObject.h"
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

// global comparator used by resetLevel's qsort
int xComp(void const* a, void const* b);

// 1.3: sizeof == 0x2a0 (operator new in PlayLayer::create @0x13ff80, which memsets the object to 0 and inlines
// the constructor, so there is no user-provided constructor here: `new PlayLayer()` value-initializes).
// Offsets below are the 1.3 ARM offsets (cocos2d-x 2.0.1 CCLayer ends at 0x13c, CCPoint is 0x20 bytes there).
class PlayLayer : public cocos2d::CCLayer {
public:
	virtual ~PlayLayer();
	static cocos2d::CCScene* scene(GJGameLevel* level);
	static PlayLayer* create(GJGameLevel* level);
	bool init(GJGameLevel* level);

	virtual void update(float dt);
	virtual void onEnterTransitionDidFinish();
	virtual void onExit();
	virtual void updateTweenAction(float value, const char* key);

	void createObjectsFromSetup(std::string setup);
	void addToSection(GameObject* obj);
	void removeObjectFromSection(GameObject* obj);
	void reorderObjectSection(GameObject* obj);
	int sectionForPos(cocos2d::CCPoint pos);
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
	void showCompleteText();
	void showCompleteEffect();
	void spawnFirework();
	void spawnCircle();

	void checkCollisions(float dt);
	void checkSpawnObjects();
	void updateCamera(float dt);
	void updateVisibility();
	void updateAttempts();
	float getRelativeMod(cocos2d::CCPoint pos, float rightMod, float leftMod, float offset);
	void applyEnterEffect(GameObject* obj);
	void setActiveEnterEffect(EnterEffect effect);

	void moveCameraToPos(cocos2d::CCPoint pos);
	void cameraMoveX(float value, float duration, float rate);
	void cameraMoveY(float value, float duration, float rate);
	void shakeCamera(float duration);
	void stopCameraShake();

	void switchToFlyMode(GameObject* portal, bool instant);
	void switchToRollMode(GameObject* portal, bool instant);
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
	void toggleGlitter(bool visible);
	void togglePracticeMode(bool practice);
	void toggleAudioRain(bool active);
	void tintBackground(cocos2d::ccColor3B color, float duration);
	void tintGround(cocos2d::ccColor3B color, float duration);

	std::string getParticleKey(int objType, const char* file, int zOrder, cocos2d::tCCPositionType positionType);
	std::string getParticleKey2(std::string key);
	cocos2d::CCParticleSystemQuad* createParticle(int objType, const char* file, int zOrder, cocos2d::tCCPositionType positionType);
	cocos2d::CCParticleSystemQuad* claimParticle(std::string key);
	void unclaimParticle(const char* key, cocos2d::CCParticleSystemQuad* particle);

	CheckpointObject* createCheckpoint();
	void storeCheckpoint(CheckpointObject* checkpoint);
	void markCheckpoint();
	void removeLastCheckpoint();
	void loadLastCheckpoint();
	CheckpointObject* getLastCheckpoint();

	void startRecording();
	void tryStartRecord();

	float unk_0x110; // 0x13c fly/roll mode camera center y
	float unk_0x114; // 0x140 fly/roll mode camera y
	float unk_0x118; // 0x144 fly/roll mode floor y
	float unk_0x11c; // 0x148 fly/roll mode ceiling y
	LevelSettingsObject* m_levelSettings; // 0x14c
	EndPortalObject* m_endObject; // 0x150
	cocos2d::CCArray* m_checkpoints; // 0x154
	EnterEffect m_activeEnterEffect; // 0x158
	cocos2d::CCSprite* m_background; // 0x15c
	cocos2d::CCSprite* unk_0x140; // 0x160 whiteSquare60_001.png in m_flyGroundBottom
	cocos2d::CCSprite* unk_0x144; // 0x164 whiteSquare60_001.png in m_flyGroundTop
	cocos2d::CCSprite* unk_0x148; // 0x168 floorLine_001.png in m_flyGroundBottom
	cocos2d::CCSprite* unk_0x14c; // 0x16c floorLine_001.png in m_flyGroundTop
	GJGroundLayer* m_ground; // 0x170
	cocos2d::CCLayer* m_flyGroundBottom; // 0x174
	cocos2d::CCLayer* m_flyGroundTop; // 0x178
	float unk_0x15c; // 0x17c background texture width * scale (wrap distance)
	bool unk_0x160; // 0x180 fly ground animated in
	bool unk_0x161; // 0x181 roll ground animated in
	cocos2d::CCArray* m_sections; // 0x184
	cocos2d::CCArray* m_hazards; // 0x188
	cocos2d::CCArray* m_activeObjects; // 0x18c
	cocos2d::CCArray* m_spawnObjects; // 0x190
	cocos2d::CCArray* m_sortedSpawnObjects; // 0x194
	cocos2d::CCArray* m_objects; // 0x198
	cocos2d::CCArray* m_stateObjects; // 0x19c
	cocos2d::CCParticleSystemQuad* m_glitter; // 0x1a0
	AudioEffectsLayer* m_audioEffectsLayer; // 0x1a4
	float unk_0x190; // 0x1a8
	float unk_0x194; // 0x1ac
	GJGroundLayer* m_rollGroundBottom; // 0x1b0
	GJGroundLayer* m_rollGroundTop; // 0x1b4
	float unk_0x1a0; // 0x1b8 m_flyGroundBottom y
	float unk_0x1a4; // 0x1bc m_flyGroundTop y
	bool m_playerDead; // 0x1c0
	bool unk_0x1a9; // 0x1c1 clamp camera x
	bool m_cameraMovingX; // 0x1c2
	bool m_cameraMovingY; // 0x1c3
	bool unk_0x1ac; // 0x1c4
	int unk_0x1b0; // 0x1c8 first visible section
	int unk_0x1b4; // 0x1cc last visible section
	int unk_0x1b8; // 0x1d0 ball frame for rod objects
	cocos2d::ccColor3B m_activeGroundColor; // 0x1d4 set by tintGround
	float m_levelLength; // 0x1d8
	float unk_0x1c0; // 0x1dc largest object start x
	cocos2d::CCLabelBMFont* m_attemptLabel; // 0x1e0
	bool m_shaking; // 0x1e4
	float m_shakeStrength; // 0x1e8
	bool m_showingHint; // 0x1ec
	cocos2d::CCPoint m_realPlayerPos; // 0x1f0
	float unk_0x1d4; // 0x210 previous camera offset
	float unk_0x1d8; // 0x214 1 or -1 (mirror)
	cocos2d::CCDictionary* m_particles; // 0x218

	CC_SYNTHESIZE_READONLY(bool, m_isFlipped, IsFlipped); // 0x21c
	CC_SYNTHESIZE_READONLY(float, m_flipValue, FlipValue); // 0x220
	CC_SYNTHESIZE_READONLY(GameEffectsManager*, m_GEM, GEM); // 0x224
	CC_SYNTHESIZE_READONLY(UILayer*, m_uiLayer, UILayer); // 0x228
	CC_SYNTHESIZE_READONLY(PlayerObject*, m_player, Player); // 0x22c
	CC_SYNTHESIZE_READONLY(GJGameLevel*, m_level, Level); // 0x230
	CC_SYNTHESIZE_READONLY(cocos2d::CCPoint, m_cameraPos, CameraPos); // 0x234
	CC_SYNTHESIZE_READONLY(bool, m_testMode, TestMode); // 0x254
	CC_SYNTHESIZE_READONLY(bool, m_practiceMode, PracticeMode); // 0x255
	CC_SYNTHESIZE_READONLY(cocos2d::CCSpriteBatchNode*, m_batchNode, BatchNode); // 0x258
	CC_SYNTHESIZE_READONLY(cocos2d::CCSpriteBatchNode*, m_batchNodeAdd, BatchNodeAdd); // 0x25c
	CC_SYNTHESIZE_READONLY(cocos2d::CCLayer*, m_gameLayer, GameLayer); // 0x260
	CC_SYNTHESIZE_READONLY(cocos2d::ccColor3B, m_activeBGColor, ActiveBGColor); // 0x264
	CC_SYNTHESIZE(bool, m_cleanReset, CleanReset); // 0x267
	CC_SYNTHESIZE(cocos2d::CCPoint, m_startPos, StartPos); // 0x268
	CC_SYNTHESIZE_READONLY(int, m_attempts, Attempts); // 0x288
	CC_SYNTHESIZE(int, m_jumps, Jumps); // 0x28c
	CC_SYNTHESIZE_READONLY(float, m_clkTimer, ClkTimer); // 0x290
	CC_SYNTHESIZE(bool, m_showingEndLayer, ShowingEndLayer); // 0x294
	CC_SYNTHESIZE(bool, m_endTriggered, EndTriggered); // 0x295
	CC_SYNTHESIZE(bool, m_resetQueued, ResetQueued); // 0x296
	CC_SYNTHESIZE(int, m_lastRunPercent, LastRunPercent); // 0x298
	CC_SYNTHESIZE_READONLY(bool, m_didAwardStars, DidAwardStars); // 0x29c
	CC_SYNTHESIZE(bool, m_shouldRestartAfterStopped, ShouldRestartAfterStopped); // 0x29d
};

#endif
