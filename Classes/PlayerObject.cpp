#include "PlayerObject.h"
#include "GameManager.h"
#include "PlayLayer.h"
#include "LevelEditorLayer.h"
#include "GJRobotSprite.h"
#include "SpriteAnimationManager.h"
#include "CheckpointObject.h"
#include "CCCircleWave.h"
#include "GhostTrailEffect.h"
#include "HardStreak.h"
#include "CCAlertCircle.h"
#include <math.h>
USING_NS_CC;

// local helper @0x206e60 (no symbol; sits right after PlayerObject::setRotation). 1.93: gettimeofday, double
static double getTime()
{
	struct timeval tv;
	gettimeofday(&tv, nullptr);
	return (double)tv.tv_sec + (double)((float)tv.tv_usec * 1e-06f);
}

// @0x1bf600 (global symbol in this TU)
float SquareDistance(float x1, float y1, float x2, float y2)
{
	return (x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1);
}

// @0x25b860 (2.011)
PlayerObject::PlayerObject()
{
	unk_0x3a8 = 0.0;
	unk_0x3b0 = false;
	unk_0x3c0 = nullptr;
	unk_0x3c4 = nullptr;
	m_lastGroundObject = nullptr;
	m_currentIcon = 0;
	unk_0x3d0 = 0.0f;
	unk_0x3d4 = 0.0f;
	m_didStick = false;
	unk_0x3e4 = false;
	unk_0x3e5 = false;
	unk_0x3e8 = nullptr;
	unk_0x3ec = nullptr;
	unk_0x3f4 = 0;
	unk_0x3f8 = false;
	unk_0x3fc = nullptr;
	unk_0x400 = false;
	unk_0x404 = 0;
	m_ghostType = GhostType::Disabled;
	m_ghostTrail = nullptr;
	m_iconSprite = nullptr;
	m_iconSpriteSecondary = nullptr;
	m_iconGlow = nullptr;
	m_vehicleSprite = nullptr;
	m_vehicleSpriteSecondary = nullptr;
	m_vehicleSpriteThird = nullptr;
	m_vehicleGlow = nullptr;
	unk_0x42c = nullptr;
	m_playerStreak = nullptr;
	m_hardStreak = nullptr;
	m_xVelocity = 0.0;
	m_jumpAccel = 0.0;
	m_gravity = 0.0;
	unk_0x450 = 0.0f;
	unk_0x454 = 0.0f;
	unk_0x458 = false;
	unk_0x459 = false;
	unk_0x45a = false;
	m_isPlayLayer = false;
	unk_0x45c = false;
	m_dragEffectActive = false;
	m_dragEffect3Active = false;
	unk_0x45f = false;
	unk_0x460 = false;
	unk_0x464 = 0.0;
	m_lastJumpTime = 0.0;
	m_lastFlipTime = 0.0;
	unk_0x47c = false;
	unk_0x47d = false;
	unk_0x480 = 0;
	unk_0x484 = 0;
	unk_0x488 = 0.0;
	unk_0x490 = 0;
	m_snapObject = nullptr;
	m_pendingCheckpoint = nullptr;
	unk_0x49c = 0;
	// m_robotSprite (0x4a0) is not initialized by the ctor
	unk_0x4a4 = false;
	m_dragEffect = nullptr;
	m_dragEffect2 = nullptr;
	m_dragEffect3 = nullptr;
	m_shipDragEffect = nullptr;
	m_burstEffect = nullptr;
	// m_burstEffect2 (0x4bc) is not initialized by the ctor
	unk_0x4c0 = false;
	m_landEffect1 = nullptr;
	m_landEffect2 = nullptr;
	m_landEffectAngle = 0.0f;
	m_landEffectGravityY = 0.0f;
	unk_0x4d8 = 0.0f;
	unk_0x4dc = 0.0f;
	unk_0x4e0 = 0.0f;
	unk_0x4e4 = false;
	unk_0x4e5 = false;
	unk_0x4e6 = false;
	unk_0x4e7 = false;
	unk_0x4e8 = 0.0f;
	unk_0x4ec = 0.0f;
	unk_0x4f0 = false;
	unk_0x4f1 = false;
	m_tookDamage = false;
	m_upKeyDown = false;
	m_upKeyPressed = false;
	m_yVelocity = 0.0;
	m_onSlope = false;
	m_wasOnSlope = false;
	m_slopeYVel = 0.0f;
	m_flyMode = false;
	m_birdMode = false;
	m_rollMode = false;
	m_dartMode = false;
	m_robotMode = false;
	m_gravityFlipped = false;
	m_isDead = false;
	m_canJump = false;
	m_playerScale = 0.0f;
	m_timeMod = 0.9f;
	m_gameLayer = nullptr;
	m_onGround = false;
	m_isJumping = false;
	m_isLocked = false;
	m_touchedRing = nullptr;
	m_portalObject = nullptr;
	m_hasJumped = false;
	m_hasRingJumped = false;
	m_isSecondPlayer = false;
	m_dualMode = false;
	m_clkTimer = 0.0;
	m_disableEffects = false;
	m_audioScale = 0.0f;
	m_groundHeight = 0.0f;
	m_lastYVel = 0.0f;
}

// @0x2073d0
PlayerObject::~PlayerObject()
{
	for (unsigned int i = 0; i < unk_0x3fc->count(); i++)
		static_cast<CCNode*>(unk_0x3fc->objectAtIndex(i))->cleanup();
	CC_SAFE_RELEASE(unk_0x3fc);
	CC_SAFE_RELEASE(unk_0x3b8);
	CC_SAFE_RELEASE(unk_0x3bc);
	CC_SAFE_RELEASE(unk_0x3b4);
}

// @0x20ef50
PlayerObject* PlayerObject::create(int player, int ship, CCLayer* layer)
{
	PlayerObject* pRet = new PlayerObject();
	if (pRet && pRet->init(player, ship, layer)) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return nullptr;
}

// @0x262520 (2.011)
bool PlayerObject::init(int player, int ship, CCLayer* layer)
{
	if (player <= 0) player = 1;
	else player = MIN(player, 64);
	if (ship <= 0) ship = 1;
	else ship = MIN(ship, 25);

	std::string iconFrame = CCString::createWithFormat("player_%02d_001.png", player)->getCString();
	std::string iconFrame2 = CCString::createWithFormat("player_%02d_2_001.png", player)->getCString();

	if (!GameObject::init(iconFrame.c_str()))
		return false;

	m_currentIcon = player;
	m_ghostType = GhostType::Disabled;
	m_timeMod = 0.9f;

	if (layer) {
		m_gameLayer = layer;
		m_isPlayLayer = false;
	} else {
		m_gameLayer = PLAY_LAYER->getGameLayer();
		m_isPlayLayer = true;
	}

	setTextureRect(CCRectZero);

	m_iconSprite = CCSprite::createWithSpriteFrameName(iconFrame.c_str());
	addChild(m_iconSprite, 1);
	m_iconSpriteSecondary = CCSprite::createWithSpriteFrameName(iconFrame2.c_str());
	m_iconSprite->addChild(m_iconSpriteSecondary, -1);
	m_iconSpriteSecondary->setPosition(m_iconSprite->convertToNodeSpace(CCPointZero));

	std::string shipFrame = CCString::createWithFormat("ship_%02d_001.png", ship)->getCString();
	std::string shipFrame2 = CCString::createWithFormat("ship_%02d_2_001.png", ship)->getCString();

	m_vehicleSprite = CCSprite::createWithSpriteFrameName(shipFrame.c_str());
	addChild(m_vehicleSprite, 2);
	m_vehicleSprite->setVisible(false);
	m_vehicleSpriteSecondary = CCSprite::createWithSpriteFrameName(shipFrame2.c_str());
	m_vehicleSprite->addChild(m_vehicleSpriteSecondary, -1);
	m_vehicleSpriteSecondary->setPosition(m_vehicleSprite->convertToNodeSpace(CCPointZero));
	m_vehicleSpriteThird = CCSprite::createWithSpriteFrameName(shipFrame2.c_str());
	m_vehicleSprite->addChild(m_vehicleSpriteThird, -2);
	m_vehicleSpriteThird->setPosition(m_vehicleSprite->convertToNodeSpace(CCPointZero));
	m_vehicleSpriteThird->setVisible(false);

	m_robotSprite = GJRobotSprite::create();
	addChild(m_robotSprite, 2);
	m_robotSprite->setVisible(false);
	m_robotSprite->setDelegate(this);
	m_robotSprite->updateFrame(GameManager::sharedState()->getPlayerRobot());

	m_isJumping = false;
	m_yVelocity = 0.0;
	m_canJump = false;
	m_onGround = false;
	m_isDead = false;
	m_playerScale = 1.0f;
	m_groundHeight = 30.0f;
	updateTimeMod(0.9f);
	m_pendingCheckpoint = nullptr;

	unk_0x3b4 = CCNode::create();
	unk_0x3b4->retain();
	unk_0x3b8 = CCDictionary::create();
	unk_0x3b8->retain();
	unk_0x3bc = CCDictionary::create();
	unk_0x3bc->retain();
	unk_0x3fc = CCArray::create();
	unk_0x3fc->retain();

	// 1.8: the particles go into unk_0x3fc here; addAllParticles() adds them to m_gameLayer
	m_dragEffect = CCParticleSystemQuad::create("dragEffect.plist");
	m_dragEffect->setPositionType(kCCPositionTypeFree);
	m_dragEffect->stopSystem();
	unk_0x3fc->addObject(m_dragEffect);
	m_dragEffectActive = false;

	m_burstEffect = CCParticleSystemQuad::create("burstEffect.plist");
	m_burstEffect->setPositionType(kCCPositionTypeFree);
	m_burstEffect->stopSystem();
	unk_0x3fc->addObject(m_burstEffect);

	m_burstEffect2 = CCParticleSystemQuad::create("burstEffect2.plist");
	m_burstEffect2->setPositionType(kCCPositionTypeFree);
	m_burstEffect2->stopSystem();
	unk_0x3fc->addObject(m_burstEffect2);


	m_dragEffect2 = CCParticleSystemQuad::create("dragEffect.plist");
	m_dragEffect2->setPositionType(kCCPositionTypeFree);
	unk_0x3fc->addObject(m_dragEffect2);
	m_dragEffect2->stopSystem();
	unk_0x450 = m_dragEffect2->getLife();
	m_dragEffect2->setPosVar(ccp(0.0f, 2.0f));

	m_dragEffect3 = CCParticleSystemQuad::create("dragEffect.plist");
	m_dragEffect3->setPositionType(kCCPositionTypeFree);
	unk_0x3fc->addObject(m_dragEffect3);
	m_dragEffect3->stopSystem();

	m_dragEffect2->setSpeed(m_dragEffect2->getSpeed() * 0.2f);
	m_dragEffect2->setSpeedVar(m_dragEffect2->getSpeedVar() * 0.2f);

	m_dragEffect3->setPosVar(ccp(0.0f, 2.0f));
	m_dragEffect3->setSpeed(m_dragEffect3->getSpeed() * 2.0f);
	m_dragEffect3->setSpeedVar(m_dragEffect3->getSpeedVar() * 2.0f);
	m_dragEffect3->setAngleVar(m_dragEffect3->getAngleVar() * 2.0f);
	m_dragEffect3->setStartSize(m_dragEffect3->getStartSize() * 1.5f);
	m_dragEffect3->setStartSizeVar(m_dragEffect3->getStartSizeVar() * 1.5f);
	m_dragEffect3Active = false;

	m_dragEffect2->setStartColor(ccc4f(1.0f, 100.0f / 255.0f, 0.0f, 1.0f));
	m_dragEffect2->setEndColor(ccc4f(1.0f, 0.0f, 0.0f, 1.0f));
	m_dragEffect3->setStartColor(ccc4f(1.0f, 190.0f / 255.0f, 0.0f, 1.0f));
	m_dragEffect3->setEndColor(ccc4f(1.0f, 0.0f, 0.0f, 1.0f));

	m_shipDragEffect = CCParticleSystemQuad::create("shipDragEffect.plist");
	m_shipDragEffect->setPositionType(kCCPositionTypeGrouped);
	unk_0x3fc->addObject(m_shipDragEffect);
	m_shipDragEffect->stopSystem();

	m_landEffect1 = CCParticleSystemQuad::create("landEffect.plist");
	m_landEffect1->setPositionType(kCCPositionTypeGrouped);
	unk_0x3fc->addObject(m_landEffect1);
	m_landEffect1->stopSystem();
	m_landEffectAngle = m_landEffect1->getAngle();
	m_landEffectGravityY = m_landEffect1->getGravity().y;

	m_landEffect2 = CCParticleSystemQuad::create("landEffect.plist");
	m_landEffect2->setPositionType(kCCPositionTypeGrouped);
	unk_0x3fc->addObject(m_landEffect2);
	m_landEffect2->stopSystem();

	setupStreak();

	ccBlendFunc additive = { GL_SRC_ALPHA, GL_ONE };

	unk_0x42c = CCSprite::createWithSpriteFrameName(iconFrame.c_str());
	unk_0x42c->setTextureRect(CCRectZero);
	unk_0x42c->setBlendFunc(additive);
	if (!m_isPlayLayer)
		m_gameLayer->addChild(unk_0x42c);
	else
		PLAY_LAYER->getBatchNodeAddPlayer()->addChild(unk_0x42c, 20);

	m_iconGlow = CCSprite::createWithSpriteFrameName(CCString::createWithFormat("player_%02d_glow_001.png", player)->getCString());
	m_iconGlow->setVisible(false);
	m_iconGlow->setBlendFunc(additive);
	unk_0x42c->addChild(m_iconGlow, 2);

	m_vehicleGlow = CCSprite::createWithSpriteFrameName(CCString::createWithFormat("ship_%02d_glow_001.png", ship)->getCString());
	unk_0x42c->addChild(m_vehicleGlow, -3);
	m_vehicleGlow->setVisible(false);
	m_vehicleGlow->setBlendFunc(additive);

	updatePlayerGlow();
	unk_0x230 = 30.0f;
	unk_0x234 = 30.0f;
	m_groundHeight = 30.0f;

	return true;
}


