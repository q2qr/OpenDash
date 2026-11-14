#include "PlayerObject.h"
#include "GameManager.h"
#include "PlayLayer.h"
#include "CheckpointObject.h"
#include "CCCircleWave.h"
#include "GhostTrailEffect.h"
#include <sys/timeb.h>
#include <math.h>
USING_NS_CC;

// local helper @0x1bea30 (no symbol; sits right after PlayerObject::setRotation)
static float getTime()
{
	timeb t;
	ftime(&t);
	return (float)((int)(t.time & 0xfffff) * 1000 + t.millitm) / 1000.0f;
}

// @0x1bf600 (global symbol in this TU)
float SquareDistance(float x1, float y1, float x2, float y2)
{
	return (x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1);
}

// Slerp2D(float, float, float) @0x193f90 is a global function from another TU
// (right after CCAlertCircle::create). TODO(Slerp2D): move to its own TU once that file is decompiled.
static float Slerp2D(float a, float b, float t)
{
	float ca = (float)cos(a * 0.5f);
	float sa = (float)sin(a * 0.5f);
	float cb = (float)cos(b * 0.5f);
	float sb = (float)sin(b * 0.5f);
	float dot = ca * cb + sa * sb;
	if (0.0f > dot) {
		dot = -dot;
		sb = -sb;
		cb = -cb;
	}
	float s0 = 1.0f - t;
	float s1 = t;
	if (1.0f - dot > 0.0001f) {
		float om = (float)acos(dot);
		float so = sinf(om);
		s0 = sinf((1.0f - t) * om) / so;
		s1 = sinf(t * om) / so;
	}
	return (float)(atan2(s0 * sa + sb * s1, s0 * ca + cb * s1) * 2.0);
}

// @0x1bf070
PlayerObject::PlayerObject()
{
	unk_0x2bc = 0;
	m_ghostType = GhostType::Disabled;
	m_ghostTrail = nullptr;
	m_iconSprite = nullptr;
	m_iconSpriteSecondary = nullptr;
	m_iconGlow = nullptr;
	m_vehicleSprite = nullptr;
	m_vehicleSpriteSecondary = nullptr;
	m_vehicleSpriteThird = nullptr;
	m_vehicleGlow = nullptr;
	unk_0x2e4 = nullptr;
	m_playerStreak = nullptr;
	m_xVelocity = 0.0;
	unk_0x304 = 0.0f;
	m_jumpAccel = 0.0;
	unk_0x308 = false;
	m_gravity = 0.0;
	m_canJump = false;
	m_isHolding = false;
	unk_0x30b = false;
	unk_0x30c = false;
	m_isPlayLayer = false;
	unk_0x30e = false;
	unk_0x30f = false;
	m_dragEffectActive = false;
	m_dragEffect3Active = false;
	unk_0x312 = false;
	unk_0x314 = 0.0f;
	unk_0x318 = 0.0f;
	m_lastJumpTime = 0.0f;
	m_lastFlipTime = 0.0f;
	m_snapObject = nullptr;
	m_yVelocity = 0.0;
	m_pendingCheckpoint = nullptr;
	unk_0x32c = 0.0;
	unk_0x344 = 0;
	unk_0x334 = 0.0;
	m_dragEffect = nullptr;
	m_dragEffect2 = nullptr;
	m_dragEffect3 = nullptr;
	m_shipDragEffect = nullptr;
	m_burstEffect = nullptr;
	unk_0x364 = false;
	m_landEffect1 = nullptr;
	m_landEffect2 = nullptr;
	m_landEffectAngle = 0.0f;
	m_landEffectGravityY = 0.0f;
	m_flyMode = false;
	m_birdMode = false;
	m_rollMode = false;
	m_gravityFlipped = false;
	m_isDead = false;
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
}

// @0x1bef90
PlayerObject::~PlayerObject()
{
}

// @0x1c4430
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

