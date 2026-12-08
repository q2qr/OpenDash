#ifndef __GeometryDash__PlayerObject__
#define __GeometryDash__PlayerObject__

#include "cocos2d.h"
#include "GameObject.h"
#include "CheckpointObject.h"
#include "PlayerCheckpoint.h"
#include "GameplayDelegate.h"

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

// sizeof == 0x498 (operator new in PlayerObject::create @0x20ef40)
// Offsets below are the 1.93 x86 (i386 ABI, doubles 4-byte aligned) offsets.
class PlayerObject : public GameObject {
public:
	PlayerObject();
	virtual ~PlayerObject();
	static PlayerObject* create(int player, int ship, cocos2d::CCLayer* layer);
	bool init(int player, int ship, cocos2d::CCLayer* layer);

	virtual void update(float dt);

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
	void postCollision();
	void resetCollisionLog();
	void storeCollision(bool top, int id);
	void updateCollide(bool top, int id);
	void updateCollideTop(float y, int id);
	void updateCollideBottom(float y, int id);
	bool collidedWithObject(float dt, GameObject* obj);
	bool collidedWithObject(float dt, GameObject* obj, cocos2d::CCRect rect);
	bool preSlopeCollision(float dt, GameObject* obj);
	void collidedWithSlope(float dt, GameObject* obj);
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

	double unk_0x2fc; // 0x2fc clk time of the last slope collision (getModifiedSlopeYVel)
	bool unk_0x304; // 0x304 set by hitGround (after placing a streak point), cleared by placeStreakPoint
	cocos2d::CCObject* unk_0x308; // 0x308 value stored in the collision logs
	cocos2d::CCDictionary* unk_0x30c; // 0x30c collision log (top)
	cocos2d::CCDictionary* unk_0x310; // 0x310 collision log (bottom)
	int unk_0x314; // 0x314 last logged bottom id
	int unk_0x318; // 0x318 last logged top id
	bool unk_0x31c; // 0x31c
	bool unk_0x31d; // 0x31d
	GameObject* unk_0x320; // 0x320
	GameObject* unk_0x324; // 0x324
	float unk_0x328; // 0x328
	int unk_0x32c; // 0x32c
	bool unk_0x330; // 0x330
	cocos2d::CCArray* unk_0x334; // 0x334 particle systems (addAllParticles/removeAllParticles)
	int unk_0x338; // 0x338
	GhostType m_ghostType; // 0x33c
	GhostTrailEffect* m_ghostTrail; // 0x340

	cocos2d::CCSprite* m_iconSprite; // 0x344
	cocos2d::CCSprite* m_iconSpriteSecondary; // 0x348
	cocos2d::CCSprite* m_iconGlow; // 0x34c
	cocos2d::CCSprite* m_vehicleSprite; // 0x350
	cocos2d::CCSprite* m_vehicleSpriteSecondary; // 0x354
	cocos2d::CCSprite* m_vehicleSpriteThird; // 0x358
	cocos2d::CCSprite* m_vehicleGlow; // 0x35c
	cocos2d::CCSprite* unk_0x360; // 0x360 parent of the glow sprites (added to PlayLayer batchNodeAdd)
	cocos2d::CCMotionStreak* m_playerStreak; // 0x364
	HardStreak* m_hardStreak; // 0x368 wave (dart) trail

	double m_xVelocity; // 0x36c
	double m_jumpAccel; // 0x374
	double m_gravity; // 0x37c
	float unk_0x384; // 0x384 original life of m_dragEffect2
	float unk_0x388; // 0x388 clk time of the last mode toggle, used by isSafeMode

	bool unk_0x38c; // 0x38c true while resetObject/loadFromCheckpoint run (suppresses effects)
	bool unk_0x38d; // 0x38d set when the jump apex is reached
	bool unk_0x38e; // 0x38e set on jump, cleared by hitGround
	bool m_isPlayLayer; // 0x38f
	bool unk_0x390; // 0x390
	bool m_dragEffectActive; // 0x391
	bool m_dragEffect3Active; // 0x392
	bool unk_0x393; // 0x393
	bool unk_0x394; // 0x394 set by tryPlaceCheckpoint (markCheckpoint), cleared 0.1s later by updateCheckpointTest
	double unk_0x398; // 0x398 time of markCheckpoint
	double m_lastJumpTime; // 0x3a0
	double m_lastFlipTime; // 0x3a8
	bool unk_0x3b0; // 0x3b0
	bool unk_0x3b1; // 0x3b1 set by updateGlowColor (main colour is black); toggleDartMode then makes the streak black
	double unk_0x3b4; // 0x3b4
	double unk_0x3bc; // 0x3bc x offset to m_snapObject
	GameObject* m_snapObject; // 0x3c4
	CheckpointObject* m_pendingCheckpoint; // 0x3c8
	int unk_0x3cc; // 0x3cc frame counter for tryPlaceCheckpoint while flying
	cocos2d::CCPoint m_lastPosition; // 0x3d0

