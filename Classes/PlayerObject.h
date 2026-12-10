#ifndef __GeometryDash__PlayerObject__
#define __GeometryDash__PlayerObject__

#include "cocos2d.h"
#include "GameObject.h"
#include "CheckpointObject.h"
#include "PlayerCheckpoint.h"
#include "AnimatedSpriteDelegate.h"

enum class PlayerButton {
	None = 0,
	Jump = 1
};

enum class GhostType {
	Disabled = 0,
	Enabled = 1,
};

// GD/Classes/GhostTrailEffect.h
class GhostTrailEffect;
class HardStreak;
class GJRobotSprite;

// sizeof == 0x56c (operator new in PlayerObject::create @0x2633d0)
// Offsets below are the 2.011 x86 (i386 ABI, doubles 4-byte aligned) offsets; GameObject ends at 0x3a4,
// the AnimatedSpriteDelegate vptr is at 0x3a4.
class PlayerObject : public GameObject, public AnimatedSpriteDelegate {
public:
	PlayerObject();
	virtual ~PlayerObject();
	static PlayerObject* create(int player, int ship, cocos2d::CCLayer* layer);
	bool init(int player, int ship, cocos2d::CCLayer* layer);

	virtual void update(float dt);
	virtual void animationFinished(const char* animation);

	void pushButton(PlayerButton button);
	void releaseButton(PlayerButton button);
	bool buttonDown(PlayerButton button);

	void lockPlayer();
	bool isFlying();
	void logValues();
	void playerDestroyed(bool arg);

	void playBurstEffect();
	void stopBurstEffect();

	void spawnCircle();
	void spawnDualCircle();
	void spawnPortalCircle(cocos2d::ccColor3B color, float radius);
	void spawnScaleCircle();
	void spawnFromPlayer(PlayerObject* player);
	void copyAttributes(PlayerObject* player);

	void updateJump(float dt);
	void updateShipRotation(float dt);
	void updateRotation(float dt);
	void updateRotation(float dt, float rotation);
	void updateSlopeRotation(float dt);
	void updateSlopeYVelocity(float dt);
	float getModifiedSlopeYVel();
	float convertToClosestRotation(float rotation);
	void updateGlowColor();
	void updateTimeMod(float timeMod);

	void updatePlayerGlow();
	void updatePlayerScale();

	void updatePlayerFrame(int frame);
	void updatePlayerShipFrame(int frame);
	void updatePlayerRollFrame(int frame);
	void updatePlayerBirdFrame(int frame);
	void updatePlayerDartFrame(int frame);

	void deactivateParticle();
	void addAllParticles();
	void removeAllParticles();
	void resetAllParticles();

	void activateStreak();
	void deactivateStreak();
	void fadeOutStreak2(float duration);
	void placeStreakPoint();
	void resetStreak();
	void setupStreak();

	virtual void resetObject();
	void resetPlayerIcon();

	bool levelFlipping();
	void levelWillFlip();
	void levelFlipFinished();

	virtual void setColor(const cocos2d::ccColor3B& color);
	void setSecondColor(const cocos2d::ccColor3B& color);
	cocos2d::ccColor3B getSecondColor();
	virtual void setVisible(bool visible);
	virtual void setScale(float scale);
	virtual void setScaleX(float scale);
	virtual void setScaleY(float scale);
	virtual void setRotation(float rotation);
	virtual void setOpacity(GLubyte opacity);
	virtual void setPosition(const cocos2d::CCPoint& position);
	virtual void setFlipX(bool flip);
	virtual void setFlipY(bool flip);
	virtual cocos2d::CCPoint getRealPosition();
	virtual OBB2D* getOrientedBox();

	int flipMod();
	void incrementJumps();
	bool playerIsFalling();
	bool isSafeFlip(float time);
	bool isSafeMode(float time);
	bool isBoostValid(float yVel);
	void hitGround(bool arg);
	void specialGroundHit();
	void ringJump();
	void propellPlayer(float power);
	void boostPlayer(float power);
	void pushDown();
	void flipGravity(bool flip, bool noEffect);
	void hardFlipGravity();