// @0x1c3670
bool PlayerObject::init(int player, int ship, CCLayer* layer)
{
	if (player <= 0) player = 1;
	else player = MIN(player, 38);
	if (ship <= 0) ship = 1;
	else ship = MIN(ship, 14);

	std::string iconFrame = CCString::createWithFormat("player_%02d_001.png", player)->getCString();
	std::string iconFrame2 = CCString::createWithFormat("player_%02d_2_001.png", player)->getCString();

	if (!GameObject::init(iconFrame.c_str()))
		return false;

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

	m_isJumping = false;
	m_yVelocity = 0.0;
	m_canJump = false;
	m_onGround = false;
	m_isDead = false;
	m_playerScale = 1.0f;
	updateTimeMod(0.9f);
	m_pendingCheckpoint = nullptr;

	m_dragEffect = CCParticleSystemQuad::create("dragEffect.plist");
	m_dragEffect->setPositionType(kCCPositionTypeFree);
	m_gameLayer->addChild(m_dragEffect, -1);
	m_dragEffect->stopSystem();
	m_dragEffectActive = false;

	m_burstEffect = CCParticleSystemQuad::create("burstEffect.plist");
	m_burstEffect->setPositionType(kCCPositionTypeFree);
	m_gameLayer->addChild(m_burstEffect, -1);
	m_burstEffect->stopSystem();

	m_dragEffect2 = CCParticleSystemQuad::create("dragEffect.plist");
	m_dragEffect2->setPositionType(kCCPositionTypeFree);
	m_gameLayer->addChild(m_dragEffect2, -1);
	m_dragEffect2->stopSystem();
	unk_0x304 = m_dragEffect2->getLife();
	m_dragEffect2->setPosVar(ccp(0.0f, 2.0f));

	m_dragEffect3 = CCParticleSystemQuad::create("dragEffect.plist");
	m_dragEffect3->setPositionType(kCCPositionTypeFree);
	m_gameLayer->addChild(m_dragEffect3, -1);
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
	m_gameLayer->addChild(m_shipDragEffect, 1);
	m_shipDragEffect->stopSystem();

	m_landEffect1 = CCParticleSystemQuad::create("landEffect.plist");
	m_landEffect1->setPositionType(kCCPositionTypeGrouped);
	m_gameLayer->addChild(m_landEffect1, 1);
	m_landEffect1->stopSystem();
	m_landEffectAngle = m_landEffect1->getAngle();
	m_landEffectGravityY = m_landEffect1->getGravity().y;

	m_landEffect2 = CCParticleSystemQuad::create("landEffect.plist");
	m_landEffect2->setPositionType(kCCPositionTypeGrouped);
	m_gameLayer->addChild(m_landEffect2, 1);
	m_landEffect2->stopSystem();

	setupStreak();

	ccBlendFunc additive = { GL_SRC_ALPHA, GL_ONE };

	unk_0x2e4 = CCSprite::createWithSpriteFrameName(iconFrame.c_str());
	unk_0x2e4->setTextureRect(CCRectZero);
	unk_0x2e4->setBlendFunc(additive);
	if (!m_isPlayLayer)
		m_gameLayer->addChild(unk_0x2e4);
	else
		PLAY_LAYER->getBatchNodeAdd()->addChild(unk_0x2e4, 20);

	m_iconGlow = CCSprite::createWithSpriteFrameName(CCString::createWithFormat("player_%02d_glow_001.png", player)->getCString());
	m_iconGlow->setVisible(false);
	m_iconGlow->setBlendFunc(additive);
	unk_0x2e4->addChild(m_iconGlow, 2);

	m_vehicleGlow = CCSprite::createWithSpriteFrameName(CCString::createWithFormat("ship_%02d_glow_001.png", ship)->getCString());
	unk_0x2e4->addChild(m_vehicleGlow, -3);
	m_vehicleGlow->setVisible(false);
	m_vehicleGlow->setBlendFunc(additive);

	updatePlayerGlow();

	return true;
}