// @0x2696f0 (2.011)
void PlayerObject::update(float dt)
{
	if (m_isDead)
		return;

	m_lastPosition = getPosition();
	m_lastYVel = 0.0f;

	if (!m_isLocked) {
		float jumpDt = dt * 0.9f;
		updateJump(jumpDt);
		float xStep = (float)(dt * m_xVelocity * m_timeMod);
		float yStep;
		if (!m_dartMode) {
			yStep = (float)(jumpDt * m_yVelocity);
		} else {
			// wave: moves diagonally, as far up/down as forward (twice as steep when mini)
			yStep = (float)((double)fabsf(xStep) * flipMod() * (m_upKeyDown ? 1.0 : -1.0));
			if (m_playerScale != 1.0f)
				yStep += yStep;
		}
		m_lastYVel = yStep;
		setPosition(getPosition() + ccp(xStep, yStep));
	}

	if (isFlying()) {
		if (m_flyMode) {
			if (m_upKeyDown && !levelFlipping()) {
				if (!m_dragEffect3Active)
					m_dragEffect3->resumeSystem();
				m_dragEffect3Active = true;
			} else {
				if (m_dragEffect3Active)
					m_dragEffect3->stopSystem();
				m_dragEffect3Active = false;
			}
		}
		if (!m_dartMode && m_onGround && (m_gravityFlipped ? 1.0 > m_yVelocity : m_yVelocity > -1.0) && !m_isLocked)
			m_shipDragEffect->resumeSystem();
		else
			m_shipDragEffect->stopSystem();
	} else if (!m_onGround || levelFlipping() || m_isLocked) {
		touchedObject(nullptr);
		if (m_dragEffectActive && !getActionByTag(2)) {
			CCAction* seq = CCSequence::create(
				CCDelayTime::create(0.06f),
				CCCallFunc::create(this, callfunc_selector(PlayerObject::deactivateParticle)),
				nullptr);
			seq->setTag(2);
			runAction(seq);
		}
	} else {
		if (!m_dragEffectActive)
			m_dragEffect->resumeSystem();
		m_dragEffectActive = true;
		stopActionByTag(2);
	}

	m_hardStreak->setStrokeScaleMod((m_audioScale - 0.1f) * 2.1f + 0.4f);
	if (m_isPlayLayer)
		m_hardStreak->clearBehindXPos(PLAY_LAYER->getCameraPos().x);

	// robot boost: the fire sprite under the robot while the jump is held
	CCSprite* fire = m_robotSprite->getFireBoostSprite();
	if (m_robotMode && m_upKeyDown && !unk_0x4f5 && m_isJumping && unk_0x480 > 0.27f && 1.5f > unk_0x480) {
		if (!fire->isVisible()) {
			fire->stopAllActions();
			fire->setScale(0.1f);
			fire->setVisible(true);
			// TODO: these scales look computed (0.72 is 0x3f3851eb, 1.35 is 0x3faccccc); the literals below give the same floats
			fire->runAction(CCSequence::create(
				CCScaleTo::create(0.05f, 1.44f, 0.9f),
				CCScaleTo::create(0.05f, 0.71999997f, 1.3499999f),
				CCScaleTo::create(0.05f, 1.8f, 0.9f),
				CCScaleTo::create(0.05f, 0.9f, 1.3499999f),
				CCScaleTo::create(0.05f, 1.8f, 0.9f),
				nullptr));
			m_burstEffect2->resumeSystem();
		}
	} else if (fire->isVisible() && !fire->getActionByTag(8)) {
		fire->stopAllActions();
		CCAction* hide = CCSequence::create(CCScaleTo::create(0.15f, 0.05f, 0.1f), CCHide::create(), nullptr);
		hide->setTag(8);
		fire->runAction(hide);
		m_burstEffect2->stopSystem();
	}

	if (m_robotMode && m_upKeyDown && !unk_0x4f5 && m_isJumping && unk_0x480 > 0.1f && 1.5f > unk_0x480) {
		if (!m_burstEffect2->isActive())
			m_burstEffect2->resumeSystem();
	} else if (m_burstEffect2->isActive()) {
		m_burstEffect2->stopSystem();
	}

	unk_0x4a4 = false;
	if (m_ghostTrail) {
		if (m_robotMode)
			m_ghostTrail->setInternalOffset(ccp(0.0f, m_robotSprite->getHeadSprite()->getPosition().y * 0.4f + 7.0f));
		else
			m_ghostTrail->setInternalOffset(CCPointZero);
	}
}


// @0x260df0 (2.011)
void PlayerObject::updateJump(float dt)
{
	// robot: a held jump only starts a jump on the press itself
	bool jumpHeld = m_upKeyDown;
	if (m_robotMode && !m_upKeyPressed)
		jumpHeld = false;
	float gravity = (m_rollMode || isFlying()) ? 0.9581990242004395f : (float)m_gravity;
	float scale = m_playerScale == 1.0f ? 1.0f : 0.8f;

	if (isFlying()) {
		scale = m_playerScale == 1.0f ? 1.0f : 0.85f;
		float maxUp = 8.0f / scale;
		float maxDown = -6.4f / scale;
		if (!m_gravityFlipped) {
			if ((m_yVelocity >= 0.0 && maxUp > m_yVelocity) || (0.0 >= m_yVelocity && m_yVelocity > maxDown))
				unk_0x4e6 = false;
		} else {
			if ((0.0 >= m_yVelocity && m_yVelocity > -maxUp) || (m_yVelocity >= 0.0 && -maxDown > m_yVelocity))
				unk_0x4e6 = false;
		}

		if (m_flyMode) {
			float upMod = m_upKeyDown ? -1.0f : 0.8f;
			if (unk_0x4e6)
				upMod = (m_gravityFlipped ? m_yVelocity > 0.0 : 0.0 > m_yVelocity) ? -1.0f : 0.8f;
			if (!m_upKeyDown && !playerIsFalling())
				upMod = 1.2f;
			float holdMod = (m_upKeyDown && playerIsFalling()) ? 0.5f : 0.4f;
			m_yVelocity -= (double)(flipMod() * (gravity * dt) * upMod * holdMod / scale);
		} else if (m_birdMode) {
			if (m_upKeyPressed && m_upKeyDown) {
				m_upKeyPressed = false;
				float flap = m_playerScale == 1.0f ? 7.0f : 8.0f;
				double flapVel = (double)(flipMod() * flap * scale);
				if (m_gravityFlipped ? m_yVelocity > flapVel : flapVel > m_yVelocity) {
					m_yVelocity = flapVel;
					if ((m_wasOnSlope || m_onSlope) && m_slopeYVel > 0.0f)
						m_yVelocity = MIN((double)(float)(m_yVelocity * 1.4), m_slopeYVel * 0.5f + m_yVelocity);
				}
				playBurstEffect();
			}
			float fallMod = playerIsFalling() ? 0.8f : 1.2f;
			m_yVelocity -= (double)(flipMod() * (gravity * dt) * fallMod * 0.5f / scale);
		} else {
			// wave: y velocity follows the x speed, up while held (the first store is overwritten in the binary too)
			m_yVelocity = (double)(flipMod() * 8.0f * (m_upKeyDown ? 1.0f : -1.0f));
			m_yVelocity = flipMod() * ((double)m_timeMod * m_xVelocity) * (m_upKeyDown ? 1.0 : -1.0);
		}
		if (m_upKeyDown && !m_dartMode)
			m_onGround = false;

		if (!unk_0x4e6 && !m_dartMode) {
			if (!m_gravityFlipped)
				m_yVelocity = MIN((double)maxUp, MAX((double)maxDown, m_yVelocity));
			else
				m_yVelocity = MIN((double)(6.4f / scale), MAX((double)(-8.0f / scale), m_yVelocity));
		}
		return;
	}

	float rollMod = m_rollMode ? 0.6f : (m_robotMode ? 0.9f : 1.0f);

	if (jumpHeld && m_canJump) {
		m_isJumping = true;
		m_onGround = false;
		m_canJump = false;
		m_upKeyPressed = false;
		unk_0x4f5 = false;
		unk_0x480 = 0.0f;
		float accel = (float)m_jumpAccel;
		if (m_robotMode)
			accel *= 0.5f;
		m_yVelocity = (double)(flipMod() * accel * scale);
		if ((m_wasOnSlope || m_onSlope) && flipMod() * m_slopeYVel > 0.0f) {
			float maxVel = (float)(1.4 * m_yVelocity);
			float slopeVel = getModifiedSlopeYVel();
			if (m_rollMode)
				slopeVel = m_slopeYVel;
			m_yVelocity += slopeVel * 0.25f;
			if (!m_gravityFlipped)
				m_yVelocity = MIN((double)maxVel, m_yVelocity);
			else
				m_yVelocity = MAX((double)maxVel, m_yVelocity);
		}
		unk_0x45a = true;
		m_lastJumpTime = getTime();
		incrementJumps();
		if (m_rollMode) {
			flipGravity(!m_gravityFlipped, true);
			unk_0x45f = false;
			m_yVelocity *= 0.6f; // the binary's double constant is (double)0.6f = 0.6000000238418579
			m_upKeyDown = false;
		} else if (!m_robotMode) {
			runRotateAction(true);
		}
		if (m_robotMode)
			m_robotSprite->tweenToAnimation("jump_loop", 0.1f);
		return;
	}

	if (m_isJumping) {
		// robot: holding the jump keeps rising (boost) for a while instead of falling
		if (m_robotMode && m_upKeyDown && !unk_0x4f5 && 1.5f > unk_0x480)
			unk_0x480 += dt * 0.1f;
		else
			m_yVelocity -= (double)(flipMod() * (gravity * dt) * rollMod);
		if (playerIsFalling()) {
			m_isJumping = false;
			unk_0x459 = true;
			m_onGround = false;
			if (m_robotMode)
				m_robotSprite->tweenToAnimation("fall_loop", 0.1f);
		}
		return;
	}

	if (playerIsFalling())
		m_canJump = false;

	m_yVelocity -= (double)(flipMod() * (gravity * dt) * rollMod);
	if (!m_gravityFlipped)
		m_yVelocity = MAX(-15.0, m_yVelocity);
	else
		m_yVelocity = MIN(15.0, m_yVelocity);

	if (playerIsFalling()) {
		if (!m_rollMode && !m_robotMode && !getActionByTag(0) && !m_onSlope && !m_didStick)
			runRotateAction(true);
		bool falling = !m_gravityFlipped ? (-4.0 > m_yVelocity) : (m_yVelocity > 4.0);
		if (falling) {
			if (m_robotMode && m_onGround && !unk_0x4a4)
				m_robotSprite->tweenToAnimation("fall_loop", 0.1f);
			m_onGround = false;
		}
	}
}


// @0x20d990
void PlayerObject::pushButton(PlayerButton button)
{
	if (m_isLocked)
		return;
	if (!m_upKeyDown)
		placeStreakPoint();
	if (button != PlayerButton::Jump)
		return;

	if (m_isPlayLayer)
		PLAY_LAYER->recordAction(true, this);

	m_upKeyDown = true;
	m_upKeyPressed = true;

	if (m_rollMode) {
		if (m_touchedRing) {
			ringJump();
			return;
		}
	} else {
		if (m_touchedRing) {
			ringJump();
			return;
		}
		if (isFlying())
			return;
		if (!m_upKeyDown)
			return;
	}

	if (m_canJump)
		updateJump(0.0f);
}

// @0x20d860
void PlayerObject::releaseButton(PlayerButton button)
{
	if (m_upKeyDown)
		placeStreakPoint();
	if (button == PlayerButton::Jump) {
		if (m_isPlayLayer)
			PLAY_LAYER->recordAction(false, this);
		m_upKeyDown = false;
		m_upKeyPressed = false;
		unk_0x4f5 = true;
	}
}

// @0x2098e0
bool PlayerObject::playerIsFalling()
{
	// 1.8: in dual mode the unflipped player tests against negated gravity (float math), so the two
	// dual players don't fall/fly symmetrically; the flipped test is unchanged (double math)
	float g = (float)m_gravity;
	if (m_dualMode)
		g = -g;
	if (m_gravityFlipped)
		return m_yVelocity > m_gravity + m_gravity;
	return (double)(g + g) > m_yVelocity;
}

// @0x209950
bool PlayerObject::isFlying()
{
	return m_flyMode || m_birdMode || m_dartMode;
}

// @0x208ba0
int PlayerObject::flipMod()
{
	return m_gravityFlipped ? -1 : 1;
}

// @0x209df0
bool PlayerObject::levelFlipping()
{
	return m_isPlayLayer && PLAY_LAYER->isFlipping();
}

// @0x2133f0
void PlayerObject::logValues()
{
}

// @0x210490
void PlayerObject::touchedObject(GameObject* obj)
{
}

// @0x2134c0
void PlayerObject::speedUp()
{
	m_xVelocity += 0.005f;
	logValues();
}

// @0x213480
void PlayerObject::speedDown()
{
	m_xVelocity -= 0.005f;
	logValues();
}

// @0x213540
void PlayerObject::gravityUp()
{
	m_gravity += 0.001f;
	logValues();
}

// @0x213500
void PlayerObject::gravityDown()
{
	m_gravity -= 0.001f;
	logValues();
}

// @0x213440
void PlayerObject::yStartUp()
{
	m_jumpAccel += 0.01f;
	logValues();
}

// @0x213400
void PlayerObject::yStartDown()
{
	m_jumpAccel -= 0.01f;
	logValues();
}

// @0x262340 (2.011)
void PlayerObject::updateTimeMod(float timeMod)
{
	if (!unk_0x458 && m_isPlayLayer && timeMod != m_timeMod)
		PLAY_LAYER->playSpeedParticle(timeMod);

	m_timeMod = timeMod;

	if (timeMod == 0.9f) {
		m_jumpAccel = 11.180031776428223;
		m_gravity = 0.9581990242004395;
		m_xVelocity = 5.7700018882751465;
	} else if (timeMod == 0.7f) {
		m_jumpAccel = 10.620032;
		m_gravity = 0.940199;
		m_xVelocity = 5.980002;
	} else if (timeMod == 1.1f) {
		m_jumpAccel = 11.420032;
		m_gravity = 0.957199;
		m_xVelocity = 5.870002;
	} else if (timeMod == 1.3f) {
		m_jumpAccel = 11.230032;
		m_gravity = 0.961199;
		m_xVelocity = 6.000002;
	} else {
		m_xVelocity = 5.7700018882751465;
	}

	updateRobotAnimationSpeed();
	if (m_rollMode)
		runRotateAction(false);
}

// @0x261cc0 (2.011)
void PlayerObject::hitGround(bool arg)
{
	m_yVelocity = 0.0;

	if (!m_onGround && !arg && !levelFlipping()) {
		CCParticleSystemQuad* land = unk_0x4c0 ? m_landEffect1 : m_landEffect2;
		unk_0x4c0 = !unk_0x4c0;
		land->setAngle(m_landEffectAngle * flipMod());
		land->setGravity(ccp(m_landEffect1->getGravity().x, m_landEffectGravityY * flipMod()));
		land->setPosition(getPosition() + ccp(0.0f, (flipMod() * -15) * m_playerScale));
		land->resetSystem();
	}

	if (!unk_0x3b0) {
		placeStreakPoint();
		unk_0x3b0 = true;
	}

	if (!m_onGround && m_robotMode)
		m_robotSprite->runAnimation("run");

	m_onGround = true;

	m_canJump = true;
	unk_0x45f = true;

	if (m_rollMode) {
		if (unk_0x3e4 && !m_onSlope)
			stopRotation(true);
		if (getActionByTag(1))
			stopRotation(false);
		if (!getActionByTag(0))
			runRotateAction(false);
	} else {
		if (getActionByTag(0) || m_wasOnSlope)
			stopRotation(true);
		if (!isFlying() && !m_onSlope && !m_wasOnSlope && (int)getRotation() % 90 != 0)
			stopRotation(true);
	}

	m_lastGroundPos = getPosition();

	if (!isFlying() && unk_0x45a) {
		deactivateStreak();
		unk_0x4f1 = true;
	}

	unk_0x45a = false;
}