	void preCollision();
	void postCollision(float dt);
	void resetCollisionLog();
	void storeCollision(bool top, int id);
	void updateCollide(bool top, int id);
	void updateCollideTop(float y, int id);
	void updateCollideBottom(float y, int id);
	bool collidedWithObject(float dt, GameObject* obj);
	bool collidedWithObject(float dt, GameObject* obj, cocos2d::CCRect rect);
	bool preSlopeCollision(float dt, GameObject* obj);
	void collidedWithSlope(float dt, GameObject* obj, bool unk);
	bool testForMoving(float dt, GameObject* obj);
	void pushPlayer(float distance);
	void playerTeleported();
	void checkSnapJumpToObject(GameObject* obj);

	void runRotateAction(bool arg);
	void runNormalRotation();
	void runBallRotation(float arg);
	void runBallRotation2();
	void stopRotation(bool arg);

	void toggleFlyMode(bool enable);
	void toggleRollMode(bool enable);
	void toggleBirdMode(bool enable);
	void toggleDartMode(bool enable);
	void toggleRobotMode(bool enable);
	void updatePlayerRobotFrame(int frame);
	void updateRobotAnimationSpeed();
	void switchedToMode(GameObjectType mode);

	void togglePlayerScale(bool scaled);
	void toggleGhostEffect(GhostType type);

	void touchedObject(GameObject* obj);

	void saveToCheckpoint(PlayerCheckpoint* check);
	void loadFromCheckpoint(PlayerCheckpoint* check);
	void tryPlaceCheckpoint();
	void removePendingCheckpoint();
	void updateCheckpointTest();

	void speedUp();
	void speedDown();
	void gravityUp();
	void gravityDown();
	void yStartUp();
	void yStartDown();

	double unk_0x3a8; // 0x3a8 clk time of the last slope collision (getModifiedSlopeYVel)
	bool unk_0x3b0; // 0x3b0 set by hitGround (after placing a streak point), cleared by placeStreakPoint
	cocos2d::CCObject* unk_0x3b4; // 0x3b4 value stored in the collision logs
	cocos2d::CCDictionary* unk_0x3b8; // 0x3b8 collision log (top)
	cocos2d::CCDictionary* unk_0x3bc; // 0x3bc collision log (bottom)
	GameObject* unk_0x3c0; // 0x3c0 new in 2.0: slope the player stands on (collidedWithSlope; postCollision sticks to it when it moves)
	GameObject* unk_0x3c4; // 0x3c4 new in 2.0: moving object found by testForMoving (cleared by postCollision)
	CC_SYNTHESIZE_READONLY(GameObject*, m_lastGroundObject, LastGroundObject); // 0x3c8
	CC_SYNTHESIZE_READONLY(int, m_currentIcon, CurrentIcon); // 0x3cc player frame passed to init
	float unk_0x3d0; // 0x3d0 new in 2.0: y push of a moving object this frame (collidedWithObject, collidedWithSlope; postCollision moves it to unk_0x3d4)
	float unk_0x3d4; // 0x3d4 new in 2.0: previous frame's unk_0x3d0 (postCollision boosts with it)

	CC_SYNTHESIZE_READONLY(bool, m_didStick, DidStick); // 0x3d8
	int unk_0x3dc; // 0x3dc last logged bottom id
	int unk_0x3e0; // 0x3e0 last logged top id
	bool unk_0x3e4; // 0x3e4
	bool unk_0x3e5; // 0x3e5
	GameObject* unk_0x3e8; // 0x3e8
	GameObject* unk_0x3ec; // 0x3ec
	float unk_0x3f0; // 0x3f0
	int unk_0x3f4; // 0x3f4
	bool unk_0x3f8; // 0x3f8
	cocos2d::CCArray* unk_0x3fc; // 0x3fc particle systems (addAllParticles/removeAllParticles)
	bool unk_0x400; // 0x400 new in 2.0 (setupStreak, updateGlowColor, updatePlayerGlow)
	int unk_0x404; // 0x404
	GhostType m_ghostType; // 0x408
	GhostTrailEffect* m_ghostTrail; // 0x40c

	cocos2d::CCSprite* m_iconSprite; // 0x410
	cocos2d::CCSprite* m_iconSpriteSecondary; // 0x414
	cocos2d::CCSprite* m_iconGlow; // 0x418
	cocos2d::CCSprite* m_vehicleSprite; // 0x41c
	cocos2d::CCSprite* m_vehicleSpriteSecondary; // 0x420
	cocos2d::CCSprite* m_vehicleSpriteThird; // 0x424
	cocos2d::CCSprite* m_vehicleGlow; // 0x428
	cocos2d::CCSprite* unk_0x42c; // 0x42c parent of the glow sprites (added to PlayLayer batchNodeAdd)
	cocos2d::CCMotionStreak* m_playerStreak; // 0x430
	HardStreak* m_hardStreak; // 0x434 wave (dart) trail