// @0x1c6320
void PlayerObject::update(float dt)
{
	if (m_isDead)
		return;

	m_lastPosition = getPosition();

	if (!m_isLocked) {
		float jumpDt = dt * 0.9f;
		updateJump(jumpDt);
		setPosition(getPosition() + ccp((float)(dt * m_xVelocity * m_timeMod), (float)(jumpDt * m_yVelocity)));
	}

	if (isFlying()) {
		if (m_flyMode) {
			if (m_isHolding && !levelFlipping()) {
				if (!m_dragEffect3Active)
					m_dragEffect3->resumeSystem();
				m_dragEffect3Active = true;
			} else {
				if (m_dragEffect3Active)
					m_dragEffect3->stopSystem();
				m_dragEffect3Active = false;
			}
		}
		if (m_onGround && m_yVelocity > -1.0)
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

	if (isFlying()) {
		unk_0x344++;
		if (unk_0x344 > 19) {
			unk_0x344 = 0;
			tryPlaceCheckpoint();
		}
	}

	if (unk_0x314 != 0.0f && getTime() - unk_0x318 > 0.1f)
		unk_0x314 = 0.0f;
}

// @0x1c26e0
void PlayerObject::updateJump(float dt)
{
	float gravity = (m_rollMode || isFlying()) ? 0.9581990242004395f : (float)m_gravity;
	float scale = m_playerScale == 1.0f ? 1.0f : 0.8f;

	if (isFlying()) {
		scale = m_playerScale == 1.0f ? 1.0f : 0.85f;
		float delta;
		if (m_flyMode) {
			float upMod = -1.0f;
			if (!m_isHolding)
				upMod = playerIsFalling() ? 0.8f : 1.2f;
			float holdMod = (m_isHolding && playerIsFalling()) ? 0.5f : 0.4f;
			delta = flipMod() * (gravity * dt) * upMod * holdMod;
		} else {
			if (unk_0x30e && m_isHolding) {
				unk_0x30e = false;
				float flap = m_playerScale == 1.0f ? 7.0f : 8.0f;
				m_yVelocity = (double)(flipMod() * flap * scale);
				playBurstEffect();
			}
			float fallMod = playerIsFalling() ? 0.8f : 1.2f;
			delta = flipMod() * (gravity * dt) * fallMod * 0.5f;
		}
		m_yVelocity -= (double)(delta / scale);
		if (!m_gravityFlipped)
			m_yVelocity = MIN((double)(8.0f / scale), MAX((double)(-6.4f / scale), m_yVelocity));
		else
			m_yVelocity = MIN((double)(6.4f / scale), MAX((double)(-8.0f / scale), m_yVelocity));
		if (m_isHolding)
			m_onGround = false;
		return;
	}

	float rollMod = m_rollMode ? 0.6f : 1.0f;

	if (m_isHolding && m_canJump) {
		m_isJumping = true;
		m_onGround = false;
		m_canJump = false;
		unk_0x30e = false;
		m_yVelocity = (double)flipMod() * m_jumpAccel * (double)scale;
		unk_0x30c = true;
		m_lastJumpTime = getTime();
		incrementJumps();
		if (m_rollMode) {
			flipGravity(!m_gravityFlipped, true);
			unk_0x312 = false;
			m_yVelocity *= 0.6f; // the binary's double constant is (double)0.6f = 0.6000000238418579
			m_isHolding = false;
		} else {
			runRotateAction();
		}
		return;
	}

	if (m_isJumping) {
		m_yVelocity -= (double)(flipMod() * (gravity * dt) * rollMod);
		if (playerIsFalling()) {
			m_isJumping = false;
			unk_0x30b = true;
			m_onGround = false;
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
		if (!m_rollMode && !getActionByTag(0))
			runRotateAction();
		bool falling = !m_gravityFlipped ? (-4.0 > m_yVelocity) : (m_yVelocity > 4.0);
		if (falling)
			m_onGround = false;
	}
}

// @0x1c2d20
void PlayerObject::pushButton(PlayerButton button)
{
	if (m_isLocked || button != PlayerButton::Jump)
		return;

	if (m_isPlayLayer)
		PLAY_LAYER->recordAction(true);

	m_isHolding = true;
	unk_0x30e = true;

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
		if (!m_isHolding)
			return;
	}

	if (m_canJump)
		updateJump(0.0f);
}

// @0x1bfc40
void PlayerObject::releaseButton(PlayerButton button)
{
	if (button == PlayerButton::Jump) {
		if (m_isPlayLayer)
			PLAY_LAYER->recordAction(false);
		m_isHolding = false;
		unk_0x30e = false;
	}
}

// @0x1c0940
bool PlayerObject::playerIsFalling()
{
	double g2 = m_gravity + m_gravity;
	if (m_gravityFlipped)
		return m_yVelocity > g2;
	return g2 > m_yVelocity;
}

// @0x1c0980
bool PlayerObject::isFlying()
{
	return m_flyMode || m_birdMode;
}

// @0x1bfcc0
int PlayerObject::flipMod()
{
	return m_gravityFlipped ? -1 : 1;
}

// @0x1c0ac0
bool PlayerObject::levelFlipping()
{
	return m_isPlayLayer && PLAY_LAYER->isFlipping();
}

// @0x1c6680
void PlayerObject::logValues()
{
}

// @0x1c5440
void PlayerObject::touchedObject(GameObject* obj)
{
}

// @0x1c6750
void PlayerObject::speedUp()
{
	m_xVelocity += 0.005f;
	logValues();
}

// @0x1c6710
void PlayerObject::speedDown()
{
	m_xVelocity -= 0.005f;
	logValues();
}

// @0x1c67d0
void PlayerObject::gravityUp()
{
	m_gravity += 0.001f;
	logValues();
}

// @0x1c6790
void PlayerObject::gravityDown()
{
	m_gravity -= 0.001f;
	logValues();
}

// @0x1c66d0
void PlayerObject::yStartUp()
{
	m_jumpAccel += 0.01f;
	logValues();
}

// @0x1c6690
void PlayerObject::yStartDown()
{
	m_jumpAccel -= 0.01f;
	logValues();
}

// @0x1c34b0
void PlayerObject::updateTimeMod(float timeMod)
{
	if (!unk_0x308 && timeMod != m_timeMod)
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

	if (m_rollMode)
		runRotateAction();
}

// @0x1c51e0
void PlayerObject::hitGround(bool arg)
{
	m_yVelocity = 0.0;

	if (!m_onGround && !arg && !levelFlipping()) {
		CCParticleSystemQuad* land = unk_0x364 ? m_landEffect1 : m_landEffect2;
		unk_0x364 = !unk_0x364;
		land->setAngle(m_landEffectAngle * flipMod());
		land->setGravity(ccp(m_landEffect1->getGravity().x, m_landEffectGravityY * flipMod()));
		land->setPosition(getPosition() + ccp(0.0f, (flipMod() * -15) * m_playerScale));
		land->resetSystem();
	}

	m_onGround = true;
	m_canJump = true;
	unk_0x312 = true;

	if (!m_rollMode && getActionByTag(0))
		stopRotation();
	if (m_rollMode && !getActionByTag(0))
		runRotateAction();

	m_lastGroundPos = getPosition();

	if (!isFlying()) {
		deactivateStreak();
		tryPlaceCheckpoint();
	}

	unk_0x30c = false;
}

// @0x1c5970
void PlayerObject::collidedWithObject(float dt, GameObject* obj)
{
	CCRect playerRect = getObjectRect();
	CCRect objRect = obj->getObjectRect();

	double offset = flipMod() * (isFlying() ? 6.0f : 10.0f);
	float height = playerRect.size.height;

	double bottom = (getPosition().y - flipMod() * (height * 0.5f)) + offset;
	double lastBottom = (m_lastPosition.y - flipMod() * (height * 0.5f)) + offset;
	double top = (getPosition().y - (-flipMod()) * (height * 0.5f)) - offset;
	double lastTop = (m_lastPosition.y - (-flipMod()) * (height * 0.5f)) - offset;

	double objTop = objRect.getMaxY();
	double objBottom = objRect.getMinY();

	bool notOnTop;
	bool checkBottom = false;

	if (!m_gravityFlipped || isFlying()) {
		double cur = bottom;
		double last = lastBottom;
		if (m_gravityFlipped) {
			cur = top;
			last = lastTop;
		}
		if (cur >= objTop || last >= objTop) {
			if (m_gravityFlipped && m_birdMode && obj->getType() == unk22) {
				if (getObjectRect(0.3f, 0.3f).intersectsRect(objRect)) {
					obj->destroyObject();
				}
			} else if (0.0 > m_yVelocity) {
				unk_0x32c = getPosition().x - obj->getPosition().x;
				setPosition(ccp(getPosition().x, (float)(height * 0.5f + objTop)));
				checkSnapJumpToObject(obj);
				hitGround(m_gravityFlipped ? isFlying() : false);
				touchedObject(obj);
			}
			notOnTop = false;
		} else {
			notOnTop = true;
		}
		checkBottom = objBottom >= cur || objBottom >= last;
	} else {
		notOnTop = true;
	}

	if (m_gravityFlipped || isFlying()) {
		if (!notOnTop)
			return;
		double cur = m_gravityFlipped ? bottom : top;
		double last = m_gravityFlipped ? lastBottom : lastTop;
		if (objBottom >= cur || objBottom >= last) {
			if (!m_gravityFlipped && m_birdMode && obj->getType() == unk22) {
				if (getObjectRect(0.3f, 0.3f).intersectsRect(objRect)) {
					obj->destroyObject();
				}
			} else if (m_yVelocity > 0.0) {
				setPosition(ccp(getPosition().x, (float)(objBottom - height * 0.5f)));
				checkSnapJumpToObject(obj);
				hitGround(m_gravityFlipped ? false : isFlying());
				touchedObject(obj);
			}
			return;
		}
		checkBottom = cur >= objTop || last >= objTop;
	}

	if (!notOnTop)
		return;

	if (getObjectRect(0.3f, 0.3f).intersectsRect(objRect)) {
		if (checkBottom && isSafeFlip()) {
			if (!m_gravityFlipped)
				setPosition(ccp(getPosition().x, (float)(objBottom - height * 0.5f)));
			else
				setPosition(ccp(getPosition().x, (float)(height * 0.5f + objTop)));
			hitGround(true);
			m_onGround = false;
		} else if (obj->getType() == unk22) {
			obj->destroyObject();
		} else if (!PLAY_LAYER->getPlaybackMode()) {
			PLAY_LAYER->destroyPlayer();
		}
	}
}

// @0x1c1e30
bool PlayerObject::isSafeFlip()
{
	float t = getTime();
	if (m_lastFlipTime == 0.0f)
		return false;
	if (!(0.1f > t - m_lastFlipTime))
		return false;
	return m_yVelocity >= -15.0;
}

// @0x1c0110
void PlayerObject::checkSnapJumpToObject(GameObject* obj)
{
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
			float targetX = (float)(obj->getPosition().x + unk_0x334);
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
	unk_0x334 = getPosition().x - obj->getPosition().x;
}

// @0x1c22c0
void PlayerObject::ringJump()
{
	if (!m_touchedRing || !unk_0x30e || !m_isHolding)
		return;

	m_isJumping = true;
	m_onGround = false;
	m_canJump = false;
	unk_0x30e = false;

	float scale = m_playerScale == 1.0f ? 1.0f : 0.8f;
	float jump = (float)m_jumpAccel;
	int type = m_touchedRing->getType();
	if (type == unk14) {
		jump *= 0.8f;
	} else if (type == unk13) {
		if (m_flyMode)
			jump *= 0.37f;
		else if (m_birdMode)
			jump *= 0.42f;
		else if (m_rollMode)
			jump *= 0.77f;
		else
			jump *= 0.72f;
	}
	m_yVelocity = (double)(flipMod() * jump * scale);

	if (m_rollMode)
		runBallRotation2();
	else
		runRotateAction();

	if (!unk_0x308) {
		ccColor3B color = ccc3(255, 200, 0);
		if (type == unk14)
			color = ccc3(0, 255, 255);
		else if (type == unk13)
			color = ccc3(255, 0, 255);
		CCCircleWave* wave = CCCircleWave::create(30.0f, 5.0f, 0.3f, true);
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
		m_isHolding = false;
		m_yVelocity *= 0.7f;
	}

	if (type == unk14) {
		flipGravity(!m_gravityFlipped, true);
		PLAY_LAYER->playGravityEffect(m_gravityFlipped);
	}

	m_touchedRing->triggerActivated();
	m_touchedRing->powerOffObject();
	m_touchedRing = nullptr;
	incrementJumps();
}

// @0x1c1a00
void PlayerObject::propellPlayer(float power)
{
	m_isJumping = true;
	m_onGround = false;
	m_canJump = false;
	unk_0x30c = true;

	float scale = m_playerScale == 1.0f ? 1.0f : 0.8f;
	m_yVelocity = (double)(power * 16.0f * flipMod() * scale);
	if (m_rollMode)
		m_yVelocity *= 0.6f;

	runRotateAction();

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

	activateStreak();
	m_lastGroundPos = getPosition();
}

// @0x1c1f50
void PlayerObject::flipGravity(bool flip, bool noEffect)
{
	if (m_gravityFlipped == flip)
		return;

	m_gravityFlipped = flip;
	m_lastFlipTime = getTime();
	m_yVelocity *= 0.5;

	m_dragEffect->setAngle(m_dragEffect->getAngle() + 180.0f);
	m_dragEffect->setGravity(ccp(m_dragEffect->getGravity().x, -m_dragEffect->getGravity().y));
	m_burstEffect->setAngle(m_burstEffect->getAngle() + 180.0f);
	m_burstEffect->setGravity(ccp(m_burstEffect->getGravity().x, -m_burstEffect->getGravity().y));

	if (!unk_0x308 && !noEffect)
		spawnPortalCircle(flip ? ccc3(255, 200, 0) : ccc3(0, 150, 255), 45.0f);

	updatePlayerScale();

	m_shipDragEffect->setAngle(m_shipDragEffect->getAngle() + 180.0f);
	m_shipDragEffect->setGravity(ccp(m_shipDragEffect->getGravity().x, -m_shipDragEffect->getGravity().y));

	if (!m_rollMode)
		activateStreak();

	m_lastGroundPos = m_portalP;
	m_canJump = false;

	if (m_rollMode) {
		stopRotation();
		runBallRotation2();
	}
}

// @0x1bf740
void PlayerObject::updateShipRotation(float dt)
{
	CCPoint pos = getPosition();
	float dy = -(pos.y - m_lastP.y);
	float dx = pos.x - m_lastP.x;

	if (SquareDistance(0.0f, 0.0f, dx, dy) >= 1.2f) {
		float angle = (float)atan2(dy, dx);
		float current = getRotation() * 0.017453292f;
		float t = 0.15f;
		if (m_birdMode) {
			angle = MAX(angle * -0.4f, -0.08f);
			t = 0.07f;
		}
		setRotation(Slerp2D(current, angle, MIN(t * dt, 1.0f)) * 57.29578f);
	}
}

// @0x1c44e0
void PlayerObject::saveToCheckpoint(CheckpointObject* check)
{
	if (PLAY_LAYER->isFlipping())
		check->setPlayerPos(PLAY_LAYER->getRealPlayerPos());
	else
		check->setPlayerPos(getPosition());

	check->setPlayerYVel((float)m_yVelocity);
	check->setFlipGravity(m_gravityFlipped);
	check->setFlyMode(m_flyMode);
	check->setRollMode(m_rollMode);
	check->setBirdMode(m_birdMode);
	check->setCanJump(m_canJump);
	check->setGhostType((int)m_ghostType);
	check->setIsScaled(m_playerScale != 1.0f);
	check->setTimeMod(m_timeMod);

	if ((isFlying() || m_rollMode) && PLAY_LAYER->getCameraPortal())
		check->setPortalObject(PLAY_LAYER->getCameraPortal());
}

// @0x1c46d0
void PlayerObject::loadFromCheckpoint(CheckpointObject* check)
{
	unk_0x308 = true;

	setPosition(check->getPlayerPos());
	m_yVelocity = check->getPlayerYVel();
	flipGravity(check->getFlipGravity(), false);
	m_canJump = check->getCanJump();
	toggleGhostEffect((GhostType)check->getGhostType());
	togglePlayerScale(check->getIsScaled());
	updateTimeMod(check->getTimeMod());

	if (check->getFlyMode())
		PLAY_LAYER->switchToFlyMode(check->getPortalObject(), true, false);
	else if (check->getRollMode())
		PLAY_LAYER->switchToRollMode(check->getPortalObject(), true);
	else if (check->getBirdMode())
		PLAY_LAYER->switchToFlyMode(check->getPortalObject(), true, true);

	resetStreak();
	unk_0x308 = false;
}

// @0x1c4f70
void PlayerObject::tryPlaceCheckpoint()
{
	if (!PLAY_LAYER || !PLAY_LAYER->getPracticeMode())
		return;
	if (!GameManager::sharedState()->getAutoCheckpoints())
		return;

	if (isFlying()) {
		if (!m_pendingCheckpoint) {
			CheckpointObject* last = PLAY_LAYER->getLastCheckpoint();
			if (!last || getPosition().x - last->getObject()->getStartPos().x > 600.0f) {
				m_pendingCheckpoint = PLAY_LAYER->createCheckpoint();
				m_pendingCheckpoint->retain();
			}
			if (!m_pendingCheckpoint)
				return;
		}
		if (getPosition().x - m_pendingCheckpoint->getObject()->getStartPos().x > 600.0f) {
			PLAY_LAYER->storeCheckpoint(m_pendingCheckpoint);
			removePendingCheckpoint();
		}
	} else {
		if (!unk_0x30c)
			return;
		unk_0x30c = false;
		CheckpointObject* last = PLAY_LAYER->getLastCheckpoint();
		if (last && !(getPosition().x - last->getObject()->getStartPos().x > 600.0f))
			return;
		unk_0x314 = 1.0f;
		unk_0x318 = getTime();
		PLAY_LAYER->markCheckpoint();
	}
}

// @0x1c48b0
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

// @0x1c56e0
void PlayerObject::resetObject()
{
	unk_0x308 = true;

	deactivateStreak();
	removePendingCheckpoint();
	unk_0x314 = 0.0f;
	m_lastGroundPos = CCPointZero;
	m_portalObject = nullptr;
	m_snapObject = nullptr;
	m_isLocked = false;
	unk_0x30c = false;

	setPosition(PLAY_LAYER->getStartPos());
	m_yVelocity = 0.0;

	flipGravity(false, false);
	toggleFlyMode(false);
	toggleRollMode(false);
	toggleBirdMode(false);
	togglePlayerScale(false);
	stopRotation();
	setRotation(0.0f);
	m_isDead = false;
	stopActionByTag(3);
	setOpacity(255);
	toggleGhostEffect(GhostType::Disabled);
	updateTimeMod(0.9f);

	if (PLAY_LAYER && !PLAY_LAYER->getCleanReset()) {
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

	unk_0x308 = false;
}

// @0x1c5450
void PlayerObject::playerDestroyed()
{
	if (unk_0x314 != 0.0f) {
		PLAY_LAYER->removeLastCheckpoint();
		unk_0x314 = 0.0f;
	}

	getTime(); // result unused in the binary

	m_isDead = true;
	stopRotation();
	deactivateParticle();
	touchedObject(nullptr);
	m_dragEffect2->stopSystem();
	m_dragEffect3->stopSystem();
	m_shipDragEffect->stopSystem();
	toggleGhostEffect(GhostType::Disabled);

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

// @0x1c1940
void PlayerObject::lockPlayer()
{
	m_isLocked = true;
	stopActionByTag(0);
	stopActionByTag(1);
	releaseButton(PlayerButton::Jump);
	deactivateParticle();
	m_onGround = false;
}

// @0x1c19b0
void PlayerObject::activateStreak()
{
	if (!levelFlipping())
		m_playerStreak->resumeStroke();
}

// @0x1c1cc0
void PlayerObject::deactivateStreak()
{
	m_playerStreak->stopStroke();
}

// @0x1bf640
void PlayerObject::resetStreak()
{
	m_playerStreak->reset();
	m_playerStreak->setPosition(getPosition() + ccp(-5.0f, 0.0f));
}

// @0x1c1cf0
void PlayerObject::setupStreak()
{
	m_streakID = MIN(MAX(GameManager::sharedState()->getPlayerStreak(), 1), 2);

	m_playerStreak = CCMotionStreak::create(0.3f, 3.0f, m_streakID == 2 ? 14.0f : 10.0f, ccWHITE,
		CCString::createWithFormat("streak_%02d_001.png", m_streakID)->getCString());
	m_playerStreak->setM_fMaxSeg(50.0f);
	m_gameLayer->addChild(m_playerStreak, 0);
	ccBlendFunc additive = { GL_SRC_ALPHA, GL_ONE };
	m_playerStreak->setBlendFunc(additive);
	deactivateStreak();
}

// @0x1c1eb0
void PlayerObject::updatePlayerScale()
{
	stopActionByTag(5);
	setScaleX(m_playerScale);
	if (isFlying() && m_gravityFlipped)
		setScaleY(-m_playerScale);
	else
		setScaleY(m_playerScale);
}

// @0x1bf6f0
void PlayerObject::levelWillFlip()
{
	m_dragEffect2->setLife(unk_0x304 * 0.3f);
}

// @0x1c1c60
void PlayerObject::levelFlipFinished()
{
	m_dragEffect2->setLife(unk_0x304);
	if (isFlying()) {
		resetStreak();
		activateStreak();
	}
}

// @0x1bf8c0
void PlayerObject::incrementJumps()
{
	if (m_isPlayLayer) {
		PLAY_LAYER->incrementJumps();
		m_hasJumped = true;
	}
}

// @0x1c0b00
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

// @0x1bef10
void PlayerObject::stopBurstEffect()
{
	m_burstEffect->stopSystem();
}

// @0x1bef40
void PlayerObject::deactivateParticle()
{
	if (m_dragEffectActive)
		m_dragEffect->stopSystem();
	m_dragEffectActive = false;
}

// @0x1bec10
void PlayerObject::spawnCircle()
{
	CCCircleWave* wave = CCCircleWave::create(70.0f, 2.0f, 0.3f, true);
	wave->setColor(m_glowColor1);
	wave->setPosition(getPosition());
	m_gameLayer->addChild(wave, 0);
	wave->followObject(this, true);
	wave->setDelegate(PLAY_LAYER);
	PLAY_LAYER->addCircle(wave);
	wave->setCircleMode(CircleMode::Outline);
}

// @0x1bf910
void PlayerObject::spawnPortalCircle(ccColor3B color, float radius)
{
	if (m_isPlayLayer && !unk_0x308 && !PLAY_LAYER->getIsResetting()) {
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

// @0x1bfa80
void PlayerObject::spawnScaleCircle()
{
	if (unk_0x308 || PLAY_LAYER->getIsResetting())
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

// @0x1c0a40
void PlayerObject::runRotateAction()
{
	if (m_isLocked)
		return;
	stopRotation();
	if (m_rollMode)
		runBallRotation();
	else
		runNormalRotation();
}

// @0x1c09a0
void PlayerObject::runNormalRotation()
{
	if (isFlying())
		return;
	CCAction* rotate = CCRotateBy::create(m_playerScale == 1.0f ? 0.43333334f : 0.33333334f, (float)(flipMod() * 180));
	rotate->setTag(0);
	runAction(rotate);
}

// @0x1c0710
void PlayerObject::runBallRotation()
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

	CCAction* rotate = CCRepeatForever::create(CCRotateBy::create(scale * 0.2f * speed, (float)(flipMod() * 120)));
	rotate->setTag(0);
	runAction(rotate);
}

// @0x1c05e0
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

// @0x1c0820
void PlayerObject::stopRotation()
{
	stopActionByTag(0);
	stopActionByTag(1);

	if (getRotation() != 0.0f && !m_rollMode) {
		int rot = (int)getRotation() % 360;
		float snapped;
		if (flipMod() == 1)
			snapped = (float)((int)roundf(rot / 90.0f) * 90);
		else
			snapped = (float)((int)roundf(rot / -90.0f) * -90);
		setRotation(snapped);
	}
}

// @0x1c4940
void PlayerObject::toggleFlyMode(bool enable)
{
	if (m_flyMode == enable)
		return;

	m_flyMode = enable;
	if (enable) {
		toggleRollMode(false);
		toggleBirdMode(false);
	}

	stopRotation();
	m_yVelocity *= 0.5;
	setRotation(0.0f);
	m_onGround = false;
	m_canJump = false;
	unk_0x30c = false;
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

// @0x1c4cd0
void PlayerObject::toggleBirdMode(bool enable)
{
	if (m_birdMode == enable)
		return;

	m_birdMode = enable;
	if (enable) {
		toggleRollMode(false);
		toggleFlyMode(false);
	}

	stopRotation();
	m_yVelocity *= 0.5;
	setRotation(0.0f);
	m_onGround = false;
	m_canJump = false;
	unk_0x30c = false;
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

// @0x1c4b60
void PlayerObject::toggleRollMode(bool enable)
{
	if (m_rollMode == enable)
		return;

	m_rollMode = enable;
	if (enable) {
		toggleFlyMode(false);
		toggleBirdMode(false);
	}

	if (m_rollMode) {
		updatePlayerRollFrame(m_playerScale == 1.0f ? GameManager::sharedState()->getPlayerBall() : 0);
		spawnPortalCircle(ccc3(255, 50, 50), 50.0f);
	} else {
		if (!unk_0x308)
			spawnPortalCircle(ccc3(0, 255, 100), 50.0f);
		updatePlayerFrame(m_playerScale == 1.0f ? GameManager::sharedState()->getPlayerFrame() : 0);
	}

	stopRotation();
}

// @0x1c30d0
void PlayerObject::togglePlayerScale(bool scaled)
{
	if (m_playerScale == 1.0f) {
		if (!scaled)
			return;
		m_playerScale = 0.6f;
		if (m_rollMode)
			updatePlayerRollFrame(0);
		else
			updatePlayerFrame(0);
	} else {
		if (scaled)
			return;
		m_playerScale = 1.0f;
		if (m_rollMode)
			updatePlayerRollFrame(GameManager::sharedState()->getPlayerBall());
		else
			updatePlayerFrame(GameManager::sharedState()->getPlayerFrame());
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

	m_playerStreak->setStroke(10.0f * m_playerScale);

	if (m_ghostTrail)
		m_ghostTrail->setScaleMod(m_playerScale);

	stopActionByTag(5);

	float scaleY = m_playerScale;
	if (m_gravityFlipped && isFlying())
		scaleY = -m_playerScale;

	if (unk_0x308 || PLAY_LAYER->getIsResetting()) {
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
		runRotateAction();
}

// @0x1c1680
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
		parent = PLAY_LAYER->getBatchNodeBottom();
	} else {
		m_ghostTrail = GhostTrailEffect::create();
		m_ghostTrail->setPosTarget(this);
		m_ghostTrail->doBlendAdditive();
		m_ghostTrail->setScaleMod(m_playerScale);
		m_ghostTrail->setStartAlpha(200.0f);
		m_ghostTrail->setGhostColor(m_glowColor1);
		m_ghostTrail->runWithTarget(m_iconSprite, 0.05f, 0.4f, 0.0f, 0.6f, false);
		parent = PLAY_LAYER->getBatchNodeAdd();
	}
	m_ghostTrail->setPTarget(parent);
	PLAY_LAYER->getGameLayer()->addChild(m_ghostTrail);
}

// @0x1c2f60
void PlayerObject::resetPlayerIcon()
{
	runRotateAction();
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
	if (!unk_0x308)
		spawnPortalCircle(ccc3(0, 255, 100), 50.0f);
	deactivateStreak();
	updatePlayerScale();
}

// @0x1c2e00
void PlayerObject::updatePlayerGlow()
{
	ccColor3B color = m_iconSprite->getColor();
	bool black = color.r == 0 && color.g == 0 && color.b == 0;

	m_iconGlow->setScale(m_iconSprite->getScale());
	m_iconGlow->setPosition(m_iconSprite->getPosition());

	if (black || m_streakID == 2) {
		m_iconGlow->setVisible(true);
		m_vehicleGlow->setVisible(m_vehicleSprite->isVisible());
	} else {
		m_iconGlow->setVisible(false);
		m_vehicleGlow->setVisible(false);
	}

	m_vehicleGlow->setPosition(m_vehicleSprite->getPosition());
}

// @0x1c0c00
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

	if (c1Black || m_streakID == 2) {
		m_iconGlow->setVisible(true);
		m_vehicleGlow->setVisible(m_vehicleSprite->isVisible());
	} else {
		m_iconGlow->setVisible(false);
		m_vehicleGlow->setVisible(false);
	}

	m_iconGlow->setColor(m_glowColor2);
	m_vehicleGlow->setColor(m_glowColor2);
}

// @0x1c0f90
void PlayerObject::updatePlayerFrame(int frame)
{
	frame = MIN(frame, 38);
	if (frame < 0)
		frame = 0;

	CCSpriteFrameCache* cache = CCSpriteFrameCache::sharedSpriteFrameCache();
	m_iconSprite->setDisplayFrame(cache->spriteFrameByName(CCString::createWithFormat("player_%02d_001.png", frame)->getCString()));
	m_iconSpriteSecondary->setDisplayFrame(cache->spriteFrameByName(CCString::createWithFormat("player_%02d_2_001.png", frame)->getCString()));
	m_iconGlow->setDisplayFrame(cache->spriteFrameByName(CCString::createWithFormat("player_%02d_glow_001.png", frame)->getCString()));

	CCSize size = m_iconSprite->getContentSize();
	m_iconSpriteSecondary->setPosition(ccp(size.width * 0.5f, size.height * 0.5f));
}

// @0x1c1130
void PlayerObject::updatePlayerShipFrame(int frame)
{
	if (frame <= 0)
		frame = 1;
	else
		frame = MIN(frame, 14);

	CCSpriteFrameCache* cache = CCSpriteFrameCache::sharedSpriteFrameCache();
	m_vehicleSprite->setDisplayFrame(cache->spriteFrameByName(CCString::createWithFormat("ship_%02d_001.png", frame)->getCString()));
	m_vehicleSpriteSecondary->setDisplayFrame(cache->spriteFrameByName(CCString::createWithFormat("ship_%02d_2_001.png", frame)->getCString()));
	m_vehicleGlow->setDisplayFrame(cache->spriteFrameByName(CCString::createWithFormat("ship_%02d_glow_001.png", frame)->getCString()));

	CCSize size = m_vehicleSprite->getContentSize();
	m_vehicleSpriteSecondary->setPosition(ccp(size.width * 0.5f, size.height * 0.5f));
}

// @0x1c14e0
void PlayerObject::updatePlayerRollFrame(int frame)
{
	frame = MIN(frame, 7);
	if (frame < 0)
		frame = 0;

	CCSpriteFrameCache* cache = CCSpriteFrameCache::sharedSpriteFrameCache();
	m_iconSprite->setDisplayFrame(cache->spriteFrameByName(CCString::createWithFormat("player_ball_%02d_001.png", frame)->getCString()));
	m_iconSpriteSecondary->setDisplayFrame(cache->spriteFrameByName(CCString::createWithFormat("player_ball_%02d_2_001.png", frame)->getCString()));
	m_iconGlow->setDisplayFrame(cache->spriteFrameByName(CCString::createWithFormat("player_ball_%02d_glow_001.png", frame)->getCString()));

	CCSize size = m_iconSprite->getContentSize();
	m_iconSpriteSecondary->setPosition(ccp(size.width * 0.5f, size.height * 0.5f));
}

// @0x1c12d0
void PlayerObject::updatePlayerBirdFrame(int frame)
{
	if (frame <= 0)
		frame = 1;
	else
		frame = MIN(frame, 7);

	CCSpriteFrameCache* cache = CCSpriteFrameCache::sharedSpriteFrameCache();
	m_vehicleSprite->setDisplayFrame(cache->spriteFrameByName(CCString::createWithFormat("bird_%02d_001.png", frame)->getCString()));
	m_vehicleSpriteSecondary->setDisplayFrame(cache->spriteFrameByName(CCString::createWithFormat("bird_%02d_2_001.png", frame)->getCString()));
	m_vehicleSpriteThird->setDisplayFrame(cache->spriteFrameByName(CCString::createWithFormat("bird_%02d_3_001.png", frame)->getCString()));
	m_vehicleGlow->setDisplayFrame(cache->spriteFrameByName(CCString::createWithFormat("bird_%02d_glow_001.png", frame)->getCString()));

	CCSize size = m_vehicleSprite->getContentSize();
	m_vehicleSpriteSecondary->setPosition(ccp(size.width * 0.5f, size.height * 0.5f));
	m_vehicleSpriteThird->setPosition(m_vehicleSpriteSecondary->getPosition());
}

// @0x1bfce0
void PlayerObject::setPosition(const CCPoint& position)
{
	GameObject::setPosition(position);
	unk_0x2e4->setPosition(position);

	CCPoint offset = m_birdMode ? ccp(0.0f, -3.0f) : ccp(-12.0f, -4.0f);
	CCPoint worldPos = convertToWorldSpace(m_vehicleSprite->getPosition() + offset);
	m_dragEffect2->setPosition(m_dragEffect2->getParent()->convertToNodeSpace(worldPos));
	m_dragEffect3->setPosition(m_dragEffect2->getPosition());
	m_burstEffect->setPosition(m_dragEffect2->getPosition());

	int groundFlip = unk_0x312 ? flipMod() : -flipMod();
	m_dragEffect->setPosition(getPosition() + ccp(m_playerScale * -10.0f, (groundFlip * -13) * m_playerScale));
	m_shipDragEffect->setPosition(getPosition() + ccp(m_playerScale, (flipMod() * -15) * m_playerScale));

	if (m_flyMode) {
		m_playerStreak->setPosition(m_dragEffect2->getPosition() + ccp(1.0f, 0.0f));
	} else if (m_birdMode) {
		CCPoint streakWorld = convertToWorldSpace(m_vehicleSprite->getPosition() + ccp(0.0f, 0.0f));
		m_playerStreak->setPosition(m_playerStreak->getParent()->convertToNodeSpace(streakWorld));
	} else {
		m_playerStreak->setPosition(getPosition() + ccp(-2.0f * m_playerScale, 0.0f));
	}
}

// @0x1bea80
CCPoint PlayerObject::getRealPosition()
{
	return getPosition();
}

// @0x1beea0
void PlayerObject::setColor(const ccColor3B& color)
{
	CCSprite::setColor(color);
	m_iconSprite->setColor(color);
	m_vehicleSprite->setColor(color);
}

// @0x1c0bb0
void PlayerObject::setSecondColor(const ccColor3B& color)
{
	m_iconSpriteSecondary->setColor(color);
	m_vehicleSpriteSecondary->setColor(color);
}

// @0x1be790
void PlayerObject::setVisible(bool visible)
{
	GameObject::setVisible(visible);
	if (unk_0x2e4)
		unk_0x2e4->setVisible(visible);
}

// @0x1be7f0
void PlayerObject::setScale(float scale)
{
	GameObject::setScale(scale);
	if (unk_0x2e4)
		unk_0x2e4->setScale(scale);
}

// @0x1be8b0
void PlayerObject::setScaleX(float scale)
{
	GameObject::setScaleX(scale);
	if (unk_0x2e4)
		unk_0x2e4->setScaleX(scale);
}

// @0x1be850
void PlayerObject::setScaleY(float scale)
{
	GameObject::setScaleY(scale);
	if (unk_0x2e4)
		unk_0x2e4->setScaleY(scale);
}

// @0x1be9d0
void PlayerObject::setRotation(float rotation)
{
	GameObject::setRotation(rotation);
	if (unk_0x2e4)
		unk_0x2e4->setRotation(rotation);
}

// @0x1be970
void PlayerObject::setFlipX(bool flip)
{
	GameObject::setFlipX(flip);
	if (unk_0x2e4)
		unk_0x2e4->CCSprite::setFlipX(flip);
}

// @0x1be910
void PlayerObject::setFlipY(bool flip)
{
	GameObject::setFlipY(flip);
	if (unk_0x2e4)
		unk_0x2e4->CCSprite::setFlipY(flip);
}

// @0x1bedb0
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
}