// @0x265540 (2.011)
bool PlayerObject::collidedWithObject(float dt, GameObject* obj, CCRect rect)
{
	int id = obj ? obj->getM_ID() : 0;
	CCRect playerRect = getObjectRect();
	GameObject* hit = rect.equals(CCRectZero) ? obj : nullptr;
	CCRect objRect = hit ? hit->getObjectRect() : rect;

	double offset = flipMod() * (isFlying() ? 6.0f : 10.0f);
	if (m_wasOnSlope)
		offset += flipMod() * unk_0x3f0;

	// 2.0: objects moved by a move trigger push the player (up/down are relative to gravity)
	bool objMovedUp = false;
	bool objMovedFast = false;
	bool objMovedDown = false;
	if (obj) {
		CCPoint lastPos = obj->getLastPosition();
		CCPoint pos = obj->getRealPosition();
		if (pos.x != lastPos.x || pos.y != lastPos.y) {
			if (m_gravityFlipped ? lastPos.y > pos.y : pos.y > lastPos.y) {
				unk_0x3d0 = (pos.y - lastPos.y) / dt;
				float push = fabsf(unk_0x3d0);
				objMovedFast = push > 5.0f;
				offset += flipMod() * push;
				objMovedUp = true;
			} else {
				objMovedDown = m_gravityFlipped ? pos.y > lastPos.y : lastPos.y > pos.y;
			}
		}
	}

	float height = playerRect.size.height;

	double bottom = (getPosition().y - flipMod() * (height * 0.5f)) + offset;
	double lastBottom = (m_lastPosition.y - flipMod() * (height * 0.5f)) + offset;
	double top = (getPosition().y - (-flipMod()) * (height * 0.5f)) - offset;
	double lastTop = (m_lastPosition.y - (-flipMod()) * (height * 0.5f)) - offset;

	float objTopF = objRect.getMaxY();
	double objTop = objTopF;
	float objBottomF = objRect.getMinY();
	double objBottom = objBottomF;

	// wave: no landing on blocks, any overlap kills (the binary jumps into the shared tail below
	// with checkBottom = false)
	if (m_dartMode) {
		if (!getObjectRect(0.3f, 0.3f).intersectsRect(objRect))
			return false;
		if (hit && hit->getType() == unkKey143) {
			hit->destroyObject();
			return true;
		}
		if (m_isPlayLayer && !PLAY_LAYER->getPlaybackMode()) {
			PLAY_LAYER->destroyPlayer(this);
			return true;
		}
		if (m_isPlayLayer)
			return false;
		m_tookDamage = true;
		return true;
	}

	bool slopeHit = false;
	if (m_onSlope || m_wasOnSlope || (unk_0x3e8 && (!hit
		|| (hit->getPosition().x > unk_0x3e8->getObjectRect().getMinX()
			&& unk_0x3e8->getObjectRect().getMaxX() > hit->getPosition().x)))) {
		GameObject* slope = unk_0x3ec ? unk_0x3ec : unk_0x3e8;
		slopeHit = objRect.intersectsRect(slope->getObjectRect(1.2f, 1.1f));
	}

	bool isHazard = hit && hit->getType() == unkKey143;
	bool checkBottom;
	if (!m_gravityFlipped) {
		checkBottom = objBottom >= bottom || objBottom >= lastBottom;
		if (checkBottom && !isHazard)
			updateCollideTop(objBottomF, id);
	} else {
		checkBottom = bottom >= objTop || lastBottom >= objTop;
		if (checkBottom && !isHazard)
			updateCollideTop(objTopF, id);
	}

	bool notOnTop = true;
	if (!m_gravityFlipped || isFlying() || m_rollMode) {
		double cur = m_gravityFlipped ? top : bottom;
		double last = m_gravityFlipped ? lastTop : lastBottom;
		bool onSlopeTop = false;
		if (slopeHit) {
			GameObject* slope = unk_0x3ec ? unk_0x3ec : unk_0x3e8;
			onSlopeTop = slope->slopeYPos(objRect) + 2.0f >= objTop;
		}
		if (cur >= objTop || last >= objTop) {
			notOnTop = false;
			if (m_gravityFlipped && m_birdMode && hit && hit->getType() == unkKey143) {
				if (getObjectRect(0.3f, 0.3f).intersectsRect(objRect)) {
					hit->destroyObject();
					return true;
				}
			} else if ((0.0 >= m_yVelocity || m_wasOnSlope || objMovedFast || slopeHit) && !onSlopeTop) {
				setPosition(ccp(getPosition().x, (float)(height * 0.5f + objTop)));
				checkSnapJumpToObject(hit);
				hitGround(m_gravityFlipped ? isFlying() : false);
				if (!checkBottom) {
					updateCollide(true, id);
					if (obj)
						m_lastGroundObject = obj;
				}
				if (isFlying() && objMovedUp && checkBottom)
					m_yVelocity = unk_0x3d0;
				touchedObject(hit);
				return true;
			} else if (m_gravityFlipped) {
				if (checkBottom && objMovedDown && objTop > (double)(getPosition().y - height * 0.5f)) {
					float yVel = (float)m_yVelocity;
					setPosition(ccp(getPosition().x, (float)(height * 0.5f + objTop)));
					hitGround(m_gravityFlipped ? isFlying() : false);
					m_yVelocity = MAX((double)(unk_0x3d0 + 1.0f), (double)yVel);
				}
			} else if (!checkBottom && objMovedUp && objTop > (double)(getPosition().y - height * 0.5f)) {
				float yVel = (float)m_yVelocity;
				setPosition(ccp(getPosition().x, (float)(height * 0.5f + objTop)));
				hitGround(m_gravityFlipped ? isFlying() : false);
				updateCollide(true, id);
				if (obj)
					m_lastGroundObject = obj;
				m_yVelocity = MAX((double)unk_0x3d0, (double)yVel);
			}
		}
	}

	if (m_gravityFlipped || isFlying() || m_rollMode) {
		if (!notOnTop)
			return false;
		double cur = m_gravityFlipped ? bottom : top;
		double last = m_gravityFlipped ? lastBottom : lastTop;
		bool underSlope = false;
		if (slopeHit) {
			GameObject* slope = unk_0x3ec ? unk_0x3ec : unk_0x3e8;
			underSlope = objBottom >= slope->slopeYPos(objRect) - 2.0f;
		}
		if (objBottom >= cur || objBottom >= last) {
			if (!m_gravityFlipped && m_birdMode && hit && hit->getType() == unkKey143) {
				if (getObjectRect(0.3f, 0.3f).intersectsRect(objRect)) {
					hit->destroyObject();
					return true;
				}
				return false;
			}
			if ((m_yVelocity >= 0.0 || m_wasOnSlope || objMovedFast || slopeHit) && !underSlope) {
				setPosition(ccp(getPosition().x, (float)(objBottom - height * 0.5f)));
				checkSnapJumpToObject(hit);
				hitGround(m_gravityFlipped ? false : isFlying());
				if (!checkBottom) {
					updateCollide(true, id);
					if (obj)
						m_lastGroundObject = obj;
				}
				touchedObject(hit);
				if (isFlying() && objMovedUp && checkBottom)
					m_yVelocity = unk_0x3d0;
				return true;
			}
			if (!m_gravityFlipped) {
				if (checkBottom && objMovedDown && (double)(getPosition().y + height * 0.5f) > objBottom) {
					float yVel = (float)m_yVelocity;
					setPosition(ccp(getPosition().x, (float)(objBottom - height * 0.5f)));
					hitGround(m_gravityFlipped ? isFlying() : false);
					m_yVelocity = MIN((double)(unk_0x3d0 - 1.0f), (double)yVel);
				}
			} else if (!checkBottom && objMovedUp && (double)(getPosition().y + height * 0.5f) > objBottom) {
				float yVel = (float)m_yVelocity;
				setPosition(ccp(getPosition().x, (float)(objBottom - height * 0.5f)));
				hitGround(m_gravityFlipped ? isFlying() : false);
				updateCollide(true, id);
				if (obj)
					m_lastGroundObject = obj;
				m_yVelocity = MIN((double)unk_0x3d0, (double)yVel);
			}
			return false;
		}
	} else if (!notOnTop) {
		return false;
	}

	if (getObjectRect(0.3f, 0.3f).intersectsRect(objRect)) {
		if (checkBottom && isSafeFlip(0.1f)) {
			if (!m_gravityFlipped)
				setPosition(ccp(getPosition().x, (float)(objBottom - height * 0.5f)));
			else
				setPosition(ccp(getPosition().x, (float)(height * 0.5f + objTop)));
			hitGround(true);
			m_onGround = false;
			return true;
		}
		if (hit && hit->getType() == unkKey143) {
			hit->destroyObject();
			return true;
		}
		if (m_isPlayLayer && !PLAY_LAYER->getPlaybackMode()) {
			PLAY_LAYER->destroyPlayer(this);
			return true;
		}
		if (m_isPlayLayer)
			return false;
		m_tookDamage = true;
		return true;
	}
	return false;
}

// @0x20bb10
bool PlayerObject::isSafeFlip(float time)
{
	if (m_lastFlipTime == 0.0f)
		return false;
	return time > m_clkTimer - m_lastFlipTime;
}

// @0x20bb60
bool PlayerObject::isSafeMode(float time)
{
	if (unk_0x454 == 0.0f)
		return false;
	return time > m_clkTimer - unk_0x454;
}

// @0x209180
void PlayerObject::checkSnapJumpToObject(GameObject* obj)
{
	if (!obj)
		return;

	if (m_snapObject && m_snapObject->getM_ID() != obj->getM_ID() && m_snapObject->getType() == None) {
		CCPoint snapPos = m_snapObject->getPosition();
		CCPoint objPos = obj->getPosition();

		float tol = 1.0f;
		float step1, step2, step3;
		if (m_timeMod == 0.9f) {
			step1 = m_playerScale == 1.0f ? 120.0f : 90.0f;
			step2 = 150.0f;
			step3 = 90.0f;
		} else if (m_timeMod == 0.7f) {
			step1 = 90.0f;
			step2 = 120.0f;
			step3 = 60.0f;
		} else if (m_timeMod == 1.1f) {
			tol = 2.0f;
			step1 = m_playerScale == 1.0f ? 150.0f : 90.0f;
			step2 = 195.0f;
			step3 = 120.0f;
		} else if (m_timeMod == 1.3f) {
			tol = 2.0f;
			step1 = m_playerScale == 1.0f ? 180.0f : 90.0f;
			step2 = 225.0f;
			step3 = 135.0f;
		} else {
			step1 = 120.0f;
			step2 = 150.0f;
			step3 = 90.0f;
		}

		bool snap = false;
		if (fabsf(objPos.x - (snapPos.x + step1)) <= tol && fabsf(objPos.y - (snapPos.y + flipMod() * 30)) <= tol)
			snap = true;
		else if (fabsf(objPos.x - (snapPos.x + step2)) <= tol && fabsf(objPos.y - (snapPos.y + flipMod() * -30)) <= tol)
			snap = true;
		else if (fabsf(objPos.x - (snapPos.x + step3)) <= tol && fabsf(objPos.y - (snapPos.y + flipMod() * 60)) <= tol)
			snap = true;

		if (snap) {
			float targetX = (float)(obj->getPosition().x + unk_0x488);
			float curX = getPosition().x;
			float newX;
			if (fabsf(targetX - curX) <= tol)
				newX = targetX;
			else if (targetX > curX)
				newX = curX + tol;
			else
				newX = curX - tol;
			setPosition(ccp(newX, getPosition().y));
		}
	}

	m_snapObject = obj;
	unk_0x488 = getPosition().x - obj->getPosition().x;
}

// @0x2606e0 (2.011)
void PlayerObject::ringJump()
{
	if (!m_touchedRing || !m_upKeyPressed || !m_upKeyDown)
		return;

	m_isJumping = true;
	m_onGround = false;
	m_canJump = false;
	m_upKeyPressed = false;

	float scale = m_playerScale == 1.0f ? 1.0f : 0.8f;
	float jump = (float)m_jumpAccel;
	if (m_touchedRing->getType() == unkKey84) {
		jump *= 0.8f;
	} else if (m_touchedRing->getType() == unkKey1022) {
		if (m_flyMode)
			jump *= 0.7f;
	} else if (m_touchedRing->getType() == unkKey141) {
		if (m_flyMode)
			jump *= 0.37f;
		else if (m_birdMode)
			jump *= 0.42f;
		else if (m_rollMode)
			jump *= 0.77f;
		else
			jump *= 0.72f;
	} else if (m_robotMode) {
		jump *= 0.9f;
	}

	if (m_touchedRing->getType() == unkKey1022) {
		if (m_isPlayLayer) {
			PLAY_LAYER->flipGravity(this, !m_gravityFlipped, true);
			PLAY_LAYER->playGravityEffect(m_gravityFlipped);
		} else if (GameManager::sharedState()->getEditorLayer()) {
			GameManager::sharedState()->getEditorLayer()->flipGravity(this, !m_gravityFlipped, true);
		} else {
			flipGravity(!m_gravityFlipped, true);
		}
	}

	m_yVelocity = (double)(flipMod() * jump * scale);

	if (m_rollMode)
		runBallRotation2();
	else
		runRotateAction(false);

	if (!unk_0x458 && !GameManager::sharedState()->getPerformanceMode()
		&& !m_touchedRing->hasBeenActivated() && m_isPlayLayer) {
		ccColor3B color = ccc3(255, 200, 0);
		if (m_touchedRing->getType() == unkKey84)
			color = ccc3(0, 255, 255);
		else if (m_touchedRing->getType() == unkKey141)
			color = ccc3(255, 0, 255);
		else if (m_touchedRing->getType() == unkKey1022)
			color = ccc3(0, 255, 0);
		CCCircleWave* wave = CCCircleWave::create(35.0f, 5.0f, 0.35f, true);
		wave->setColor(color);
		wave->setPosition(m_touchedRing->getPosition());
		wave->followObject(m_touchedRing, true);
		wave->setDelegate(PLAY_LAYER);
		PLAY_LAYER->addCircle(wave);
		m_gameLayer->addChild(wave, 0);
	}

	m_lastGroundPos = getPosition();
	activateStreak();
	m_hasRingJumped = true;

	if (m_rollMode) {
		m_upKeyDown = false;
		m_yVelocity *= 0.7;

	}

	if (m_touchedRing->getType() == unkKey84) {
		if (m_isPlayLayer) {
			PLAY_LAYER->flipGravity(this, !m_gravityFlipped, true);
			PLAY_LAYER->playGravityEffect(m_gravityFlipped);
		} else if (GameManager::sharedState()->getEditorLayer()) {
			GameManager::sharedState()->getEditorLayer()->flipGravity(this, !m_gravityFlipped, true);
		} else {
			flipGravity(!m_gravityFlipped, true);
		}
	}

	if (m_robotMode)
		m_robotSprite->runAnimation("jump_start");

	m_touchedRing->activatedByPlayer(this);
	m_touchedRing->powerOffObject();
	m_touchedRing = nullptr;
	incrementJumps();
}