	CC_SYNTHESIZE_READONLY(double, m_xVelocity, PlayerXVelocity); // 0x438
	double m_jumpAccel; // 0x440
	double m_gravity; // 0x448
	float unk_0x450; // 0x450 original life of m_dragEffect2
	float unk_0x454; // 0x454 clk time of the last mode toggle, used by isSafeMode

	bool unk_0x458; // 0x458 true while resetObject/loadFromCheckpoint run (suppresses effects)
	bool unk_0x459; // 0x459 set when the jump apex is reached
	bool unk_0x45a; // 0x45a set on jump, cleared by hitGround
	bool m_isPlayLayer; // 0x45b
	bool unk_0x45c; // 0x45c
	bool m_dragEffectActive; // 0x45d
	bool m_dragEffect3Active; // 0x45e
	bool unk_0x45f; // 0x45f
	bool unk_0x460; // 0x460 set by tryPlaceCheckpoint (markCheckpoint), cleared 0.1s later by updateCheckpointTest
	double unk_0x464; // 0x464 time of markCheckpoint
	double m_lastJumpTime; // 0x46c
	double m_lastFlipTime; // 0x474
	bool unk_0x47c; // 0x47c
	bool unk_0x47d; // 0x47d set by updateGlowColor (main colour is black); toggleDartMode then makes the streak black
	float unk_0x480; // 0x480 float in 2.011 (updateJump, update; toggleRobotMode sets 1.5)
	int unk_0x484; // 0x484 TODO: type unclear (only zeroed by the ctor)
	double unk_0x488; // 0x488 x offset to m_snapObject
	int unk_0x490; // 0x490 new in 2.0; only zeroed by the ctor
	GameObject* m_snapObject; // 0x494
	CheckpointObject* m_pendingCheckpoint; // 0x498
	int unk_0x49c; // 0x49c frame counter for tryPlaceCheckpoint while flying
	GJRobotSprite* m_robotSprite; // 0x4a0
	bool unk_0x4a4; // 0x4a4 new in 2.0 (specialGroundHit, update, updateJump)

	cocos2d::CCParticleSystemQuad* m_dragEffect; // 0x4a8 dragEffect.plist (ground)
	cocos2d::CCParticleSystemQuad* m_dragEffect2; // 0x4ac dragEffect.plist (vehicle)
	cocos2d::CCParticleSystemQuad* m_dragEffect3; // 0x4b0 dragEffect.plist (ship fire)
	cocos2d::CCParticleSystemQuad* m_shipDragEffect; // 0x4b4 shipDragEffect.plist
	cocos2d::CCParticleSystemQuad* m_burstEffect; // 0x4b8 burstEffect.plist
	cocos2d::CCParticleSystemQuad* m_burstEffect2; // 0x4bc burstEffect2.plist (new in 2.0)
	bool unk_0x4c0; // 0x4c0 toggles between the two land effects
	cocos2d::CCParticleSystemQuad* m_landEffect1; // 0x4c4 landEffect.plist
	cocos2d::CCParticleSystemQuad* m_landEffect2; // 0x4c8 landEffect.plist
	float m_landEffectAngle; // 0x4cc
	float m_landEffectGravityY; // 0x4d0
	int m_streakID; // 0x4d4
	float unk_0x4d8; // 0x4d8
	float unk_0x4dc; // 0x4dc
	float unk_0x4e0; // 0x4e0
	bool unk_0x4e4; // 0x4e4 new in 2.0 (collidedWithSlope, resetObject)
	bool unk_0x4e5; // 0x4e5 new in 2.0 (collidedWithSlope)
	bool unk_0x4e6; // 0x4e6
	bool unk_0x4e7; // 0x4e7
	float unk_0x4e8; // 0x4e8 collide top y
	float unk_0x4ec; // 0x4ec collide bottom y
	bool unk_0x4f0; // 0x4f0 set by activateStreak, cleared by deactivateStreak (streak active)
	bool unk_0x4f1; // 0x4f1 set by hitGround after a jump; updateCheckpointTest then calls tryPlaceCheckpoint

