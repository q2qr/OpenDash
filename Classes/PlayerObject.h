#ifndef __GeometryDash__PlayerObject__
#define __GeometryDash__PlayerObject__

#include "cocos2d.h"
#include "GameObject.h"
#include "CheckpointObject.h"
#include "PlayerCheckpoint.h"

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

// sizeof == 0x454 (operator new in PlayerObject::create @0x1fbdb0)
// Offsets below are the 1.8 x86 (i386 ABI, doubles 4-byte aligned) offsets.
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

	void deactivateParticle();
	void addAllParticles();
	void removeAllParticles();

	void activateStreak();
	void deactivateStreak();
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

	void togglePlayerScale(bool scaled);
	void toggleGhostEffect(GhostType type);

	void touchedObject(GameObject* obj);

	void saveToCheckpoint(PlayerCheckpoint* check);
	void loadFromCheckpoint(PlayerCheckpoint* check);
	void tryPlaceCheckpoint();
	void removePendingCheckpoint();

	void speedUp();
	void speedDown();
	void gravityUp();
	void gravityDown();
	void yStartUp();
	void yStartDown();

	float unk_0x2e4; // 0x2e4 clk time of the last slope collision (getModifiedSlopeYVel)
	cocos2d::CCObject* unk_0x2e8; // 0x2e8 value stored in the collision logs
	cocos2d::CCDictionary* unk_0x2ec; // 0x2ec collision log (top)
	cocos2d::CCDictionary* unk_0x2f0; // 0x2f0 collision log (bottom)
	int unk_0x2f4; // 0x2f4 last logged bottom id
	int unk_0x2f8; // 0x2f8 last logged top id
	bool unk_0x2fc; // 0x2fc
	bool unk_0x2fd; // 0x2fd
	GameObject* unk_0x300; // 0x300
	GameObject* unk_0x304; // 0x304
	float unk_0x308; // 0x308
	int unk_0x30c; // 0x30c
	bool unk_0x310; // 0x310
	cocos2d::CCArray* unk_0x314; // 0x314 particle systems (addAllParticles/removeAllParticles)
	int unk_0x318; // 0x318
	GhostType m_ghostType; // 0x31c
	GhostTrailEffect* m_ghostTrail; // 0x320

	cocos2d::CCSprite* m_iconSprite; // 0x324
	cocos2d::CCSprite* m_iconSpriteSecondary; // 0x328
	cocos2d::CCSprite* m_iconGlow; // 0x32c
	cocos2d::CCSprite* m_vehicleSprite; // 0x330
	cocos2d::CCSprite* m_vehicleSpriteSecondary; // 0x334
	cocos2d::CCSprite* m_vehicleSpriteThird; // 0x338
	cocos2d::CCSprite* m_vehicleGlow; // 0x33c
	cocos2d::CCSprite* unk_0x340; // 0x340 parent of the glow sprites (added to PlayLayer batchNodeAdd)
	cocos2d::CCMotionStreak* m_playerStreak; // 0x344

	double m_xVelocity; // 0x348
	double m_jumpAccel; // 0x350
	double m_gravity; // 0x358
	float unk_0x360; // 0x360 original life of m_dragEffect2
	float unk_0x364; // 0x364 clk time of the last fly/bird/roll mode toggle, used by isSafeMode

	bool unk_0x368; // 0x368 true while resetObject/loadFromCheckpoint run (suppresses effects)
	bool unk_0x369; // 0x369 set when the jump apex is reached
	bool unk_0x36a; // 0x36a set on jump, cleared by hitGround, consumed by tryPlaceCheckpoint
	bool m_isPlayLayer; // 0x36b
	bool unk_0x36c; // 0x36c
	bool m_dragEffectActive; // 0x36d
	bool m_dragEffect3Active; // 0x36e
	bool unk_0x36f; // 0x36f
	float unk_0x370; // 0x370 1.0 after markCheckpoint
	float unk_0x374; // 0x374 time of markCheckpoint
	float m_lastJumpTime; // 0x378
	float m_lastFlipTime; // 0x37c
	bool unk_0x380; // 0x380
	double unk_0x384; // 0x384
	double unk_0x38c; // 0x38c x offset to m_snapObject
	GameObject* m_snapObject; // 0x394
	CheckpointObject* m_pendingCheckpoint; // 0x398
	int unk_0x39c; // 0x39c frame counter for tryPlaceCheckpoint while flying
	cocos2d::CCPoint m_lastPosition; // 0x3a0

	cocos2d::CCParticleSystemQuad* m_dragEffect; // 0x3a8 dragEffect.plist (ground)
	cocos2d::CCParticleSystemQuad* m_dragEffect2; // 0x3ac dragEffect.plist (vehicle)
	cocos2d::CCParticleSystemQuad* m_dragEffect3; // 0x3b0 dragEffect.plist (ship fire)
	cocos2d::CCParticleSystemQuad* m_shipDragEffect; // 0x3b4 shipDragEffect.plist
	cocos2d::CCParticleSystemQuad* m_burstEffect; // 0x3b8 burstEffect.plist
	bool unk_0x3bc; // 0x3bc toggles between the two land effects
	cocos2d::CCParticleSystemQuad* m_landEffect1; // 0x3c0 landEffect.plist
	cocos2d::CCParticleSystemQuad* m_landEffect2; // 0x3c4 landEffect.plist
	float m_landEffectAngle; // 0x3c8
	float m_landEffectGravityY; // 0x3cc
	int m_streakID; // 0x3d0
	float unk_0x3d4; // 0x3d4
	float unk_0x3d8; // 0x3d8
	float unk_0x3dc; // 0x3dc
	bool unk_0x3e0; // 0x3e0
	bool unk_0x3e1; // 0x3e1
	float unk_0x3e4; // 0x3e4 collide top y
	float unk_0x3e8; // 0x3e8 collide bottom y

	CC_SYNTHESIZE(bool, m_tookDamage, TookDamage); // 0x3ec
	CC_SYNTHESIZE_READONLY(bool, m_upKeyDown, UpKeyDown); // 0x3ed set by pushButton, cleared by releaseButton
	CC_SYNTHESIZE_READONLY(bool, m_upKeyPressed, UpKeyPressed); // 0x3ee set by pushButton, consumed by a jump / bird flap / ring jump
	CC_SYNTHESIZE_READONLY(double, m_yVelocity, YVelocity); // 0x3f0
	CC_SYNTHESIZE(bool, m_onSlope, OnSlope); // 0x3f8
	CC_SYNTHESIZE(bool, m_wasOnSlope, WasOnSlope); // 0x3f9
	CC_SYNTHESIZE_READONLY(float, m_slopeYVel, SlopeYVel); // 0x3fc
	CC_SYNTHESIZE_READONLY(bool, m_flyMode, FlyMode); // 0x400
	CC_SYNTHESIZE_READONLY(bool, m_birdMode, BirdMode); // 0x401
	CC_SYNTHESIZE_READONLY(bool, m_rollMode, RollMode); // 0x402
	CC_SYNTHESIZE_READONLY(bool, m_gravityFlipped, GravityFlipped); // 0x403
	CC_SYNTHESIZE_READONLY(bool, m_isDead, IsDead); // 0x404
	CC_SYNTHESIZE_READONLY(bool, m_canJump, CanJump); // 0x405
	CC_SYNTHESIZE_READONLY(float, m_playerScale, PlayerScale); // 0x408
	CC_SYNTHESIZE_READONLY(float, m_timeMod, TimeMod); // 0x40c
	CC_SYNTHESIZE(cocos2d::CCPoint, m_lastP, LastP); // 0x410
	CC_SYNTHESIZE(cocos2d::CCPoint, m_portalP, PortalP); // 0x418
	CC_SYNTHESIZE(cocos2d::CCLayer*, m_gameLayer, GameLayer); // 0x420
	CC_SYNTHESIZE(bool, m_onGround, OnGround); // 0x424
	CC_SYNTHESIZE_READONLY(bool, m_isJumping, IsJumping); // 0x425
	CC_SYNTHESIZE_READONLY(bool, m_isLocked, IsLocked); // 0x426
	CC_SYNTHESIZE(bool, m_allowRollJump, AllowRollJump); // 0x427
	CC_SYNTHESIZE_READONLY(cocos2d::CCPoint, m_lastGroundPos, LastGroundPos); // 0x428
	CC_SYNTHESIZE(GameObject*, m_touchedRing, TouchedRing); // 0x430
	CC_SYNTHESIZE(GameObject*, m_portalObject, PortalObject); // 0x434
	CC_SYNTHESIZE_READONLY(bool, m_hasJumped, HasJumped); // 0x438
	CC_SYNTHESIZE_READONLY(bool, m_hasRingJumped, HasRingJumped); // 0x439
	CC_SYNTHESIZE_READONLY(cocos2d::ccColor3B, m_glowColor1, GlowColor1); // 0x43a
	CC_SYNTHESIZE_READONLY(cocos2d::ccColor3B, m_glowColor2, GlowColor2); // 0x43d
	CC_SYNTHESIZE(cocos2d::CCPoint, m_realPlayerPos, RealPlayerPos); // 0x440
	CC_SYNTHESIZE(bool, m_isSecondPlayer, IsSecondPlayer); // 0x448
	CC_SYNTHESIZE(bool, m_dualMode, DualMode); // 0x449
	CC_SYNTHESIZE(float, m_clkTimer, ClkTimer); // 0x44c
	CC_SYNTHESIZE(bool, m_disableEffects, DisableEffects); // 0x450
};

#endif /* defined(__GeometryDash__PlayerObject__) */