// @0x25f4e0 (2.011)
void PlayerObject::propellPlayer(float power)
{
	m_isJumping = true;
	m_onGround = false;
	m_canJump = false;
	unk_0x45a = true;

	float scale = m_playerScale == 1.0f ? 1.0f : 0.8f;
	m_yVelocity = (double)(power * 16.0f * flipMod() * scale);
	if (m_rollMode)
		m_yVelocity *= 0.6f;

	runRotateAction(false);

	if (!GameManager::sharedState()->getPerformanceMode() && m_isPlayLayer) {
		CCCircleWave* wave = CCCircleWave::create(10.0f, 40.0f, 0.25f, false);
		ccColor3B color;
		if (power == 0.8f)
			color = ccc3(0, 255, 255);
		else if (1.0f > power)
			color = ccc3(255, 0, 255);
		else
			color = ccc3(255, 200, 0);
		wave->setColor(color);
		wave->setPosition(m_portalP);
		if (m_portalObject) {
			wave->followObject(m_portalObject, true);
			wave->setDelegate(PLAY_LAYER);
			PLAY_LAYER->addCircle(wave);
		}
		m_gameLayer->addChild(wave, 0);
	}

	if (m_robotMode)
		m_robotSprite->runAnimation("jump_start");

	activateStreak();
	m_lastGroundPos = getPosition();
}


// @0x20c450
void PlayerObject::flipGravity(bool flip, bool noEffect)
{
	if (m_gravityFlipped == flip)
		return;

	placeStreakPoint();
	m_gravityFlipped = flip;
	m_lastFlipTime = m_clkTimer;
	unk_0x4ec = 0.0f;
	unk_0x4e8 = 0.0f;
	if (m_wasOnSlope || m_onSlope)
		unk_0x3f8 = !unk_0x3f8;
	resetCollisionLog();
	if (!unk_0x458)
		m_yVelocity *= 0.5;

	m_dragEffect->setAngle(m_dragEffect->getAngle() + 180.0f);
	m_dragEffect->setGravity(ccp(m_dragEffect->getGravity().x, -m_dragEffect->getGravity().y));
	m_burstEffect->setAngle(m_burstEffect->getAngle() + 180.0f);
	m_burstEffect->setGravity(ccp(m_burstEffect->getGravity().x, -m_burstEffect->getGravity().y));
	m_burstEffect2->setAngle(m_burstEffect2->getAngle() + 180.0f);
	m_burstEffect2->setGravity(ccp(m_burstEffect2->getGravity().x, -m_burstEffect2->getGravity().y));

	if (!unk_0x458 && !noEffect)
		spawnPortalCircle(flip ? ccc3(255, 200, 0) : ccc3(0, 150, 255), 45.0f);

	updatePlayerScale();

	m_shipDragEffect->setAngle(m_shipDragEffect->getAngle() + 180.0f);
	m_shipDragEffect->setGravity(ccp(m_shipDragEffect->getGravity().x, -m_shipDragEffect->getGravity().y));

	if (!m_rollMode && PLAY_LAYER && !PLAY_LAYER->getCleanReset() && !m_dartMode && !unk_0x458)
		activateStreak();

	m_lastGroundPos = m_portalP;
	m_canJump = false;

	if (m_rollMode) {
		stopRotation(true);
		runBallRotation2();
	}
}

// @0x25da50 (2.011)
void PlayerObject::updateShipRotation(float dt)
{
	if (m_onSlope)
		return;

	CCPoint pos = getPosition();
	float dy = -(pos.y - m_lastP.y);
	float dx = pos.x - m_lastP.x;

	if (SquareDistance(0.0f, 0.0f, dx, dy) >= dt * 1.2f) {
		float angle = (float)atan2(dy, dx);
		float current = getRotation() * 0.017453292f;
		if (m_didStick && isFlying())
			angle = 0.0f;
		float t = 0.15f;
		if (m_dartMode)
			t = m_playerScale == 1.0f ? 0.25f : 0.4f;
		if (m_birdMode) {
			angle = MAX(angle * -0.4f, -0.08f);
			t = 0.07f;
		}
		if (m_didStick && isFlying())
			t *= 0.25f;
		setRotation(Slerp2D(current, angle, MIN(t * dt, dt)) * 57.29578f);
	}
}

// @0x20f000
void PlayerObject::saveToCheckpoint(PlayerCheckpoint* check)
{
	if (PLAY_LAYER->isFlipping())
		check->setPlayerPos(m_realPlayerPos);
	else
		check->setPlayerPos(getPosition());

	check->setPlayerYVel((float)m_yVelocity);
	check->setFlipGravity(m_gravityFlipped);
	check->setFlyMode(m_flyMode);
	check->setRollMode(m_rollMode);
	check->setBirdMode(m_birdMode);
	check->setDartMode(m_dartMode);
	check->setRobotMode(m_robotMode);
	check->setCanJump(m_canJump);
	check->setGhostType((int)m_ghostType);
	check->setIsScaled(m_playerScale != 1.0f);
	check->setTimeMod(m_timeMod);
}

// @0x263af0 (2.011)
void PlayerObject::loadFromCheckpoint(PlayerCheckpoint* check)
{
	unk_0x458 = true;

	setPosition(check->getPlayerPos());
	m_yVelocity = check->getPlayerYVel();
	flipGravity(check->getFlipGravity(), false);
	m_canJump = check->getCanJump();
	toggleGhostEffect((GhostType)check->getGhostType());
	togglePlayerScale(check->getIsScaled());
	updateTimeMod(check->getTimeMod());

	// switchToFlyMode takes the portal's GameObjectType (ShipPortal / unkKey111 bird / unkKey660 dart)
	if (check->getFlyMode())
		PLAY_LAYER->switchToFlyMode(this, PLAY_LAYER->getCameraPortal(), true, ShipPortal);
	else if (check->getRollMode())
		PLAY_LAYER->switchToRollMode(this, PLAY_LAYER->getCameraPortal(), true);
	else if (check->getBirdMode())
		PLAY_LAYER->switchToFlyMode(this, PLAY_LAYER->getCameraPortal(), true, unkKey111);
	else if (check->getDartMode())
		PLAY_LAYER->switchToFlyMode(this, PLAY_LAYER->getCameraPortal(), true, unkKey660);
	else if (check->getRobotMode())
		PLAY_LAYER->switchToRobotMode(this, PLAY_LAYER->getCameraPortal(), true);


	resetStreak();
	unk_0x458 = false;
}

// @0x210100
void PlayerObject::tryPlaceCheckpoint()
{
	if (!PLAY_LAYER || !PLAY_LAYER->getPracticeMode())
		return;
	if (!GameManager::sharedState()->getGameVariable("0027")) // auto-checkpoints option
		return;
	if (m_ID != 1)
		return;

	// 1.93: the 600 unit spacing became 450 * (speed relative to normal speed)
	float speedMod = (float)(m_xVelocity / 5.77);
	if (isFlying()) {
		if (!m_pendingCheckpoint) {
			CheckpointObject* last = PLAY_LAYER->getLastCheckpoint();
			if (!last || getPosition().x - last->getObject()->getStartPos().x > speedMod * 450.0f) {
				m_pendingCheckpoint = PLAY_LAYER->createCheckpoint();
				m_pendingCheckpoint->retain();
			}
			if (!m_pendingCheckpoint)
				return;
		}
		if (getPosition().x - m_pendingCheckpoint->getObject()->getStartPos().x > speedMod * 450.0f) {
			PLAY_LAYER->storeCheckpoint(m_pendingCheckpoint);
			removePendingCheckpoint();
		}
	} else {
		if (!unk_0x45a && !unk_0x4f1)
			return;
		unk_0x45a = false;
		CheckpointObject* last = PLAY_LAYER->getLastCheckpoint();
		if (last && !(getPosition().x - last->getObject()->getStartPos().x > speedMod * 450.0f))
			return;
		unk_0x460 = true;
		unk_0x464 = getTime();
		PLAY_LAYER->markCheckpoint();
	}
}

// @0x20f400
void PlayerObject::removePendingCheckpoint()
{
	if (m_pendingCheckpoint) {
		GameObject* obj = m_pendingCheckpoint->getObject();
		PLAY_LAYER->removeObjectFromSection(obj);
		obj->removeGlow();
		obj->removeMeAndCleanup();
		m_pendingCheckpoint->release();
		m_pendingCheckpoint = nullptr;
	}
}

// @0x2103c0
void PlayerObject::updateCheckpointTest()
{
	if (unk_0x4f1) {
		tryPlaceCheckpoint();
		unk_0x4f1 = false;
	}

	if (isFlying() && m_ID == 1) {
		unk_0x49c++;
		if (unk_0x49c > 19) {
			unk_0x49c = 0;
			tryPlaceCheckpoint();
		}
	}

	if (unk_0x460 && getTime() - unk_0x464 > 0.1f)
		unk_0x460 = false;
}

// @0x269320 (2.011)
void PlayerObject::resetObject()
{
	unk_0x458 = true;
	m_didStick = false;
	unk_0x3c4 = nullptr;
	m_lastGroundObject = nullptr;
	unk_0x3c0 = nullptr;
	unk_0x4e4 = false;
	unk_0x3d0 = 0.0f;
	unk_0x3d4 = 0.0f;


	deactivateStreak();
	removePendingCheckpoint();
	unk_0x460 = false;
	unk_0x4f1 = false;
	m_lastGroundPos = CCPointZero;
	m_portalObject = nullptr;
	m_portalP = CCPointZero;
	m_isLocked = false;
	m_snapObject = nullptr;
	unk_0x45a = false;
	m_onSlope = false;
	m_wasOnSlope = false;
	m_slopeYVel = 0.0f;
	unk_0x3f4 = -1;
	unk_0x4dc = 0.0f;
	unk_0x4e6 = false;
	unk_0x4d8 = 0.0f;
	unk_0x3ec = nullptr;
	unk_0x3e8 = nullptr;
	unk_0x3e5 = false;
	unk_0x4e8 = 0.0f;
	unk_0x4ec = 0.0f;
	m_clkTimer = 0.0;
	m_isJumping = false;

	if (m_isPlayLayer)
		setPosition(PLAY_LAYER->getStartPos());
	m_yVelocity = 0.0;

	flipGravity(false, false);
	toggleFlyMode(false);
	toggleRollMode(false);
	toggleRobotMode(false);
	toggleBirdMode(false);
	toggleDartMode(false);
	toggleRobotMode(false);
	togglePlayerScale(false);
	stopRotation(false);
	setRotation(0.0f);
	m_isDead = false;

	stopActionByTag(3);
	setOpacity(255);
	toggleGhostEffect(GhostType::Disabled);
	updateTimeMod(0.9f);

	if (PLAY_LAYER && !PLAY_LAYER->getCleanReset() && !m_disableEffects) {
		runAction(CCSequence::create(CCBlink::create(0.4f, 4), CCShow::create(), nullptr));
		if (!GameManager::sharedState()->getPerformanceMode()) {
			for (int i = 0; i != 4; i++) {
				runAction(CCSequence::create(
					CCDelayTime::create(i * 0.1f),
					CCCallFunc::create(this, callfunc_selector(PlayerObject::spawnCircle)),
					nullptr));
			}
		}
	}

	resetStreak();
	levelFlipFinished();
	touchedObject(nullptr);

	unk_0x458 = false;
}

// @0x2651f0 (2.011)
void PlayerObject::playerDestroyed(bool skipEffects)
{
	if (unk_0x460) {
		PLAY_LAYER->removeLastCheckpoint();
		unk_0x460 = false;
	}
	if (m_dartMode)
		fadeOutStreak2(0.2f);

	m_isDead = true;
	stopRotation(true);
	deactivateParticle();
	touchedObject(nullptr);
	m_dragEffect2->stopSystem();
	m_dragEffect3->stopSystem();
	m_shipDragEffect->stopSystem();
	m_burstEffect2->stopSystem();
	m_lastPosition = getPosition();
	m_robotSprite->getFireBoostSprite()->stopAllActions();
	m_robotSprite->getFireBoostSprite()->setVisible(false);
	toggleGhostEffect(GhostType::Disabled);


	if (!m_isPlayLayer || skipEffects) {
		setOpacity(0);
		return;
	}

	CCAction* fade = CCFadeTo::create(0.05f, 0);
	fade->setTag(3);
	runAction(fade);

	CCParticleSystemQuad* explode = CCParticleSystemQuad::create("explodeEffect.plist");
	explode->setPositionType(kCCPositionTypeGrouped);
	m_gameLayer->addChild(explode, 3);
	explode->setAutoRemoveOnFinish(true);
	explode->setPosition(getPosition());
	explode->setStartColor(ccc4f(m_glowColor1.r / 255.0f, m_glowColor1.g / 255.0f, m_glowColor1.b / 255.0f, 1.0f));
	explode->setScale(m_playerScale);
	explode->resetSystem();

	CCCircleWave* wave = CCCircleWave::create(m_playerScale * 10.0f, m_playerScale * 90.0f, 0.5f, false);
	wave->setColor(m_glowColor1);
	wave->setPosition(getPosition());
	m_gameLayer->addChild(wave, 0);
}

// @0x20d900
void PlayerObject::lockPlayer()
{
	m_isLocked = true;
	stopActionByTag(0);
	stopActionByTag(1);
	releaseButton(PlayerButton::Jump);
	deactivateParticle();
	m_onGround = false;
	if (m_dartMode)
		fadeOutStreak2(0.4f);
}

// @0x20b4a0
void PlayerObject::activateStreak()
{
	if (levelFlipping())
		return;
	if (GameManager::sharedState()->getEditMode())
		return;
	unk_0x4f0 = true;
	m_playerStreak->resumeStroke();
	if (m_dartMode) {
		m_hardStreak->stopAllActions();
		m_hardStreak->setOpacity(255);
		m_hardStreak->resumeStroke();
	}
}

// @0x20b870
void PlayerObject::deactivateStreak()
{
	m_playerStreak->stopStroke();
	if (unk_0x4f0) {
		unk_0x4f0 = false;
		fadeOutStreak2(m_isPlayLayer ? 0.2f : 0.6f);
	}
}

// @0x20b7c0
void PlayerObject::fadeOutStreak2(float duration)
{
	if (m_hardStreak->getActionByTag(7))
		return;
	CCAction* seq = CCSequence::create(
		CCFadeOut::create(duration),
		CCCallFunc::create(m_hardStreak, callfunc_selector(HardStreak::stopStroke)),
		nullptr);
	seq->setTag(7);
	m_hardStreak->runAction(seq);
}

// @0x20bff0
void PlayerObject::placeStreakPoint()
{
	if (!unk_0x458 && m_dartMode && !m_isLocked && unk_0x4f0 && !levelFlipping())
		m_hardStreak->addPoint(getPosition());
	unk_0x3b0 = false;
}

// @0x209ee0
void PlayerObject::resetStreak()
{
	if (levelFlipping())
		return;
	m_playerStreak->reset();
	m_playerStreak->setPosition(getPosition() + ccp(-5.0f, 0.0f));
	m_hardStreak->reset();
	m_hardStreak->setOpacity(255);
	m_hardStreak->stopAllActions();
}

// @0x25f950 (2.011)
void PlayerObject::setupStreak()
{
	m_streakID = MIN(MAX(GameManager::sharedState()->getPlayerStreak(), 1), 4);
	unk_0x400 = GameManager::sharedState()->getPlayerGlow();

	const char* texture = CCString::createWithFormat("streak_%02d_001.png", m_streakID)->getCString();
	float fade = 0.3f;
	float stroke = 10.0f;
	if (m_streakID == 2)
		stroke = 14.0f;
	else if (m_streakID == 3)
		stroke = 8.5f;
	else if (m_streakID == 4)
		fade = 0.4f;

	m_playerStreak = CCMotionStreak::create(fade, 3.0f, stroke, ccWHITE, texture);

	m_playerStreak->setM_fMaxSeg(50.0f);
	m_gameLayer->addChild(m_playerStreak, 0);
	ccBlendFunc additive = { GL_SRC_ALPHA, GL_ONE };
	m_playerStreak->setBlendFunc(additive);

	m_hardStreak = HardStreak::create();
	m_gameLayer->addChild(m_hardStreak, 0);
	if (GameManager::sharedState()->getPlayerColor() == 15)
		m_hardStreak->setDisableDual(true);
	else
		m_hardStreak->setBlendFunc(additive);
	deactivateStreak();
}