	CC_SYNTHESIZE(bool, m_tookDamage, TookDamage); // 0x4f2
	CC_SYNTHESIZE_READONLY(bool, m_upKeyDown, UpKeyDown); // 0x4f3 set by pushButton, cleared by releaseButton
	CC_SYNTHESIZE_READONLY(bool, m_upKeyPressed, UpKeyPressed); // 0x4f4 set by pushButton, consumed by a jump / bird flap / ring jump
	bool unk_0x4f5; // 0x4f5 new in 2.0: set by releaseButton, cleared by updateJump (robot boost); not initialized by the ctor

	CC_SYNTHESIZE_READONLY(double, m_yVelocity, YVelocity); // 0x4f8
	CC_SYNTHESIZE(bool, m_onSlope, OnSlope); // 0x500
	CC_SYNTHESIZE(bool, m_wasOnSlope, WasOnSlope); // 0x501
	CC_SYNTHESIZE_READONLY(float, m_slopeYVel, SlopeYVel); // 0x504
	CC_SYNTHESIZE_READONLY(bool, m_flyMode, FlyMode); // 0x508
	CC_SYNTHESIZE_READONLY(bool, m_birdMode, BirdMode); // 0x509
	CC_SYNTHESIZE_READONLY(bool, m_rollMode, RollMode); // 0x50a
	CC_SYNTHESIZE_READONLY(bool, m_dartMode, DartMode); // 0x50b
	CC_SYNTHESIZE_READONLY(bool, m_robotMode, RobotMode); // 0x50c
	CC_SYNTHESIZE_READONLY(bool, m_gravityFlipped, GravityFlipped); // 0x50d
	CC_SYNTHESIZE_READONLY(bool, m_isDead, IsDead); // 0x50e
	CC_SYNTHESIZE_READONLY(bool, m_canJump, CanJump); // 0x50f
	CC_SYNTHESIZE_READONLY(float, m_playerScale, PlayerScale); // 0x510
	CC_SYNTHESIZE_READONLY(float, m_timeMod, TimeMod); // 0x514
	CC_SYNTHESIZE(cocos2d::CCPoint, m_lastP, LastP); // 0x518
	CC_SYNTHESIZE(cocos2d::CCPoint, m_portalP, PortalP); // 0x520
	CC_SYNTHESIZE(cocos2d::CCLayer*, m_gameLayer, GameLayer); // 0x528
	CC_SYNTHESIZE(bool, m_onGround, OnGround); // 0x52c
	CC_SYNTHESIZE_READONLY(bool, m_isJumping, IsJumping); // 0x52d
	CC_SYNTHESIZE_READONLY(bool, m_isLocked, IsLocked); // 0x52e
	CC_SYNTHESIZE(cocos2d::CCPoint, m_lastGroundPos, LastGroundPos); // 0x530
	CC_SYNTHESIZE(GameObject*, m_touchedRing, TouchedRing); // 0x538
	CC_SYNTHESIZE(GameObject*, m_portalObject, PortalObject); // 0x53c
	CC_SYNTHESIZE_READONLY(bool, m_hasJumped, HasJumped); // 0x540
	CC_SYNTHESIZE_READONLY(bool, m_hasRingJumped, HasRingJumped); // 0x541
	CC_SYNTHESIZE_READONLY(cocos2d::ccColor3B, m_glowColor1, GlowColor1); // 0x542
	CC_SYNTHESIZE_READONLY(cocos2d::ccColor3B, m_glowColor2, GlowColor2); // 0x545
	CC_SYNTHESIZE(cocos2d::CCPoint, m_realPlayerPos, RealPlayerPos); // 0x548
	CC_SYNTHESIZE(bool, m_isSecondPlayer, IsSecondPlayer); // 0x550
	CC_SYNTHESIZE(bool, m_dualMode, DualMode); // 0x551
	CC_SYNTHESIZE(double, m_clkTimer, ClkTimer); // 0x554
	CC_SYNTHESIZE(bool, m_disableEffects, DisableEffects); // 0x55c
	CC_SYNTHESIZE(float, m_audioScale, AudioScale); // 0x560
	CC_SYNTHESIZE(float, m_groundHeight, GroundHeight); // 0x564
	CC_SYNTHESIZE_READONLY(float, m_lastYVel, LastYVel); // 0x568
};

#endif /* defined(__GeometryDash__PlayerObject__) */
