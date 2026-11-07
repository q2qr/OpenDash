#ifndef __GeometryDash__PlayerObject__
#define __GeometryDash__PlayerObject__

#include "cocos2d.h"
#include "GameObject.h"
#include "CheckpointObject.h"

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

// sizeof == 0x3bc (operator new in PlayerObject::create @0x1c4430)
// Offsets below are the 1.71 x86 (i386 ABI, doubles 4-byte aligned) offsets.
class PlayerObject : public GameObject {
public:
	PlayerObject();
	virtual ~PlayerObject();
	static PlayerObject* create(int player, int ship, cocos2d::CCLayer* layer);
	bool init(int player, int ship, cocos2d::CCLayer* layer);

	virtual void update(float dt);

	void pushButton(PlayerButton button);
	void releaseButton(PlayerButton button);

	void lockPlayer();
	bool isFlying();
	void logValues();
	void playerDestroyed();

	void playBurstEffect();
	void stopBurstEffect();

	void spawnCircle();
	void spawnPortalCircle(cocos2d::ccColor3B color, float radius);
	void spawnScaleCircle();

	void updateJump(float dt);
	void updateShipRotation(float dt);
	void updateGlowColor();
	void updateTimeMod(float timeMod);

	void updatePlayerGlow();
	void updatePlayerScale();

	void updatePlayerFrame(int frame);
	void updatePlayerShipFrame(int frame);
	void updatePlayerRollFrame(int frame);
	void updatePlayerBirdFrame(int frame);

	void deactivateParticle();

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

	int flipMod();
	void incrementJumps();
	bool playerIsFalling();
	bool isSafeFlip();
	void hitGround(bool arg);
	void ringJump();
	void propellPlayer(float power);
	void flipGravity(bool flip, bool noEffect);

	void collidedWithObject(float dt, GameObject* obj);
	void checkSnapJumpToObject(GameObject* obj);

	void runRotateAction();
	void runNormalRotation();
	void runBallRotation();
	void runBallRotation2();
	void stopRotation();

	void toggleFlyMode(bool enable);
	void toggleRollMode(bool enable);
	void toggleBirdMode(bool enable);

	void togglePlayerScale(bool scaled);
	void toggleGhostEffect(GhostType type);

	void touchedObject(GameObject* obj);

	void saveToCheckpoint(CheckpointObject* check);
	void loadFromCheckpoint(CheckpointObject* check);
	void tryPlaceCheckpoint();
	void removePendingCheckpoint();

	void speedUp();
	void speedDown();
	void gravityUp();
	void gravityDown();
	void yStartUp();
	void yStartDown();

	int unk_0x2bc; // 0x2bc
	GhostType m_ghostType; // 0x2c0
	GhostTrailEffect* m_ghostTrail; // 0x2c4

	cocos2d::CCSprite* m_iconSprite; // 0x2c8
	cocos2d::CCSprite* m_iconSpriteSecondary; // 0x2cc
	cocos2d::CCSprite* m_iconGlow; // 0x2d0
	cocos2d::CCSprite* m_vehicleSprite; // 0x2d4
	cocos2d::CCSprite* m_vehicleSpriteSecondary; // 0x2d8
	cocos2d::CCSprite* m_vehicleSpriteThird; // 0x2dc
	cocos2d::CCSprite* m_vehicleGlow; // 0x2e0
	cocos2d::CCSprite* unk_0x2e4; // 0x2e4 parent of the glow sprites (added to PlayLayer batchNodeAdd)
	cocos2d::CCMotionStreak* m_playerStreak; // 0x2e8

	double m_xVelocity; // 0x2ec
	double m_jumpAccel; // 0x2f4
	double m_gravity; // 0x2fc
	float unk_0x304; // 0x304 original life of m_dragEffect2