// @0x25fcb0 (2.011)
void PlayerObject::updatePlayerScale()
{
	stopActionByTag(5);
	setScaleX(m_playerScale);
	if ((isFlying() || m_robotMode) && m_gravityFlipped)
		setScaleY(-m_playerScale);
	else
		setScaleY(m_playerScale);
}

// @0x20b8e0
void PlayerObject::levelWillFlip()
{
	m_dragEffect2->setLife(unk_0x450 * 0.3f);
	deactivateStreak();
}

// @0x20dac0
void PlayerObject::levelFlipFinished()
{
	m_dragEffect2->setLife(unk_0x450);
	if (isFlying()) {
		resetStreak();
		activateStreak();
		if (m_dartMode)
			placeStreakPoint();
	}
}

// @0x2080f0
void PlayerObject::incrementJumps()
{
	if (m_isPlayLayer) {
		PLAY_LAYER->incrementJumps();
		m_hasJumped = true;
	}
}

// @0x209e30
void PlayerObject::playBurstEffect()
{
	if (!levelFlipping()) {
		m_burstEffect->resumeSystem();
		stopActionByTag(6);
		CCAction* seq = CCSequence::create(
			CCDelayTime::create(0.12f),
			CCCallFunc::create(this, callfunc_selector(PlayerObject::stopBurstEffect)),
			nullptr);
		seq->setTag(6);
		runAction(seq);
	}
}

// @0x207350
void PlayerObject::stopBurstEffect()
{
	m_burstEffect->stopSystem();
}

// @0x207380
void PlayerObject::deactivateParticle()
{
	if (m_dragEffectActive)
		m_dragEffect->stopSystem();
	m_dragEffectActive = false;
}

// @0x207540
void PlayerObject::spawnCircle()
{
	if (GameManager::sharedState()->getPerformanceMode())
		return;

	CCCircleWave* wave = CCCircleWave::create(70.0f, 2.0f, 0.3f, true);
	wave->setColor(m_glowColor1);
	wave->setPosition(getPosition());
	m_gameLayer->addChild(wave, 0);
	wave->followObject(this, true);
	wave->setDelegate(PLAY_LAYER);
	PLAY_LAYER->addCircle(wave);
	wave->setCircleMode(CircleMode::Outline);
}

// @0x208690
void PlayerObject::spawnPortalCircle(ccColor3B color, float radius)
{
	if (m_isPlayLayer && !unk_0x458 && !PLAY_LAYER->getIsResetting()
		&& !GameManager::sharedState()->getPerformanceMode()
		&& !m_portalP.equals(CCPointZero)) {
		CCCircleWave* wave = CCCircleWave::create(radius, 5.0f, 0.3f, true);
		wave->setColor(color);
		wave->setPosition(m_portalP);
		if (m_portalObject) {
			wave->followObject(m_portalObject, true);
			wave->setDelegate(PLAY_LAYER);
			PLAY_LAYER->addCircle(wave);
		}
		m_gameLayer->addChild(wave, 0);
	}
}

// @0x208830
void PlayerObject::spawnScaleCircle()
{
	if (unk_0x458 || PLAY_LAYER->getIsResetting())
		return;
	if (GameManager::sharedState()->getPerformanceMode())
		return;

	ccColor3B color;
	CCCircleWave* wave;
	if (m_playerScale == 1.0f) {
		color = ccc3(0, 255, 150);
		wave = CCCircleWave::create(10.0f, 40.0f, 0.3f, false);
	} else {
		color = ccc3(255, 0, 150);
		wave = CCCircleWave::create(50.0f, 2.0f, 0.25f, true);
	}
	wave->setColor(color);
	wave->setPosition(getPosition());
	m_gameLayer->addChild(wave, 0);
	wave->followObject(this, true);
	wave->setDelegate(PLAY_LAYER);
	PLAY_LAYER->addCircle(wave);
}

// @0x209b50
void PlayerObject::runRotateAction(bool arg)
{
	if (m_isLocked)
		return;
	stopRotation(arg);
	if (m_rollMode)
		runBallRotation(1.0f);
	else
		runNormalRotation();
}

// @0x25dcb0 (2.011)
void PlayerObject::runNormalRotation()
{
	if (isFlying() || m_robotMode)
		return;
	CCAction* rotate = CCRotateBy::create(m_playerScale == 1.0f ? 0.43333334f : 0.33333334f, (float)(flipMod() * 180));
	rotate->setTag(0);
	runAction(rotate);
}

// @0x2097a0
void PlayerObject::runBallRotation(float mod)
{
	unk_0x3e4 = mod != 1.0f;
	float scale = m_playerScale == 1.0f ? 1.0f : 0.8f;
	float speed;
	if (m_timeMod == 0.7f)
		speed = 1.2405637502670288f;
	else if (m_timeMod == 1.1f)
		speed = 0.8042434453964233f;
	else if (m_timeMod == 1.3f)
		speed = 0.6657692790031433f;
	else
		speed = 1.0f;

	CCAction* rotate = CCRepeatForever::create(CCRotateBy::create(scale * 0.2f * speed, (float)(flipMod() * 120) * mod));
	rotate->setTag(0);
	runAction(rotate);
}

// @0x209670
void PlayerObject::runBallRotation2()
{
	float scale = m_playerScale == 1.0f ? 1.0f : 0.8f;
	float speed;
	if (m_timeMod == 0.7f)
		speed = 1.2405637502670288f;
	else if (m_timeMod == 1.1f)
		speed = 0.8042434453964233f;
	else if (m_timeMod == 1.3f)
		speed = 0.6657692790031433f;
	else
		speed = 1.0f;

	CCAction* rotate = CCEaseOut::create(CCRotateBy::create((float)(scale * 0.4 * speed), (float)(flipMod() * -200)), 1.6f);
	rotate->setTag(1);
	runAction(rotate);
}

// @0x208140
void PlayerObject::stopRotation(bool arg)
{
	stopActionByTag(0);
	stopActionByTag(1);
	unk_0x3e4 = false;
}

// @0x20fb20
void PlayerObject::toggleFlyMode(bool enable)
{
	if (m_flyMode == enable)
		return;

	unk_0x454 = m_clkTimer;
	m_flyMode = enable;
	if (enable)
		switchedToMode(ShipPortal);

	stopRotation(false);
	m_yVelocity *= 0.5;
	setRotation(0.0f);
	m_onGround = false;
	m_canJump = false;
	unk_0x45a = false;
	removePendingCheckpoint();

	if (!m_flyMode) {
		resetPlayerIcon();
		return;
	}

	updatePlayerShipFrame(GameManager::sharedState()->getPlayerShip());
	m_iconSprite->setScale(0.55f);
	m_iconSprite->setPosition(ccp(0.0f, 5.0f));
	m_vehicleSprite->setVisible(true);
	m_vehicleSprite->setPosition(ccp(0.0f, -5.0f));
	updatePlayerGlow();
	m_dragEffect2->resetSystem();
	m_dragEffect3->resetSystem();
	m_dragEffect3->stopSystem();
	m_dragEffect3Active = false;
	deactivateParticle();
	spawnPortalCircle(ccc3(255, 0, 255), 50.0f);
	activateStreak();
	updatePlayerScale();
}

// @0x263e40 (2.011)
void PlayerObject::toggleBirdMode(bool enable)
{
	if (m_birdMode == enable)
		return;

	unk_0x454 = m_clkTimer;
	m_birdMode = enable;
	if (enable)
		switchedToMode(unkKey111);

	stopRotation(false);
	m_yVelocity *= 0.5;
	setRotation(0.0f);
	m_onGround = false;
	m_canJump = false;
	unk_0x45a = false;
	removePendingCheckpoint();

	if (!m_birdMode) {
		resetPlayerIcon();
		return;
	}

	updatePlayerBirdFrame(GameManager::sharedState()->getPlayerBird());
	m_iconSprite->setScale(0.55f);
	m_iconSprite->setPosition(ccp(0.0f, 5.0f));
	m_vehicleSprite->setVisible(true);
	m_vehicleSprite->setPosition(ccp(0.0f, -7.0f));
	updatePlayerGlow();
	ccColor4F color = ccc4f(m_glowColor2.r / 255.0f, m_glowColor2.g / 255.0f, m_glowColor2.b / 255.0f, 1.0f);
	m_dragEffect2->setStartColor(color);
	m_dragEffect2->setEndColor(color);
	m_dragEffect2->resetSystem();
	deactivateParticle();
	spawnPortalCircle(ccc3(255, 200, 0), 50.0f);
	activateStreak();
	updatePlayerScale();
	m_vehicleSpriteThird->setVisible(true);
}

// @0x264700 (2.011)
void PlayerObject::toggleRollMode(bool enable)
{
	if (m_rollMode == enable)
		return;

	unk_0x454 = m_clkTimer;
	m_rollMode = enable;
	if (enable)
		switchedToMode(unkKey47);

	if (m_rollMode) {
		updatePlayerRollFrame(m_playerScale == 1.0f ? GameManager::sharedState()->getPlayerBall() : 0);
		spawnPortalCircle(ccc3(255, 50, 50), 50.0f);
	} else {
		updatePlayerFrame(m_playerScale == 1.0f ? GameManager::sharedState()->getPlayerFrame() : 0);
		setRotation(m_gravityFlipped ? 180.0f : 0.0f);
	}

	stopRotation(true);
}

// @0x264850 (2.011)
void PlayerObject::toggleDartMode(bool enable)
{
	if (m_dartMode == enable)
		return;

	unk_0x454 = (float)m_clkTimer;
	m_dartMode = enable;
	if (enable)
		switchedToMode(unkKey660);

	stopRotation(false);
	m_yVelocity *= 0.5;
	setRotation(0.0f);
	m_onGround = false;
	m_canJump = false;
	unk_0x45a = false;
	removePendingCheckpoint();

	if (!m_dartMode) {
		updatePlayerFrame(m_playerScale == 1.0f ? GameManager::sharedState()->getPlayerFrame() : 0);
		resetPlayerIcon();
	} else {
		m_groundHeight = 20.0f;
		unk_0x230 = 10.0f;
		unk_0x234 = 10.0f;
		updatePlayerDartFrame(GameManager::sharedState()->getPlayerDart());

		spawnPortalCircle(ccc3(255, 200, 0), 50.0f);
		activateStreak();
		updatePlayerScale();
		deactivateParticle();
		if (!unk_0x47d)
			m_playerStreak->setColor(ccWHITE);
		else
			m_playerStreak->setColor(ccBLACK);
		m_hardStreak->reset();
		placeStreakPoint();
		if (m_isPlayLayer && !unk_0x458 && !PLAY_LAYER->getIsResetting()) {
			CCCircleWave* wave = CCCircleWave::create(10.0f, 60.0f, 0.4f, false);
			wave->setColor(m_glowColor1);
			wave->setPosition(m_portalP);
			wave->setCircleMode(CircleMode::Outline);
			wave->setLineWidth(4);
			m_gameLayer->addChild(wave, 0);
		}
	}

	m_playerStreak->setStroke(10.0f * m_playerScale * (m_dartMode ? 0.8f : 1.0f));
}

// @0x2640e0 (2.011)
void PlayerObject::switchedToMode(GameObjectType mode)
{
	if (mode != ShipPortal)
		toggleFlyMode(false);
	if (mode != unkKey111)
		toggleBirdMode(false);
	if (mode != unkKey47)
		toggleRollMode(false);
	if (mode != unkKey660)
		toggleDartMode(false);
	if (mode != unkKey745)
		toggleRobotMode(false);
}

// @0x263480 (2.011)
void PlayerObject::togglePlayerScale(bool scaled)
{
	if (m_playerScale == 1.0f) {
		if (!scaled)
			return;
		m_playerScale = 0.6f;
		if (m_rollMode)
			updatePlayerRollFrame(0);
		else if (!m_robotMode && !m_dartMode)
			updatePlayerFrame(0);
	} else {
		if (scaled)
			return;
		m_playerScale = 1.0f;
		if (m_rollMode)
			updatePlayerRollFrame(GameManager::sharedState()->getPlayerBall());
		else if (!m_robotMode && !m_dartMode)
			updatePlayerFrame(m_currentIcon);
	}

	m_scaleModX = m_playerScale;
	m_scaleModY = m_playerScale;

	m_landEffect1->setScale(m_playerScale);
	m_landEffect2->setScale(m_playerScale);
	m_dragEffect->setScale(m_playerScale);
	m_shipDragEffect->setScale(m_playerScale);
	m_dragEffect2->setScale(m_playerScale);
	m_dragEffect3->setScale(m_playerScale);
	m_burstEffect->setScale(m_playerScale);
	m_burstEffect2->setScale(m_playerScale);

	m_playerStreak->setStroke(10.0f * m_playerScale * (m_dartMode ? 0.8f : 1.0f));
	if (m_isPlayLayer || m_dartMode)
		m_hardStreak->setStrokeScale(m_playerScale);

	if (m_ghostTrail)
		m_ghostTrail->setScaleMod(m_playerScale);

	stopActionByTag(5);

	float scaleY = m_playerScale;
	if (m_gravityFlipped && (isFlying() || m_robotMode))
		scaleY = -m_playerScale;

	if (!m_isPlayLayer || unk_0x458 || PLAY_LAYER->getIsResetting()) {
		setScaleX(m_playerScale);
		setScaleY(scaleY);
	} else {
		CCAction* scaleAction = CCEaseElasticOut::create(CCScaleTo::create(0.5f, m_playerScale, scaleY));
		scaleAction->setTag(5);
		runAction(scaleAction);

		ccColor3B color = m_playerScale == 1.0f ? ccc3(0, 255, 150) : ccc3(255, 0, 150);
		PLAY_LAYER->lightningFlash(m_portalP, color);
		spawnPortalCircle(color, 45.0f);
		spawnScaleCircle();
	}

	if (m_rollMode && getActionByTag(0))
		runRotateAction(false);
	placeStreakPoint();
	updateRobotAnimationSpeed();
}