	cocos2d::CCParticleSystemQuad* m_dragEffect; // 0x3d8 dragEffect.plist (ground)
	cocos2d::CCParticleSystemQuad* m_dragEffect2; // 0x3dc dragEffect.plist (vehicle)
	cocos2d::CCParticleSystemQuad* m_dragEffect3; // 0x3e0 dragEffect.plist (ship fire)
	cocos2d::CCParticleSystemQuad* m_shipDragEffect; // 0x3e4 shipDragEffect.plist
	cocos2d::CCParticleSystemQuad* m_burstEffect; // 0x3e8 burstEffect.plist
	bool unk_0x3ec; // 0x3ec toggles between the two land effects
	cocos2d::CCParticleSystemQuad* m_landEffect1; // 0x3f0 landEffect.plist
	cocos2d::CCParticleSystemQuad* m_landEffect2; // 0x3f4 landEffect.plist
	float m_landEffectAngle; // 0x3f8
	float m_landEffectGravityY; // 0x3fc
	int m_streakID; // 0x400
	float unk_0x404; // 0x404
	float unk_0x408; // 0x408
	float unk_0x40c; // 0x40c
	bool unk_0x410; // 0x410
	bool unk_0x411; // 0x411
	float unk_0x414; // 0x414 collide top y
	float unk_0x418; // 0x418 collide bottom y
	bool unk_0x41c; // 0x41c set by activateStreak, cleared by deactivateStreak (streak active)
	bool unk_0x41d; // 0x41d set by hitGround after a jump; updateCheckpointTest then calls tryPlaceCheckpoint

	CC_SYNTHESIZE(bool, m_tookDamage, TookDamage); // 0x41e
	CC_SYNTHESIZE_READONLY(bool, m_upKeyDown, UpKeyDown); // 0x41f set by pushButton, cleared by releaseButton
	CC_SYNTHESIZE_READONLY(bool, m_upKeyPressed, UpKeyPressed); // 0x420 set by pushButton, consumed by a jump / bird flap / ring jump
	CC_SYNTHESIZE_READONLY(double, m_yVelocity, YVelocity); // 0x424
	CC_SYNTHESIZE(bool, m_onSlope, OnSlope); // 0x42c
	CC_SYNTHESIZE(bool, m_wasOnSlope, WasOnSlope); // 0x42d
	CC_SYNTHESIZE_READONLY(float, m_slopeYVel, SlopeYVel); // 0x430
	CC_SYNTHESIZE_READONLY(bool, m_flyMode, FlyMode); // 0x434
	CC_SYNTHESIZE_READONLY(bool, m_birdMode, BirdMode); // 0x435
	CC_SYNTHESIZE_READONLY(bool, m_rollMode, RollMode); // 0x436
	CC_SYNTHESIZE_READONLY(bool, m_dartMode, DartMode); // 0x437
	CC_SYNTHESIZE_READONLY(bool, m_gravityFlipped, GravityFlipped); // 0x438
	CC_SYNTHESIZE_READONLY(bool, m_isDead, IsDead); // 0x439
	CC_SYNTHESIZE_READONLY(bool, m_canJump, CanJump); // 0x43a
	CC_SYNTHESIZE_READONLY(float, m_playerScale, PlayerScale); // 0x43c
	CC_SYNTHESIZE_READONLY(float, m_timeMod, TimeMod); // 0x440
	CC_SYNTHESIZE(cocos2d::CCPoint, m_lastP, LastP); // 0x444
	CC_SYNTHESIZE(cocos2d::CCPoint, m_portalP, PortalP); // 0x44c
	CC_SYNTHESIZE(cocos2d::CCLayer*, m_gameLayer, GameLayer); // 0x454
	CC_SYNTHESIZE(bool, m_onGround, OnGround); // 0x458
	CC_SYNTHESIZE_READONLY(bool, m_isJumping, IsJumping); // 0x459
	CC_SYNTHESIZE_READONLY(bool, m_isLocked, IsLocked); // 0x45a
	CC_SYNTHESIZE(bool, m_allowRollJump, AllowRollJump); // 0x45b
	CC_SYNTHESIZE_READONLY(cocos2d::CCPoint, m_lastGroundPos, LastGroundPos); // 0x45c
	CC_SYNTHESIZE(GameObject*, m_touchedRing, TouchedRing); // 0x464
	CC_SYNTHESIZE(GameObject*, m_portalObject, PortalObject); // 0x468
	CC_SYNTHESIZE_READONLY(bool, m_hasJumped, HasJumped); // 0x46c
	CC_SYNTHESIZE_READONLY(bool, m_hasRingJumped, HasRingJumped); // 0x46d
	CC_SYNTHESIZE_READONLY(cocos2d::ccColor3B, m_glowColor1, GlowColor1); // 0x46e
	CC_SYNTHESIZE_READONLY(cocos2d::ccColor3B, m_glowColor2, GlowColor2); // 0x471
	CC_SYNTHESIZE(cocos2d::CCPoint, m_realPlayerPos, RealPlayerPos); // 0x474
	CC_SYNTHESIZE(bool, m_isSecondPlayer, IsSecondPlayer); // 0x47c
	CC_SYNTHESIZE(bool, m_dualMode, DualMode); // 0x47d
	CC_SYNTHESIZE(double, m_clkTimer, ClkTimer); // 0x480 (float in 1.8)
	CC_SYNTHESIZE(bool, m_disableEffects, DisableEffects); // 0x488
	CC_SYNTHESIZE(GameplayDelegate*, m_gameDelegate, GameDelegate); // 0x48c
	CC_SYNTHESIZE(float, m_audioScale, AudioScale); // 0x490
	CC_SYNTHESIZE(float, m_groundHeight, GroundHeight); // 0x494
};

#endif /* defined(__GeometryDash__PlayerObject__) */