	bool unk_0x308; // 0x308 true while resetObject/loadFromCheckpoint run (suppresses effects)
	bool m_canJump; // 0x309
	bool m_isHolding; // 0x30a set by pushButton, cleared by releaseButton
	bool unk_0x30b; // 0x30b set when the jump apex is reached
	bool unk_0x30c; // 0x30c set on jump, cleared by hitGround, consumed by tryPlaceCheckpoint
	bool m_isPlayLayer; // 0x30d
	bool unk_0x30e; // 0x30e set by pushButton, consumed by a jump / bird flap / ring jump
	bool unk_0x30f; // 0x30f
	bool m_dragEffectActive; // 0x310
	bool m_dragEffect3Active; // 0x311
	bool unk_0x312; // 0x312
	float unk_0x314; // 0x314 1.0 after markCheckpoint
	float unk_0x318; // 0x318 time of markCheckpoint
	float m_lastJumpTime; // 0x31c
	float m_lastFlipTime; // 0x320
	double m_yVelocity; // 0x324
	double unk_0x32c; // 0x32c
	double unk_0x334; // 0x334 x offset to m_snapObject
	GameObject* m_snapObject; // 0x33c
	CheckpointObject* m_pendingCheckpoint; // 0x340
	int unk_0x344; // 0x344 frame counter for tryPlaceCheckpoint while flying
	cocos2d::CCPoint m_lastPosition; // 0x348

	cocos2d::CCParticleSystemQuad* m_dragEffect; // 0x350 dragEffect.plist (ground)
	cocos2d::CCParticleSystemQuad* m_dragEffect2; // 0x354 dragEffect.plist (vehicle)
	cocos2d::CCParticleSystemQuad* m_dragEffect3; // 0x358 dragEffect.plist (ship fire)
	cocos2d::CCParticleSystemQuad* m_shipDragEffect; // 0x35c shipDragEffect.plist
	cocos2d::CCParticleSystemQuad* m_burstEffect; // 0x360 burstEffect.plist
	bool unk_0x364; // 0x364 toggles between the two land effects
	cocos2d::CCParticleSystemQuad* m_landEffect1; // 0x368 landEffect.plist
	cocos2d::CCParticleSystemQuad* m_landEffect2; // 0x36c landEffect.plist
	float m_landEffectAngle; // 0x370
	float m_landEffectGravityY; // 0x374
	int m_streakID; // 0x378

	CC_SYNTHESIZE_READONLY(bool, m_flyMode, FlyMode); // 0x37c
	CC_SYNTHESIZE_READONLY(bool, m_birdMode, BirdMode); // 0x37d
	CC_SYNTHESIZE_READONLY(bool, m_rollMode, RollMode); // 0x37e
	CC_SYNTHESIZE_READONLY(bool, m_gravityFlipped, GravityFlipped); // 0x37f
	CC_SYNTHESIZE_READONLY(bool, m_isDead, IsDead); // 0x380
	CC_SYNTHESIZE_READONLY(float, m_playerScale, PlayerScale); // 0x384
	CC_SYNTHESIZE_READONLY(float, m_timeMod, TimeMod); // 0x388
	CC_SYNTHESIZE(cocos2d::CCPoint, m_lastP, LastP); // 0x38c
	CC_SYNTHESIZE(cocos2d::CCPoint, m_portalP, PortalP); // 0x394
	CC_SYNTHESIZE(cocos2d::CCLayer*, m_gameLayer, GameLayer); // 0x39c
	CC_SYNTHESIZE(bool, m_onGround, OnGround); // 0x3a0
	CC_SYNTHESIZE_READONLY(bool, m_isJumping, IsJumping); // 0x3a1
	CC_SYNTHESIZE_READONLY(bool, m_isLocked, IsLocked); // 0x3a2
	CC_SYNTHESIZE_READONLY(cocos2d::CCPoint, m_lastGroundPos, LastGroundPos); // 0x3a4
	CC_SYNTHESIZE(GameObject*, m_touchedRing, TouchedRing); // 0x3ac
	CC_SYNTHESIZE(GameObject*, m_portalObject, PortalObject); // 0x3b0
	CC_SYNTHESIZE_READONLY(bool, m_hasJumped, HasJumped); // 0x3b4
	CC_SYNTHESIZE_READONLY(bool, m_hasRingJumped, HasRingJumped); // 0x3b5
	CC_SYNTHESIZE_READONLY(cocos2d::ccColor3B, m_glowColor1, GlowColor1); // 0x3b6
	CC_SYNTHESIZE_READONLY(cocos2d::ccColor3B, m_glowColor2, GlowColor2); // 0x3b9
};

#endif /* defined(__GeometryDash__PlayerObject__) */