// @0x20ac60
void PlayerObject::toggleGhostEffect(GhostType type)
{
	if (m_ghostType == type)
		return;

	m_ghostType = type;

	if (m_ghostTrail) {
		m_ghostTrail->stopTrail();
		m_ghostTrail = nullptr;
	}

	if (m_ghostType != GhostType::Enabled)
		return;

	ccColor3B color = m_iconSprite->getColor();
	CCNode* parent;
	if (color.r == 0 && color.g == 0 && color.b == 0) {
		m_ghostTrail = GhostTrailEffect::create();
		m_ghostTrail->setPosTarget(this);
		m_ghostTrail->setScaleMod(m_playerScale);
		m_ghostTrail->setStartAlpha(200.0f);
		m_ghostTrail->setGhostColor(ccBLACK);
		m_ghostTrail->runWithTarget(m_iconSprite, 0.05f, 0.4f, 0.0f, 0.6f, false);
		parent = PLAY_LAYER->getBatchNodePlayer();
	} else {
		m_ghostTrail = GhostTrailEffect::create();
		m_ghostTrail->setPosTarget(this);
		m_ghostTrail->doBlendAdditive();
		m_ghostTrail->setScaleMod(m_playerScale);
		m_ghostTrail->setStartAlpha(200.0f);
		m_ghostTrail->setGhostColor(m_glowColor1);
		m_ghostTrail->runWithTarget(m_iconSprite, 0.05f, 0.4f, 0.0f, 0.6f, false);
		parent = PLAY_LAYER->getBatchNodeAddPlayer();
	}
	m_ghostTrail->setPTarget(parent);
	PLAY_LAYER->getGameLayer()->addChild(m_ghostTrail);
}

// @0x20be50
void PlayerObject::resetPlayerIcon()
{
	unk_0x230 = 30.0f;
	unk_0x234 = 30.0f;

	m_groundHeight = 30.0f;
	runRotateAction(false);
	m_iconSprite->setScale(1.0f);
	m_iconSprite->setPosition(CCPointZero);
	m_vehicleSprite->setVisible(false);
	m_vehicleSpriteThird->setVisible(false);
	updatePlayerGlow();
	m_dragEffect2->stopSystem();
	m_dragEffect3->stopSystem();
	m_shipDragEffect->stopSystem();
	m_dragEffect2->setStartColor(ccc4f(1.0f, 100.0f / 255.0f, 0.0f, 1.0f));
	m_dragEffect2->setEndColor(ccc4f(1.0f, 0.0f, 0.0f, 1.0f));
	if (m_streakID == 2)
		m_playerStreak->setColor(ccWHITE);
	else
		m_playerStreak->setColor(m_glowColor2);
	deactivateStreak();
	updatePlayerScale();
}

// @0x25fd60 (2.011)
void PlayerObject::updatePlayerGlow()
{
	ccColor3B color = m_iconSprite->getColor();
	bool black = color.r == 0 && color.g == 0 && color.b == 0;

	m_iconGlow->setScale(m_iconSprite->getScale());
	m_iconGlow->setPosition(m_iconSprite->getPosition());

	bool glow = black || unk_0x400;
	if (glow && !m_robotSprite->isVisible()) {
		m_iconGlow->setVisible(true);
		m_vehicleGlow->setVisible(m_vehicleSprite->isVisible());
	} else {
		m_iconGlow->setVisible(false);
		m_vehicleGlow->setVisible(false);
	}

	m_vehicleGlow->setPosition(m_vehicleSprite->getPosition());

	if (glow && m_robotSprite->isVisible())
		m_robotSprite->showGlow();
	else
		m_robotSprite->hideGlow();
}

// @0x25e340 (2.011)
void PlayerObject::updateGlowColor()
{
	ccColor3B c1 = m_iconSprite->getColor();
	ccColor3B c2 = m_iconSpriteSecondary->getColor();
	bool c1Black = c1.r == 0 && c1.g == 0 && c1.b == 0;
	bool c2Black = c2.r == 0 && c2.g == 0 && c2.b == 0;

	if (c1Black) {
		if (c2Black) {
			m_glowColor1 = ccc3(255, 255, 255);
			m_glowColor2 = ccc3(255, 255, 255);
		} else {
			m_glowColor1 = c2;
			m_glowColor2 = c2;
		}
	} else {
		if (c2Black) {
			m_glowColor1 = c1;
			m_glowColor2 = c1;
		} else {
			m_glowColor1 = c1;
			m_glowColor2 = c2;
		}
	}

	ccColor4F color = ccc4f(m_glowColor1.r / 255.0f, m_glowColor1.g / 255.0f, m_glowColor1.b / 255.0f, 1.0f);
	m_dragEffect->setStartColor(color);
	m_landEffect1->setStartColor(color);
	m_landEffect2->setStartColor(color);
	m_burstEffect->setStartColor(color);
	m_burstEffect->setEndColor(color);

	if (m_streakID != 2)
		m_playerStreak->setColor(m_glowColor2);

	if (m_isPlayLayer || m_dartMode)
		m_hardStreak->setColor(c1);

	unk_0x47d = c1Black;
	bool glow = c1Black || unk_0x400;
	if (glow && !m_robotSprite->isVisible()) {
		m_iconGlow->setVisible(true);
		m_vehicleGlow->setVisible(m_vehicleSprite->isVisible());
	} else {
		m_iconGlow->setVisible(false);
		m_vehicleGlow->setVisible(false);
	}

	m_iconGlow->setColor(m_glowColor2);
	m_vehicleGlow->setColor(m_glowColor2);

	if (glow && m_robotSprite->isVisible())
		m_robotSprite->showGlow();
	else
		m_robotSprite->hideGlow();
	m_robotSprite->updateGlowColor(m_glowColor2, false);
}


// @0x25e780 (2.011)
void PlayerObject::updatePlayerFrame(int frame)
{
	frame = frame < 0 ? 0 : MIN(frame, 64);
	if (frame != 0)
		m_currentIcon = frame;

	CCSpriteFrameCache* cache = CCSpriteFrameCache::sharedSpriteFrameCache();
	m_iconSprite->setDisplayFrame(cache->spriteFrameByName(CCString::createWithFormat("player_%02d_001.png", frame)->getCString()));
	m_iconSpriteSecondary->setDisplayFrame(cache->spriteFrameByName(CCString::createWithFormat("player_%02d_2_001.png", frame)->getCString()));
	m_iconGlow->setDisplayFrame(cache->spriteFrameByName(CCString::createWithFormat("player_%02d_glow_001.png", frame)->getCString()));

	CCSize size = m_iconSprite->getContentSize();
	m_iconSpriteSecondary->setPosition(ccp(size.width * 0.5f, size.height * 0.5f));
}

// @0x25e920 (2.011)
void PlayerObject::updatePlayerShipFrame(int frame)
{
	if (frame <= 0)
		frame = 1;
	else
		frame = MIN(frame, 25);

	CCSpriteFrameCache* cache = CCSpriteFrameCache::sharedSpriteFrameCache();
	m_vehicleSprite->setDisplayFrame(cache->spriteFrameByName(CCString::createWithFormat("ship_%02d_001.png", frame)->getCString()));
	m_vehicleSpriteSecondary->setDisplayFrame(cache->spriteFrameByName(CCString::createWithFormat("ship_%02d_2_001.png", frame)->getCString()));
	m_vehicleGlow->setDisplayFrame(cache->spriteFrameByName(CCString::createWithFormat("ship_%02d_glow_001.png", frame)->getCString()));

	CCSize size = m_vehicleSprite->getContentSize();
	m_vehicleSpriteSecondary->setPosition(ccp(size.width * 0.5f, size.height * 0.5f));
}

// @0x25ecd0 (2.011)
void PlayerObject::updatePlayerRollFrame(int frame)
{
	frame = MIN(frame, 18);
	if (frame < 0)
		frame = 0;

	CCSpriteFrameCache* cache = CCSpriteFrameCache::sharedSpriteFrameCache();
	m_iconSprite->setDisplayFrame(cache->spriteFrameByName(CCString::createWithFormat("player_ball_%02d_001.png", frame)->getCString()));
	m_iconSpriteSecondary->setDisplayFrame(cache->spriteFrameByName(CCString::createWithFormat("player_ball_%02d_2_001.png", frame)->getCString()));
	m_iconGlow->setDisplayFrame(cache->spriteFrameByName(CCString::createWithFormat("player_ball_%02d_glow_001.png", frame)->getCString()));

	CCSize size = m_iconSprite->getContentSize();
	m_iconSpriteSecondary->setPosition(ccp(size.width * 0.5f, size.height * 0.5f));
}

// @0x25eac0 (2.011)
void PlayerObject::updatePlayerBirdFrame(int frame)
{
	if (frame <= 0)
		frame = 1;
	else
		frame = MIN(frame, 18);

	CCSpriteFrameCache* cache = CCSpriteFrameCache::sharedSpriteFrameCache();
	m_vehicleSprite->setDisplayFrame(cache->spriteFrameByName(CCString::createWithFormat("bird_%02d_001.png", frame)->getCString()));
	m_vehicleSpriteSecondary->setDisplayFrame(cache->spriteFrameByName(CCString::createWithFormat("bird_%02d_2_001.png", frame)->getCString()));
	m_vehicleSpriteThird->setDisplayFrame(cache->spriteFrameByName(CCString::createWithFormat("bird_%02d_3_001.png", frame)->getCString()));
	m_vehicleGlow->setDisplayFrame(cache->spriteFrameByName(CCString::createWithFormat("bird_%02d_glow_001.png", frame)->getCString()));

	CCSize size = m_vehicleSprite->getContentSize();
	m_vehicleSpriteSecondary->setPosition(ccp(size.width * 0.5f, size.height * 0.5f));
	m_vehicleSpriteThird->setPosition(m_vehicleSpriteSecondary->getPosition());
}

// @0x25eec0 (2.011)
void PlayerObject::updatePlayerDartFrame(int frame)
{
	if (frame <= 0)
		frame = 1;
	else
		frame = MIN(frame, 13);

	const char* dartFrame = CCString::createWithFormat("dart_%02d_001.png", frame)->getCString();
	const char* dartFrame2 = CCString::createWithFormat("dart_%02d_2_001.png", frame)->getCString();
	const char* dartGlow = CCString::createWithFormat("dart_%02d_glow_001.png", frame)->getCString();


	m_iconSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(dartFrame));
	m_iconSpriteSecondary->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(dartFrame2));
	m_iconGlow->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(dartGlow));

	CCSize size = m_iconSprite->getContentSize();
	m_iconSpriteSecondary->setPosition(ccp(size.width * 0.5f, size.height * 0.5f));
}

// @0x25ca30 (2.011)
void PlayerObject::setPosition(const CCPoint& position)
{
	m_objectRectDirty = true;
	m_orientedRectDirty = true;
	GameObject::setPosition(position);
	unk_0x42c->setPosition(position);

	CCPoint worldPos;
	CCPoint offset = m_birdMode ? ccp(0.0f, -3.0f) : ccp(-12.0f, -4.0f);
	worldPos = convertToWorldSpace(m_vehicleSprite->getPosition() + offset);
	if (m_dragEffect2->getParent())
		m_dragEffect2->setPosition(m_dragEffect2->getParent()->convertToNodeSpace(worldPos));
	m_dragEffect3->setPosition(m_dragEffect2->getPosition());
	m_burstEffect->setPosition(m_dragEffect2->getPosition());
	if (m_burstEffect2->getParent()) {
		CCPoint fireWorld = m_robotSprite->getFireBoostSprite()->getParent()->convertToWorldSpace(m_robotSprite->getFireBoostSprite()->getPosition());
		m_burstEffect2->setPosition(m_burstEffect2->getParent()->convertToNodeSpace(fireWorld));
	}

	int groundFlip = unk_0x45f ? flipMod() : -flipMod();
	CCPoint dragOffset = ccp(0.0f, 0.0f);
	if (m_robotMode)
		dragOffset = ccp(0.0f, -2.0f);
	m_dragEffect->setPosition(getPosition() + ccp((dragOffset.x - 10.0f) * m_playerScale, (dragOffset.y - 13.0f) * groundFlip * m_playerScale));
	m_shipDragEffect->setPosition(getPosition() + ccp(m_playerScale, (flipMod() * -15) * m_playerScale));

	if (m_flyMode) {
		m_playerStreak->setPosition(m_dragEffect2->getPosition() + ccp(4.0f, 0.0f));

	} else if (m_birdMode) {
		if (m_playerStreak->getParent()) {
			CCPoint streakWorld = convertToWorldSpace(m_vehicleSprite->getPosition() + ccp(0.0f, 0.0f));
			m_playerStreak->setPosition(m_playerStreak->getParent()->convertToNodeSpace(streakWorld));
		}
	} else {
		m_playerStreak->setPosition(getPosition() + ccp(-2.0f * m_playerScale, 0.0f));
	}

	if (unk_0x4f0 && m_dartMode)
		m_hardStreak->setEndPoint(getPosition());
}

// @0x206eb0
CCPoint PlayerObject::getRealPosition()
{
	return getPosition();
}

// @0x25aaf0 (2.011)
void PlayerObject::setColor(const ccColor3B& color)
{
	CCSprite::setColor(color);
	m_iconSprite->setColor(color);
	m_vehicleSprite->setColor(color);
	m_robotSprite->updateColor01(color);
}

// @0x25e280 (2.011)
void PlayerObject::setSecondColor(const ccColor3B& color)
{
	m_iconSpriteSecondary->setColor(color);
	m_vehicleSpriteSecondary->setColor(color);
	m_robotSprite->updateColor02(color);
}

// @0x206b50
void PlayerObject::setVisible(bool visible)
{
	GameObject::setVisible(visible);
	if (unk_0x42c)
		unk_0x42c->setVisible(visible);
}

// @0x206bb0
void PlayerObject::setScale(float scale)
{
	GameObject::setScale(scale);
	if (unk_0x42c)
		unk_0x42c->setScale(scale);
}

// @0x206c70
void PlayerObject::setScaleX(float scale)
{
	GameObject::setScaleX(scale);
	if (unk_0x42c)
		unk_0x42c->setScaleX(scale);
}

// @0x206c10
void PlayerObject::setScaleY(float scale)
{
	GameObject::setScaleY(scale);
	if (unk_0x42c)
		unk_0x42c->setScaleY(scale);
}

// @0x206e00
void PlayerObject::setRotation(float rotation)
{
	GameObject::setRotation(rotation);
	if (unk_0x42c)
		unk_0x42c->setRotation(rotation);
}

// @0x206d30
void PlayerObject::setFlipX(bool flip)
{
	GameObject::setFlipX(flip);
	if (unk_0x42c)
		unk_0x42c->CCSprite::setFlipX(flip);
	m_iconSprite->CCSprite::setFlipX(flip);
	m_iconSpriteSecondary->CCSprite::setFlipX(flip);
	m_vehicleSprite->CCSprite::setFlipX(flip);
	m_vehicleSpriteSecondary->CCSprite::setFlipX(flip);
	m_vehicleSpriteThird->CCSprite::setFlipX(flip);
	m_vehicleGlow->CCSprite::setFlipX(flip);
}

// @0x206cd0
void PlayerObject::setFlipY(bool flip)
{
	GameObject::setFlipY(flip);
	if (unk_0x42c)
		unk_0x42c->CCSprite::setFlipY(flip);
}

// @0x2071f0
void PlayerObject::setOpacity(GLubyte opacity)
{
	GameObject::setOpacity(opacity);
	m_iconSprite->setOpacity(opacity);
	m_iconSpriteSecondary->setOpacity(opacity);
	m_iconGlow->setOpacity(opacity);
	m_vehicleSprite->setOpacity(opacity);
	m_vehicleSpriteSecondary->setOpacity(opacity);
	m_vehicleSpriteThird->setOpacity(opacity);
	m_vehicleGlow->setOpacity(opacity);
	m_robotSprite->setOpacity(opacity);
}

// @0x208b80
bool PlayerObject::buttonDown(PlayerButton button)
{
	if (button == PlayerButton::Jump)
		return m_upKeyDown;
	return false;
}

