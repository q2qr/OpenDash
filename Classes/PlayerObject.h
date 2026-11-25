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

// 1.3: sizeof == 0x460 (operator new in PlayerObject::create @0x14d848, which memsets the object to 0 and inlines
// the constructor, so there is no user-provided constructor here: `new PlayerObject()` value-initializes).
// Offsets below are the 1.3 ARM offsets (cocos2d-x 2.0.1 base classes, CCPoint is a 0x20-byte CCObject there).
class PlayerObject : public GameObject {
public:
	virtual ~PlayerObject();
	static PlayerObject* create(int player, cocos2d::CCLayer* layer);
	bool init(int player, cocos2d::CCLayer* layer);

	virtual void update(float dt);

	void pushButton(PlayerButton button);
	void releaseButton(PlayerButton button);

	void lockPlayer();
	void logValues();
	void playerDestroyed();

	void spawnCircle();
	void spawnPortalCircle(cocos2d::ccColor3B color, float radius);

	void updateJump(float dt);
	void updateShipRotation(float dt);
	void updatePlayerFrame(int frame);

	void deactivateParticle();

	void activateStreak();
	void deactivateStreak();
	void resetStreak();

	virtual void resetObject();

	bool levelFlipping();
	void levelWillFlip();
	void levelFlipFinished();

	virtual void setColor(const cocos2d::ccColor3B& color);
	void setSecondColor(const cocos2d::ccColor3B& color);
	virtual void setOpacity(GLubyte opacity);
	virtual void setPosition(const cocos2d::CCPoint& position);
	virtual cocos2d::CCPoint getRealPosition();

	int flipMod();
	bool playerIsFalling();
	void hitGround(bool arg);
	void ringJump();
	void propellPlayer(float power);
	void flipGravity(bool flip);

	void collidedWithObject(float dt, GameObject* obj);
	void checkSnapJumpToObject(GameObject* obj);

	void runRotateAction();
	void runNormalRotation();
	void runBallRotation();
	void runBallRotation2();
	void stopRotation();

	void toggleFlyMode(bool enable);
	void toggleRollMode(bool enable);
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

	GhostType m_ghostType; // 0x330
	GhostTrailEffect* m_ghostTrail; // 0x334

	cocos2d::CCSprite* m_iconSprite; // 0x338
	cocos2d::CCSprite* m_iconSpriteSecondary; // 0x33c
	cocos2d::CCSprite* m_vehicleSprite; // 0x340 ship_01_001.png
	cocos2d::CCMotionStreak* m_playerStreak; // 0x344

	double m_xVelocity; // 0x348
	double m_jumpAccel; // 0x350
	double m_gravity; // 0x358
	float unk_0x304; // 0x360 original life of m_dragEffect2

	bool unk_0x308; // 0x364 true while resetObject runs (suppresses effects)
	bool m_isJumping; // 0x365
	bool m_canJump; // 0x366
	bool m_isHolding; // 0x367 set by pushButton, cleared by releaseButton
	bool unk_0x30b; // 0x368 set when the jump apex is reached
	bool unk_0x30c; // 0x369 set on jump, cleared by hitGround, consumed by tryPlaceCheckpoint
	bool m_isPlayLayer; // 0x36a
	bool unk_0x30e; // 0x36b set by pushButton, consumed by a jump / ring jump
	bool m_dragEffectActive; // 0x36d
	bool m_dragEffect3Active; // 0x36e
	float unk_0x314; // 0x370 1.0 after markCheckpoint
	float unk_0x318; // 0x374 time of markCheckpoint
	double m_yVelocity; // 0x378
	double unk_0x334; // 0x388 x offset to m_snapObject
	float m_lastJumpTime; // 0x390
	bool unk_0x312; // 0x394 set by hitGround, cleared on a ball jump
	GameObject* m_snapObject; // 0x398
	CheckpointObject* m_pendingCheckpoint; // 0x39c
	int unk_0x344; // 0x3a0 frame counter for tryPlaceCheckpoint while flying
	cocos2d::CCPoint m_lastPosition; // 0x3a4

	cocos2d::CCParticleSystemQuad* m_dragEffect; // 0x3c4 dragEffect.plist (ground)
	cocos2d::CCParticleSystemQuad* m_dragEffect2; // 0x3c8 dragEffect.plist (ship)
	cocos2d::CCParticleSystemQuad* m_dragEffect3; // 0x3cc dragEffect.plist (ship fire)
	cocos2d::CCParticleSystemQuad* m_shipDragEffect; // 0x3d0 shipDragEffect.plist
	bool unk_0x364; // 0x3d4 toggles between the two land effects
	cocos2d::CCParticleSystemQuad* m_landEffect1; // 0x3d8 landEffect.plist
	cocos2d::CCParticleSystemQuad* m_landEffect2; // 0x3dc landEffect.plist
	float m_landEffectAngle; // 0x3e0
	float m_landEffectGravityY; // 0x3e4

	CC_SYNTHESIZE_READONLY(bool, m_flyMode, FlyMode); // 0x3e8
	CC_SYNTHESIZE_READONLY(bool, m_rollMode, RollMode); // 0x3e9
	CC_SYNTHESIZE_READONLY(bool, m_gravityFlipped, GravityFlipped); // 0x3ea
	CC_SYNTHESIZE_READONLY(bool, m_isDead, IsDead); // 0x3eb
	CC_SYNTHESIZE(cocos2d::CCPoint, m_lastP, LastP); // 0x3ec
	CC_SYNTHESIZE(cocos2d::CCPoint, m_portalP, PortalP); // 0x40c
	CC_SYNTHESIZE(cocos2d::CCLayer*, m_gameLayer, GameLayer); // 0x42c
	CC_SYNTHESIZE(bool, m_onGround, OnGround); // 0x430
	CC_SYNTHESIZE_READONLY(bool, m_isLocked, IsLocked); // 0x431
	CC_SYNTHESIZE_READONLY(cocos2d::CCPoint, m_lastGroundPos, LastGroundPos); // 0x434
	CC_SYNTHESIZE(GameObject*, m_touchedRing, TouchedRing); // 0x454
	CC_SYNTHESIZE(GameObject*, m_portalObject, PortalObject); // 0x458
	CC_SYNTHESIZE_READONLY(bool, m_hasJumped, HasJumped); // 0x45c
	CC_SYNTHESIZE_READONLY(bool, m_hasRingJumped, HasRingJumped); // 0x45d
};

#endif /* defined(__GeometryDash__PlayerObject__) */