// @0x2070e0
OBB2D* PlayerObject::getOrientedBox()
{
	updateOrientedBox();
	return m_orientedBox;
}

// @0x208320
float PlayerObject::getModifiedSlopeYVel()
{
	double mod;
	double time = m_clkTimer - unk_0x3a8;
	if (0.1f > time)
		mod = MAX(time * 10.0f, (double)0.4f);
	else
		mod = 1.0;
	return (float)(m_slopeYVel * mod);
}

// @0x208390
void PlayerObject::updateSlopeYVelocity(float dt)
{
}

// @0x208260
void PlayerObject::preCollision()
{
	unk_0x4e8 = 0.0f;
	unk_0x4ec = 0.0f;
	m_wasOnSlope = m_onSlope;
	m_onSlope = false;
	if (unk_0x3e5)
		unk_0x3e8 = nullptr;
	else
		unk_0x3e5 = true;
}

// @0x208190
void PlayerObject::resetCollisionLog()
{
	unk_0x3b8->removeAllObjects();
	unk_0x3bc->removeAllObjects();
	unk_0x3dc = 0;
	unk_0x3e0 = 0;
}

// @0x2081f0
void PlayerObject::storeCollision(bool top, int id)
{
	CCDictionary* log;
	if (top) {
		if (unk_0x3e0 == id) return;
		unk_0x3e0 = id;
		log = unk_0x3b8;
	} else {
		if (unk_0x3dc == id) return;
		unk_0x3dc = id;
		log = unk_0x3bc;
	}
	log->setObject(unk_0x3b4, id);
}

// @0x208600
void PlayerObject::updateCollideTop(float y, int id)
{
	if (unk_0x4e8 == 0.0f)
		unk_0x4e8 = y;
	else if (m_gravityFlipped)
		unk_0x4e8 = y > unk_0x4e8 ? y : unk_0x4e8;
	else
		unk_0x4e8 = y < unk_0x4e8 ? y : unk_0x4e8;
	if (id)
		storeCollision(true, id);
}

// @0x208570
void PlayerObject::updateCollideBottom(float y, int id)
{
	if (unk_0x4ec == 0.0f)
		unk_0x4ec = y;
	else if (m_gravityFlipped)
		unk_0x4ec = y < unk_0x4ec ? y : unk_0x4ec;
	else
		unk_0x4ec = y > unk_0x4ec ? y : unk_0x4ec;
	if (id)
		storeCollision(false, id);
}

// @0x209080
void PlayerObject::updateCollide(bool bottom, int id)
{
	float halfHeight = getObjectRect().size.height * 0.5f;
	if (bottom)
		updateCollideBottom(getPosition().y - flipMod() * halfHeight, id);
	else
		updateCollideTop(flipMod() * halfHeight + getPosition().y, id);
}

// @0x2082b0
bool PlayerObject::isBoostValid(float yVel)
{
	if (m_gravityFlipped) {
		if (unk_0x4e7 || !unk_0x3f8) return true;
		return yVel > m_yVelocity;
	}
	if (!unk_0x4e7 || !unk_0x3f8) return true;
	return m_yVelocity > yVel;
}

// @0x20bbb0
void PlayerObject::pushDown()
{
	m_yVelocity = 0.0;
	m_onGround = false;
	m_canJump = false;
}

// @0x25bd70 (2.011)
void PlayerObject::addAllParticles()
{
	m_gameLayer->addChild(m_dragEffect, 0);
	m_gameLayer->addChild(m_burstEffect, -1);
	m_gameLayer->addChild(m_burstEffect2, -1);
	m_gameLayer->addChild(m_dragEffect2, -1);
	m_gameLayer->addChild(m_dragEffect3, -1);
	m_gameLayer->addChild(m_shipDragEffect, 3);
	m_gameLayer->addChild(m_landEffect1, 3);
	m_gameLayer->addChild(m_landEffect2, 3);

}

// @0x208000
void PlayerObject::removeAllParticles()
{
	for (unsigned int i = 0; i < unk_0x3fc->count(); i++) {
		CCParticleSystemQuad* particle = static_cast<CCParticleSystemQuad*>(unk_0x3fc->objectAtIndex(i));
		particle->resetSystem();
		particle->stopSystem();
		particle->removeFromParentAndCleanup(false);
	}
}

// @0x208080
void PlayerObject::resetAllParticles()
{
	for (unsigned int i = 0; i < unk_0x3fc->count(); i++) {
		CCParticleSystemQuad* particle = static_cast<CCParticleSystemQuad*>(unk_0x3fc->objectAtIndex(i));
		particle->resetSystem();
		particle->stopSystem();
	}
}

// @0x20a020
ccColor3B PlayerObject::getSecondColor()
{
	return m_iconSpriteSecondary->getColor();
}

// @0x20bbd0
void PlayerObject::specialGroundHit()
{
	m_yVelocity = (double)(-(flipMod() * 5));
	if (!m_rollMode && !isFlying())
		stopRotation(false);
}

// @0x20c880
void PlayerObject::hardFlipGravity()
{
	flipGravity(!m_gravityFlipped, true);
	m_yVelocity = (double)(-flipMod() * 2);
}

// @0x25dde0 (2.011)
float PlayerObject::convertToClosestRotation(float rotation)
{
	if (isFlying() || m_robotMode)
		return rotation;

	float current = (float)((int)getRotation() % 360);
	float next;
	if (rotation > current) {
		while ((next = rotation - 90.0f) > current)
			rotation = next;
	} else if (current > rotation) {
		while (current > (next = rotation + 90.0f))
			rotation = next;
	} else {
		return rotation;
	}
	if (fabsf(current - rotation) > fabsf(current - next))
		return next;
	return rotation;
}

// @0x25df50 (2.011)
void PlayerObject::updateRotation(float dt, float rotation)
{
	float target = rotation * 0.017453292f;
	float current = getRotation() * 0.017453292f;
	float speed = 0.175f * m_timeMod;
	if (m_flyMode)
		speed *= 0.5f;
	else if (!isFlying() && !m_rollMode && m_onGround && !m_onSlope && !m_wasOnSlope)
		speed *= 3.0f;
	float t = speed * dt;
	if (!(t < dt)) t = dt;
	setRotation(Slerp2D(current, target, t) * 57.29578f);
}

// @0x209cd0
void PlayerObject::updateSlopeRotation(float dt)
{
	updateRotation(dt, convertToClosestRotation(unk_0x4d8 * 57.29578f));
}

// @0x209d30
void PlayerObject::updateRotation(float dt)
{
	if (m_isLocked)
		return;

	if (m_onSlope) {
		updateSlopeRotation(dt);
	} else if (isFlying()) {
		updateShipRotation(dt);
	} else if (!isFlying() && !m_rollMode && m_onGround && !m_onSlope && !m_wasOnSlope) {
		updateRotation(dt, convertToClosestRotation(0.0f));
	} else if (m_robotMode && !m_onSlope && !m_wasOnSlope) {
		updateRotation(dt * 0.5f, 0.0f);
	}
}

// @0x25f340 (2.011)
void PlayerObject::boostPlayer(float yVel)
{
	m_yVelocity = yVel;
	m_isJumping = true;
	m_onGround = false;
	m_canJump = false;
	unk_0x45a = true;
	unk_0x4e6 = true;
	if (!isFlying() && !m_rollMode && !m_robotMode) {
		stopRotation(true);
		CCAction* rotate = CCRotateBy::create(m_playerScale == 1.0f ? 0.8666667f : 0.6666667f, (float)(flipMod() * -180));
		rotate->setTag(0);
		runAction(rotate);
	}
	m_lastGroundPos = getPosition();
}

// @0x264ba0 (2.011)
void PlayerObject::copyAttributes(PlayerObject* player)
{
	unk_0x458 = true;
	m_clkTimer = player->getClkTimer();
	m_realPlayerPos = player->getRealPlayerPos();
	setPosition(player->getPosition());
	m_lastP = player->getLastP();
	flipGravity(player->getGravityFlipped(), true);
	toggleFlyMode(player->getFlyMode());
	toggleBirdMode(player->getBirdMode());
	toggleRollMode(player->getRollMode());
	toggleDartMode(player->getDartMode());
	toggleRobotMode(player->getRobotMode());
	updateTimeMod(player->getTimeMod());

	togglePlayerScale(player->getPlayerScale() != 1.0f);
	m_yVelocity = player->getYVelocity();
	unk_0x458 = false;
	m_upKeyDown = player->getUpKeyDown();
	m_upKeyPressed = player->getUpKeyPressed();
}

// @0x210030
void PlayerObject::spawnFromPlayer(PlayerObject* player)
{
	setOpacity(255);
	copyAttributes(player);
	flipGravity(!player->getGravityFlipped(), true);
	m_yVelocity = -player->getYVelocity();
	m_canJump = false;
	m_onGround = false;
	if (m_dartMode)
		placeStreakPoint();
}

// @0x2089f0
void PlayerObject::spawnDualCircle()
{
	if (unk_0x458 || PLAY_LAYER->getIsResetting())
		return;
	if (GameManager::sharedState()->getPerformanceMode())
		return;

	CCCircleWave* wave = CCCircleWave::create(50.0f, 2.0f, 0.25f, true);
	wave->setColor(getGlowColor1());
	wave->setPosition(getPosition());
	m_gameLayer->addChild(wave, 0);
	wave->followObject(this, true);
	wave->setDelegate(PLAY_LAYER);
	PLAY_LAYER->addCircle(wave);
}

// @0x211a70
bool PlayerObject::collidedWithObject(float dt, GameObject* obj)
{
	return collidedWithObject(dt, obj, CCRectZero);
}


// @0x267000 (2.011)
bool PlayerObject::preSlopeCollision(float dt, GameObject* obj)
{
	if (obj->getM_ID() == unk_0x3f4)
		return false;

	CCRect objRect = obj->getObjectRect();
	CCRect playerRect = getObjectRect();
	bool wallLeft = obj->slopeWallLeft();
	bool floorTop = obj->slopeFloorTop();
	bool ret = false;
	float offset = 0.0f;

	// the slope moved further than the player this frame: it can also push from its right side
	bool wallRight = false;
	float objX = obj->getRealPosition().x;
	if (objX - obj->getLastPosition().x > (float)(m_timeMod * m_xVelocity * dt)) {

		wallRight = !wallLeft;
		// TODO: 2.011 calls obj->getUpSlope() here (on both gravity paths, m_gravityFlipped is tested)
		// but the result never changes the control flow; the source expression that used it is unclear
		obj->getUpSlope();
	}

	if (wallLeft && objRect.origin.x > getPosition().x) {
		ret = true;
		CCRect wall = CCRect(objRect.origin.x, offset + objRect.origin.y, 1.0f, objRect.size.height);
		if (playerRect.intersectsRect(wall))
			collidedWithObject(dt, obj, wall);
	} else if (wallRight && !wallLeft && getPosition().x > objRect.getMaxX()) {
		ret = true;
		offset = 1.0f;
		CCRect wall = CCRect(objRect.origin.x + objRect.size.width - 1.0f, objRect.origin.y + 1.0f, 1.0f, objRect.size.height - 2.0f);
		if (playerRect.intersectsRect(wall))
			collidedWithObject(dt, obj, wall);
	}

	CCRect floor;
	bool hit;
	if (floorTop) {
		floor = CCRect(offset + objRect.origin.x, objRect.origin.y + objRect.size.height - 1.0f, objRect.size.width - (offset + offset), 1.0f);
		hit = getPosition().y >= floor.origin.y + floor.size.height;
	} else {
		floor = CCRect(offset + objRect.origin.x, objRect.origin.y, objRect.size.width - (offset + offset), 1.0f);
		hit = floor.origin.y + floor.size.height >= getPosition().y;
	}

	if (hit) {
		if (playerRect.intersectsRect(floor))
			collidedWithObject(dt, obj, floor);
		ret = true;
	} else if (!ret) {
		unk_0x3e5 = false;
		if (!m_onSlope) {
			if (!unk_0x3e8
				|| (!(unk_0x3e8->getUpSlope() && !unk_0x3e8->slopeFloorTop())
					&& !(obj->getUpSlope() && !obj->slopeFloorTop())
					&& unk_0x3e8->getPosition().x > obj->getPosition().x)
				|| (unk_0x3e8->getUpSlope() && !unk_0x3e8->slopeFloorTop()
					&& obj->getPosition().x > unk_0x3e8->getPosition().x))
				unk_0x3e8 = obj;
		}
	}

	if (!objRect.intersectsRect(playerRect))
		ret = true;
	return ret;
}

// @0x267600 (2.011)
void PlayerObject::collidedWithSlope(float dt, GameObject* obj, bool unk)
{
	if (!unk && preSlopeCollision(dt, obj))
		return;

	CCRect playerRect = getObjectRect();
	CCRect objRect = obj->getObjectRect();
	bool dir = obj->getUpSlope();
	bool floorTop = obj->slopeFloorTop();
	if (!m_gravityFlipped)
		dir = !dir;

	// the slope moved further right than the player this frame: its direction is reversed
	bool movedX = false;
	bool origDir = false;
	float movedY;
	if (obj->getRealPosition().x - obj->getLastPosition().x > m_timeMod * m_xVelocity * dt) {
		origDir = dir;
		dir = !dir;
		movedX = true;
	}
	movedY = obj->getRealPosition().y - obj->getLastPosition().y;

	if (m_wasOnSlope && flipMod() * m_slopeYVel > 0.0f && dir && floorTop == unk_0x4e7 && floorTop == m_gravityFlipped)
		return;

	float slopeVel = objRect.size.height / (float)(objRect.size.width / (m_timeMod * m_xVelocity));
	if (m_wasOnSlope && flipMod() * m_slopeYVel > 0.0f && unk_0x4dc > slopeVel)
		return;

	float extra = (float)(m_wasOnSlope ? dir * 4 : dir);

	// the slope moves away from the player (down, or up when flipped)
	float fall = obj->getLastPosition().y - obj->getRealPosition().y;
	bool movingAway = m_gravityFlipped ? 0.0f > fall : fall > 0.0f;
	if (unk || movingAway)
		extra += MIN(dt * 5.0f, fabsf(fall));

	float halfHeight = (float)(playerRect.size.height * 0.5f / cos(unk_0x4d8));
	float edgeY;
	if (m_gravityFlipped)
		edgeY = halfHeight + getPosition().y + extra;
	else
		edgeY = getPosition().y - halfHeight - extra;

	if (m_wasOnSlope) {
		if (m_gravityFlipped ? objRect.origin.y > edgeY : edgeY > objRect.origin.y + objRect.size.height)
			return;
	} else if (!playerRect.intersectsRect(CCRect(objRect.origin.x, 1.0f + objRect.origin.y, objRect.size.width, objRect.size.height - 2.0f))) {
		return;
	}

	CCPoint pos = getPosition();
	float objMinY = objRect.getMinY();
	float objMaxY = objRect.getMaxY();
	float angle = obj->getSlopeAngle();
	float slopeHalfHeight = (float)(playerRect.size.height / cos(obj->getSlopeAngle()) * 0.5);

	bool switched = false;
	float snapDist = 0.0f;
	if (m_wasOnSlope && unk_0x3f4 != obj->getM_ID() && floorTop != unk_0x4e7) {
		switched = true;
		snapDist = 20.0f * m_playerScale;
	}

	float slopeY = obj->slopeYPos(pos.x);
	float targetY;
	bool clampedEdge; // stored in unk_0x4e4
	bool clampedRect; // stored in unk_0x4e5
	if (floorTop) {
		float edge = objMinY - playerRect.size.height * 0.5f + snapDist;
		targetY = slopeY - slopeHalfHeight + snapDist;
		clampedEdge = edge >= targetY;
		if (clampedEdge)
			targetY = edge;
		clampedRect = targetY >= objMaxY;
		if (clampedRect)
			targetY = objMaxY;
	} else {
		float edge = playerRect.size.height * 0.5f + objMaxY - snapDist;
		targetY = slopeY + slopeHalfHeight - snapDist;
		clampedEdge = targetY >= edge;
		if (clampedEdge)
			targetY = edge;
		clampedRect = objMinY >= targetY;
		if (clampedRect)
			targetY = objMinY;
	}

	bool snap;
	bool pushUp = false;
	bool pushDown = false;
	bool airborne = false;
	bool keepAir = false;
	if (floorTop == m_gravityFlipped) {
		bool canSnap = !switched && dir && !m_onSlope && (!m_isJumping || isFlying()) && (!m_flyMode || !m_upKeyDown);
		if ((unk || movingAway) && !dir)
			canSnap = true;
		if (m_gravityFlipped)
			snap = pos.y > targetY || (canSnap && pos.y > targetY - extra && (!m_birdMode || m_yVelocity >= 0.0));
		else
			snap = targetY > pos.y || (canSnap && extra + targetY > pos.y && (!m_birdMode || 0.0 >= m_yVelocity));
		if (m_upKeyDown && isFlying()) {
			pushUp = !dir;
			keepAir = !dir;
		}
	} else {
		if (dir)
			extra = 0.0f;
		else if (isFlying() && m_upKeyDown)
			extra = m_wasOnSlope ? 2.0f : 1.0f;
		bool canSnap = !switched && !(isFlying() && dir) && !m_onSlope;
		if (m_gravityFlipped)
			snap = targetY > pos.y || (canSnap && extra + targetY > pos.y);
		else
			snap = pos.y > targetY || (canSnap && pos.y > targetY - extra);
		keepAir = !m_upKeyDown && (isFlying() || m_rollMode) && dir && m_wasOnSlope;
		pushDown = !m_upKeyDown && isFlying() && dir;
		if (snap && !isFlying() && !m_rollMode) {
			if (isSafeMode(0.1f) || isSafeFlip(0.1f)) {
				setPosition(ccp(getPosition().x, targetY));
				m_yVelocity = m_gravityFlipped ? MAX(2.0, m_yVelocity) : MIN(-2.0, m_yVelocity);
			} else if (m_gravityFlipped ? targetY > 2.0f + pos.y : pos.y - 2.0f > targetY) {
				if (m_isPlayLayer && !PLAY_LAYER->getPlaybackMode())
					PLAY_LAYER->destroyPlayer(this);
				else
					m_tookDamage = true;
				return;
			}
			m_canJump = false;
			m_onGround = false;
			return;
		}
		airborne = true;
	}

	if (snap && (switched || obj->getDamaging() || m_dartMode)) {
		if (m_isPlayLayer && !PLAY_LAYER->getPlaybackMode())
			PLAY_LAYER->destroyPlayer(this);
		else
			m_tookDamage = true;
		return;
	}
	if (m_wasOnSlope) {
		if (targetY == unk_0x4e0)
			return;
		if (movedY != 0.0f) {
			if (clampedEdge && unk_0x4e4)
				return;
			if (clampedRect && unk_0x4e5)
				return;
		}
	}
	if (!snap)
		return;

	unk_0x3ec = obj;
	unk_0x3e8 = obj;
	unk_0x4e7 = floorTop;
	unk_0x4e0 = targetY;
	unk_0x3f0 = slopeHalfHeight - playerRect.size.height * 0.5f;
	unk_0x3f4 = obj->getM_ID();
	unk_0x3f8 = dir;
	unk_0x4e4 = clampedEdge;
	unk_0x4e5 = clampedRect;
	float oldRotation = unk_0x4d8;
	int rotDir = dir ? flipMod() : -flipMod();
	if (movedX)
		rotDir = -rotDir;
	unk_0x4d8 = CC_DEGREES_TO_RADIANS(CC_RADIANS_TO_DEGREES(angle) * rotDir);
	setPosition(ccp(getPosition().x, targetY));
	m_onSlope = true;
	if (!m_wasOnSlope)
		unk_0x3a8 = m_clkTimer;

	if (!keepAir) {
		if (!airborne) {
			hitGround(false);
			updateCollide(true, obj->getM_ID());
			unk_0x3c0 = obj;
			CCPoint lastPos = obj->getLastPosition();
			CCPoint objPos = obj->getRealPosition();
			if (!(objPos.x == lastPos.x && objPos.y == lastPos.y)
				&& (m_gravityFlipped ? lastPos.y > objPos.y : objPos.y > lastPos.y))
				unk_0x3d0 = (objPos.y - lastPos.y) / dt;
		} else {
			m_yVelocity = m_gravityFlipped ? MAX(0.0, m_yVelocity) : MIN(0.0, m_yVelocity);
			m_canJump = false;
			m_onGround = false;
			updateCollide(false, obj->getM_ID());
		}
	}
	if (pushDown && (m_gravityFlipped ? 2.0 > m_yVelocity : m_yVelocity > -2.0))
		m_yVelocity = flipMod() * -2.0f;
	if (pushUp && (m_gravityFlipped ? m_yVelocity > -2.0 : 2.0 > m_yVelocity))
		m_yVelocity = flipMod() * 2.0f;

	unk_0x4dc = slopeVel;
	m_slopeYVel = MIN(0.8f / angle, 1.1f) * (slopeVel * 1.4f);
	if (dir && !origDir)
		m_slopeYVel = -m_slopeYVel;
	m_slopeYVel = flipMod() * m_slopeYVel;
	if (isFlying() || m_rollMode)
		m_slopeYVel *= 0.75f;

	if (!m_rollMode) {
		updateSlopeRotation(dt);
		return;
	}
	if (unk_0x4d8 != oldRotation) {
		float mod = ((float)(1.0 / cos(unk_0x4d8)) - 1.0f) * 0.7f;
		stopRotation(true);
		runBallRotation(mod + 1.0f);
	}
}

// @0x2689c0 (2.011)
void PlayerObject::postCollision(float dt)
{
	if (m_onSlope != m_wasOnSlope && !m_onSlope) {
		bool boost = (0.0f > m_slopeYVel && m_yVelocity > m_slopeYVel && unk_0x4e7)
			|| (m_slopeYVel > 0.0f && m_slopeYVel > m_yVelocity && !unk_0x4e7);
		if ((!m_isJumping || isFlying() || m_rollMode) && boost) {
			float yVel = getModifiedSlopeYVel();
			if (isBoostValid(yVel))
				boostPlayer(yVel);
		} else if ((m_gravityFlipped ? m_slopeYVel > 0.0f : 0.0f > m_slopeYVel)
			&& !m_isJumping && !m_upKeyDown && !m_upKeyPressed && m_gravityFlipped == unk_0x4e7) {
			m_onGround = false;
			m_yVelocity = flipMod() * -unk_0x4dc;
			m_canJump = false;
			runRotateAction(false);
		}
		unk_0x4dc = 0.0f;
		m_slopeYVel = 0.0f;
		unk_0x4d8 = 0.0f;
		unk_0x3ec = nullptr;
	}

	if (unk_0x4e8 != 0.0f && unk_0x4ec != 0.0f) {
		CCRect rect = getObjectRect();
		float diff = fabsf(unk_0x4e8 - unk_0x4ec);
		float y = getPosition().y;
		if (diff != 0.0f) {
			bool skip;
			if (!m_gravityFlipped)
				skip = y > unk_0x4e8 && m_lastPosition.y > unk_0x4e8;
			else
				skip = unk_0x4ec > y && unk_0x4ec > m_lastPosition.y;
			if (!skip && rect.size.height * 0.8f > diff) {
				if (!m_isPlayLayer || !PLAY_LAYER->getPlaybackMode())
					setPosition(m_lastPosition);
				if (m_isPlayLayer && !PLAY_LAYER->getPlaybackMode())
					PLAY_LAYER->destroyPlayer(this);
				else
					m_tookDamage = true;
			}
		}
	}

	if (unk_0x3b8->count() && unk_0x3bc->count()) {
		CCArray* keys = unk_0x3b8->allKeys();
		for (unsigned int i = 0; i < keys->count(); i++) {
			if (unk_0x3bc->objectForKey(static_cast<CCInteger*>(keys->objectAtIndex(i))->getValue())) {
				setPosition(m_lastPosition);
				if (m_isPlayLayer && !PLAY_LAYER->getPlaybackMode())
					PLAY_LAYER->destroyPlayer(this);
				else
					m_tookDamage = true;
				return;
			}
		}
	}

	// the object the player stands on moved away (down, or up when flipped): stick to it
	bool groundMoved = false;
	if (m_lastGroundObject && !unk_0x3c0) {
		CCPoint lastPos = m_lastGroundObject->getLastPosition();
		CCPoint pos = m_lastGroundObject->getRealPosition();
		if (!(pos.x == lastPos.x && pos.y == lastPos.y))
			groundMoved = m_gravityFlipped ? pos.y > lastPos.y : lastPos.y > pos.y;
	}
	if (!unk_0x3bc->count() || groundMoved) {
		GameObject* ground = m_lastGroundObject;
		m_didStick = false;
		m_lastGroundObject = nullptr;
		if (ground && groundMoved) {
			float offset = dt * 5.0f;
			CCRect groundRect = ground->getObjectRect();
			CCRect playerRect = getObjectRect();
			CCRect rect = groundRect;
			rect.size.height += offset;
			bool close;
			if (!m_gravityFlipped) {
				close = offset > playerRect.getMinY() - groundRect.getMaxY();
			} else {
				close = offset > groundRect.getMinY() - playerRect.getMaxY();
				rect.origin.y -= offset;
			}
			bool hit = playerRect.intersectsRect(rect);
			if (!hit && unk_0x3c4) {
				ground = unk_0x3c4;
				hit = true;
			}
			if (close && hit) {
				m_didStick = true;
				collidedWithObject(0.0f, ground);
			}
		}
	}

	// same for the slope (unk_0x3c0) the player is on
	bool slopeMoved = false;
	if (unk_0x3c0) {
		CCPoint lastPos = unk_0x3c0->getLastPosition();
		CCPoint pos = unk_0x3c0->getRealPosition();
		if (!(pos.x == lastPos.x && pos.y == lastPos.y))
			slopeMoved = m_gravityFlipped ? pos.y > lastPos.y : lastPos.y > pos.y;
	}
	if (!unk_0x3bc->count() || slopeMoved) {
		GameObject* slope = unk_0x3c0;
		m_didStick = false;
		unk_0x3c0 = nullptr;
		if (slopeMoved) {
			m_didStick = true;
			collidedWithSlope(0.0f, slope, true);
		}
	}

	float pushY = unk_0x3d4;
	if (pushY != 0.0f && fabsf(pushY - unk_0x3d0) > 1.0f) {
		if (m_gravityFlipped ? -5.0f > pushY : pushY > 5.0f) {
			if (pushY > 20.0f)
				pushY = 20.0f;
			else if (-20.0f > pushY)
				pushY = -20.0f;
			unk_0x3d4 = pushY;
			if (m_gravityFlipped ? m_yVelocity >= pushY : pushY >= m_yVelocity)
				boostPlayer(pushY);
			unk_0x3c0 = nullptr;
			m_lastGroundObject = nullptr;
		}
	}
	unk_0x3c4 = nullptr;
	unk_0x3d4 = unk_0x3d0;
	unk_0x3d0 = 0.0f;
}

// @0x25afa0 (2.011)
void PlayerObject::animationFinished(const char* name)
{
	if (std::string("jump_start") == name) {
		m_robotSprite->runAnimation("jump_loop");
		return;
	}
	if (std::string("fall_start") == name)
		m_robotSprite->runAnimation("fall_loop");
}

// @0x25c9d0 (2.011)
void PlayerObject::playerTeleported()
{
	m_onGround = false;
	m_lastGroundPos = CCPointZero;
}

// @0x25f320 (2.011)
void PlayerObject::pushPlayer(float value)
{
	m_yVelocity += value;
}

// @0x25ee70 (2.011)
void PlayerObject::updatePlayerRobotFrame(int frame)
{
	m_robotSprite->updateFrame(frame < 1 ? 1 : (frame > 6 ? 6 : frame));
}

// @0x262240 (2.011)
void PlayerObject::updateRobotAnimationSpeed()
{
	float speed;
	if (m_timeMod == 0.9f)
		speed = 1.0f;
	else if (m_timeMod == 0.7f)
		speed = 0.9f;
	else if (m_timeMod == 1.1f)
		speed = 1.15f;
	else if (m_timeMod == 1.3f)
		speed = 1.3f;
	else
		speed = 1.0f;
	m_robotSprite->getAnimManager()->updateAnimationSpeed(speed / (m_playerScale < 1.0f ? 0.85f : 1.0f));
}

// @0x25c150 (2.011)
bool PlayerObject::testForMoving(float dt, GameObject* obj)
{
	CCPoint lastPos = obj->getLastPosition();
	CCPoint pos = obj->getRealPosition();
	if (pos.x == lastPos.x && pos.y == lastPos.y)
		return false;
	if (m_gravityFlipped ? !(pos.y > lastPos.y) : !(lastPos.y > pos.y))
		return false;
	float offset = dt * 5;
	CCRect rect = obj->getObjectRect();
	rect.size.height += offset;
	if (m_gravityFlipped)
		rect.origin.y -= offset;
	if (!getObjectRect().intersectsRect(rect))
		return false;
	unk_0x3c4 = obj;
	return true;
}

// @0x2643d0 (2.011)
void PlayerObject::toggleRobotMode(bool enable)
{
	if (m_robotMode == enable)
		return;

	m_robotMode = enable;
	unk_0x454 = (float)m_clkTimer;
	if (enable) {
		switchedToMode(unkKey745);
		unk_0x480 = 1.5f;
		stopRotation(false);
		setRotation(0.0f);
		int robot = GameManager::sharedState()->getPlayerRobot();
		std::string frame = CCString::createWithFormat("robot_%02d_01_001.png", robot < 1 ? 1 : (robot > 6 ? 6 : robot))->getCString();
		m_iconSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(frame.c_str()));
		m_robotSprite->setVisible(true);
		m_robotSprite->runAnimation("run");
		m_iconSprite->setVisible(false);
		spawnPortalCircle(ccc3(255, 50, 50), 50.0f);
		m_dragEffect->setPosVar(CCPoint(15, 0));
		updatePlayerScale();
	} else {
		m_robotSprite->setVisible(false);
		m_iconSprite->setVisible(true);
		m_robotSprite->getAnimManager()->stopAnimations();
		updatePlayerFrame(m_playerScale == 1.0f ? GameManager::sharedState()->getPlayerFrame() : 0);
	}
	updatePlayerGlow();
	stopRotation(true);
}
