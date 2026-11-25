#include "PlayerObject.h"
#include "GameManager.h"
#include "GameStatsManager.h"
#include "PlayLayer.h"
#include "CheckpointObject.h"
#include "CCCircleWave.h"
#include "GhostTrailEffect.h"
#include <sys/timeb.h>
#include <math.h>
USING_NS_CC;

// local helper @0x14ae00 (no symbol; sits inside PlayerObject::gravityUp's range)
static float getTime()
{
	timeb t;
	ftime(&t);
	return (float)((int)(t.time & 0xfffff) * 1000 + t.millitm) / 1000.0f;
}

// @0x14a6b4 (global symbol in this TU)
float SquareDistance(float x1, float y1, float x2, float y2)
{
	return (x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1);
}

// Spinor (1.3 only): a 2D rotation as (cos(a/2), sin(a/2)). Spinor::slerp @0x135494 and Slerp2D @0x1355a0 are
// global symbols from another TU; Slerp2D (its only caller) is used here by updateShipRotation.
// TODO(Slerp2D): move both to their own TU once that file is decompiled.
struct Spinor {
	float real;
	float complex;
	static Spinor slerp(const Spinor& from, const Spinor& to, float t);
};

// @0x135494
Spinor Spinor::slerp(const Spinor& from, const Spinor& to, float t)
{
	float toReal = to.real;
	float toComplex = to.complex;
	float cosom = from.real * toReal + from.complex * toComplex;
	if (cosom < 0.0f) {
		cosom = -cosom;
		toComplex = -toComplex;
		toReal = -toReal;
	}
	float scale0 = 1.0f - t;
	float scale1 = t;
	if (1.0f - cosom > 0.0001f) {
		float omega = (float)acos(cosom);
		float sinom = sinf(omega);
		scale0 = sinf((1.0f - t) * omega) / sinom;
		scale1 = sinf(t * omega) / sinom;
	}
	Spinor ret;
	ret.real = scale0 * from.real + scale1 * toReal;
	ret.complex = scale0 * from.complex + scale1 * toComplex;
	return ret;
}

// @0x1355a0
static float Slerp2D(float from, float to, float t)
{
	Spinor a = { (float)cos(from * 0.5f), (float)sin(from * 0.5f) };
	Spinor b = { (float)cos(to * 0.5f), (float)sin(to * 0.5f) };
	Spinor s = Spinor::slerp(a, b, t);
	double angle = atan2((double)s.complex, (double)s.real);
	return (float)(angle + angle);
}

// @0x14a890
PlayerObject::~PlayerObject()
{
}

// @0x14d848 (the constructor is inlined here after a memset of the whole object)
PlayerObject* PlayerObject::create(int player, CCLayer* layer)
{
	PlayerObject* pRet = new PlayerObject();
	if (pRet && pRet->init(player, layer)) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return nullptr;
}

// @0x14d228
bool PlayerObject::init(int player, CCLayer* layer)
{
	if (player <= 0) player = 1;
	else player = MIN(player, 26);

	std::string iconFrame = CCString::createWithFormat("player_%02d_001.png", player)->getCString();
	std::string iconFrame2 = CCString::createWithFormat("player_%02d_2_001.png", player)->getCString();

	if (!GameObject::init(iconFrame.c_str()))
		return false;

	m_ghostType = GhostType::Disabled;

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

	m_vehicleSprite = CCSprite::createWithSpriteFrameName("ship_01_001.png");
	addChild(m_vehicleSprite, 2);
	m_vehicleSprite->setVisible(false);

	m_yVelocity = 0.0;
	m_isJumping = false;
	m_canJump = false;
	m_onGround = false;
	m_isDead = false;
	// the binary's double constants are (double)5.77f, (double)11.18f and 0.9581990242004395
	m_xVelocity = 5.7700018882751465;
	m_jumpAccel = 11.180031776428223;
	m_gravity = 0.9581990242004395;
	m_pendingCheckpoint = nullptr;

	m_dragEffect = CCParticleSystemQuad::create("dragEffect.plist");
	m_dragEffect->setPositionType(kCCPositionTypeFree);
	m_gameLayer->addChild(m_dragEffect, -1);
	m_dragEffect->stopSystem();
	m_dragEffectActive = false;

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
	m_dragEffect3->setSpeed(m_dragEffect3->getSpeed() + m_dragEffect3->getSpeed());
	m_dragEffect3->setSpeedVar(m_dragEffect3->getSpeedVar() + m_dragEffect3->getSpeedVar());
	m_dragEffect3->setAngleVar(m_dragEffect3->getAngleVar() + m_dragEffect3->getAngleVar());
	m_dragEffect3->setStartSize(m_dragEffect3->getStartSize() * 1.5f);
	m_dragEffect3->setStartSizeVar(m_dragEffect3->getStartSizeVar() * 1.5f);
	m_dragEffect3Active = false;

	m_dragEffect2->setStartColor(ccc4FFromccc3B(ccc3(255, 100, 0)));
	m_dragEffect2->setEndColor(ccc4FFromccc3B(ccc3(255, 0, 0)));
	m_dragEffect3->setStartColor(ccc4FFromccc3B(ccc3(255, 190, 0)));
	m_dragEffect3->setEndColor(ccc4FFromccc3B(ccc3(255, 0, 0)));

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

	m_playerStreak = CCMotionStreak::create(0.3f, 3.0f, 10.0f, ccWHITE, "streak.png");
	m_gameLayer->addChild(m_playerStreak, 0);
	ccBlendFunc additive = { GL_SRC_ALPHA, GL_ONE };
	m_playerStreak->setBlendFunc(additive);
	deactivateStreak();

	return true;
}

// @0x14cef0
void PlayerObject::update(float dt)
{
	if (m_isDead)
		return;

	m_lastPosition = getPosition();

	if (!m_isLocked) {
		float jumpDt = dt * 0.9f;
		updateJump(jumpDt);
		setPosition(getPosition() + ccp((float)(jumpDt * m_xVelocity), (float)(jumpDt * m_yVelocity)));
	}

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

	if (m_flyMode) {
		unk_0x344++;
		if (unk_0x344 > 19) {
			unk_0x344 = 0;
			tryPlaceCheckpoint();
		}
	}

	if (unk_0x314 != 0.0f && getTime() - unk_0x318 > 0.1f)
		unk_0x314 = 0.0f;
}

// @0x14c550
void PlayerObject::updateJump(float dt)
{
	if (m_flyMode) {
		double upMod;
		double holdMod = 0.4000000059604645; // (double)0.4f
		if (!m_isHolding) {
			upMod = playerIsFalling() ? 0.800000011920929 : 1.2000000476837158; // (double)0.8f : (double)1.2f
		} else {
			upMod = -1.0;
			if (playerIsFalling())
				holdMod = 0.5;
		}
		m_yVelocity = m_yVelocity - (double)dt * m_gravity * flipMod() * upMod * holdMod;
		if (!m_gravityFlipped) {
			if (m_yVelocity < -6.400000095367432)
				m_yVelocity = -6.400000095367432; // (double)-6.4f
			else if (m_yVelocity > 8.0)
				m_yVelocity = 8.0;
		} else {
			if (m_yVelocity < -8.0)
				m_yVelocity = -8.0;
			else if (m_yVelocity > 6.400000095367432)
				m_yVelocity = 6.400000095367432;
		}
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
		m_yVelocity = m_jumpAccel * (double)flipMod();
		unk_0x30c = true;
		m_lastJumpTime = getTime();
		if (m_isPlayLayer) {
			GameStatsManager::sharedState()->incrementStat("1");
			PLAY_LAYER->setJumps(PLAY_LAYER->getJumps() + 1);
			m_hasJumped = true;
		}
		if (m_rollMode) {
			flipGravity(!m_gravityFlipped);
			m_yVelocity *= 0.6000000238418579; // (double)0.6f
			unk_0x312 = false;
			m_isHolding = false;
		} else {
			runRotateAction();
		}
		return;
	}

	if (m_isJumping) {
		m_yVelocity = m_yVelocity - (double)dt * m_gravity * flipMod() * (double)rollMod;
		if (playerIsFalling()) {
			m_isJumping = false;
			unk_0x30b = true;
			m_onGround = false;
		}
		return;
	}

	if (playerIsFalling())
		m_canJump = false;

	m_yVelocity = m_yVelocity - (double)dt * m_gravity * flipMod() * (double)rollMod;
	if (!m_gravityFlipped) {
		if (m_yVelocity < -15.0)
			m_yVelocity = -15.0;
	} else {
		if (m_yVelocity > 15.0)
			m_yVelocity = 15.0;
	}

	if (!playerIsFalling())
		return;

	if (!m_rollMode && !getActionByTag(0))
		runRotateAction();

	bool falling = !m_gravityFlipped ? (m_yVelocity < -4.0) : (m_yVelocity > 4.0);
	if (falling)
		m_onGround = false;
}

// @0x14ca00
void PlayerObject::pushButton(PlayerButton button)
{
	if (m_isLocked || button != PlayerButton::Jump)
		return;

	m_isHolding = true;
	unk_0x30e = true;

	if (m_touchedRing) {
		ringJump();
		return;
	}
	if (m_flyMode)
		return;
	if (m_canJump)
		updateJump(0.0f);
}

// @0x14a730
void PlayerObject::releaseButton(PlayerButton button)
{
	if (button == PlayerButton::Jump) {
		m_isHolding = false;
		unk_0x30e = false;
	}
}

// @0x14a758
bool PlayerObject::playerIsFalling()
{
	double g2 = m_gravity + m_gravity;
	if (m_gravityFlipped)
		return m_yVelocity > g2;
	return m_yVelocity < g2;
}

// @0x14a744
int PlayerObject::flipMod()
{
	return m_gravityFlipped ? -1 : 1;
}

// @0x14b670
bool PlayerObject::levelFlipping()
{
	return m_isPlayLayer && PLAY_LAYER->isFlipping();
}

// @0x14aca0
void PlayerObject::logValues()
{
	CCLog("Gravity: %f, xVel: %f, Jump: %f", m_gravity, m_xVelocity, m_jumpAccel);
}

// @0x14a7f0
void PlayerObject::touchedObject(GameObject* obj)
{
}

// @0x14ad70 (the binary's constant is (double)0.0005f)
void PlayerObject::speedUp()
{
	m_xVelocity += 0.0005f;
	logValues();
}

// @0x14ad40
void PlayerObject::speedDown()
{
	m_xVelocity -= 0.0005f;
	logValues();
}

// @0x14add0 (the binary's constant is (double)0.0001f)
void PlayerObject::gravityUp()
{
	m_gravity += 0.0001f;
	logValues();
}

// @0x14ada0
void PlayerObject::gravityDown()
{
	m_gravity -= 0.0001f;
	logValues();
}

// @0x14ad10 (the binary's constant is (double)0.001f)
void PlayerObject::yStartUp()
{
	m_jumpAccel += 0.001f;
	logValues();
}

// @0x14ace0
void PlayerObject::yStartDown()
{
	m_jumpAccel -= 0.001f;
	logValues();
}

// @0x14c040
void PlayerObject::hitGround(bool arg)
{
	m_yVelocity = 0.0;

	if (!m_onGround && !arg && !levelFlipping()) {
		CCParticleSystemQuad* land = unk_0x364 ? m_landEffect1 : m_landEffect2;
		unk_0x364 = !unk_0x364;
		land->setAngle(m_landEffectAngle * flipMod());
		land->setGravity(ccp(m_landEffect1->getGravity().x, m_landEffectGravityY * flipMod()));
		land->setPosition(getPosition() + ccp(0.0f, flipMod() * -15.0f));
		land->resetSystem();
	}

	m_onGround = true;
	m_canJump = true;
	unk_0x312 = true;

	if (m_rollMode) {
		if (!getActionByTag(0))
			runRotateAction();
	} else if (getActionByTag(0)) {
		stopRotation();
	}

	m_lastGroundPos = getPosition();

	if (!m_flyMode) {
		deactivateStreak();
		tryPlaceCheckpoint();
	}

	unk_0x30c = false;
}

// @0x14d9d0
void PlayerObject::collidedWithObject(float dt, GameObject* obj)
{
	CCRect playerRect = getObjectRect();
	CCRect objRect = obj->getObjectRect();

	double offset = flipMod() * (m_flyMode ? 6.0f : 10.0f);
	float height = playerRect.size.height;

	double bottom = (getPosition().y + (height * -0.5f) * flipMod()) + offset;
	double lastBottom = (m_lastPosition.y + (height * -0.5f) * flipMod()) + offset;
	double top = (getPosition().y + (height * -0.5f) * -flipMod()) - offset;
	double lastTop = (m_lastPosition.y + (height * -0.5f) * -flipMod()) - offset;

	float objTop = objRect.getMaxY();
	float objBottom = objRect.getMinY();

	double cur, last;

	if (m_gravityFlipped && !m_flyMode) {
		// flipped cube/ball: only the bottom check, with the (flipped) bottom edge
		cur = bottom;
		last = lastBottom;
	} else {
		if (!m_gravityFlipped) {
			cur = bottom;
			last = lastBottom;
		} else {
			cur = top;
			last = lastTop;
		}

		bool notOnTop;
		if (cur >= objTop || last >= objTop) {
			if (m_yVelocity < 0.0) {
				setPosition(ccp(getPosition().x, (float)(height * 0.5f + (double)objTop)));
				checkSnapJumpToObject(obj);
				hitGround(m_gravityFlipped ? m_flyMode : false);
				touchedObject(obj);
			}
			notOnTop = false;
		} else {
			notOnTop = true;
		}

		if (!m_gravityFlipped && !m_flyMode) {
			if (!notOnTop)
				return;
			if (getObjectRect(0.3f, 0.3f).intersectsRect(objRect))
				PLAY_LAYER->destroyPlayer();
			return;
		}

		if (!notOnTop)
			return;

		// the binary uses the top edge here even when flipped and flying
		cur = top;
		last = lastTop;
	}

	if (cur <= objBottom || last <= objBottom) {
		if (m_yVelocity > 0.0) {
			setPosition(ccp(getPosition().x, (float)(height * -0.5f + (double)objBottom)));
			checkSnapJumpToObject(obj);
			hitGround(m_gravityFlipped ? false : m_flyMode);
			touchedObject(obj);
		}
		return;
	}

	if (getObjectRect(0.3f, 0.3f).intersectsRect(objRect))
		PLAY_LAYER->destroyPlayer();
}

// @0x14aa0c
void PlayerObject::checkSnapJumpToObject(GameObject* obj)
{
	if (m_snapObject && m_snapObject->getM_ID() != obj->getM_ID() && m_snapObject->getType() == None) {
		CCPoint snapPos = m_snapObject->getPosition();
		CCPoint objPos = obj->getPosition();

		bool snap = false;
		if (objPos.x == snapPos.x + 120.0f && objPos.y == snapPos.y + flipMod() * 30.0f)
			snap = true;
		else if (objPos.x == snapPos.x + 150.0f && objPos.y == snapPos.y + flipMod() * -30.0f)
			snap = true;
		else if (objPos.x == snapPos.x + 90.0f && objPos.y == snapPos.y + flipMod() * 60.0f)
			snap = true;

		if (snap) {
			float targetX = (float)(obj->getPosition().x + unk_0x334);
			float curX = getPosition().x;
			float newX;
			if (fabsf(targetX - curX) <= 1.0f)
				newX = targetX;
			else if (targetX > curX)
				newX = curX + 1.0f;
			else
				newX = curX - 1.0f;
			setPosition(ccp(newX, getPosition().y));
		}
	}

	m_snapObject = obj;
	unk_0x334 = getPosition().x - obj->getPosition().x;
}

// @0x14be90
void PlayerObject::ringJump()
{
	if (!m_touchedRing || !unk_0x30e || !m_isHolding)
		return;

	m_isJumping = true;
	m_onGround = false;
	m_canJump = false;
	unk_0x30e = false;

	float jump = (float)m_jumpAccel;
	if (m_touchedRing->getType() == GravityRing)
		jump *= 0.8f;
	m_yVelocity = (double)(flipMod() * jump);

	if (m_rollMode)
		runBallRotation2();
	else
		runRotateAction();

	m_portalP = m_touchedRing->getPosition();
	spawnPortalCircle(PLAY_LAYER->getActiveBGColor(), 30.0f);

	m_lastGroundPos = getPosition();
	activateStreak();
	m_hasRingJumped = true;

	if (m_rollMode)
		m_yVelocity *= 0.699999988079071; // (double)0.7f

	if (m_touchedRing->getType() == GravityRing) {
		flipGravity(!m_gravityFlipped);
		PLAY_LAYER->playGravityEffect(m_gravityFlipped);
	}

	m_touchedRing->triggerActivated();
	m_touchedRing->powerOffObject();
	m_touchedRing = nullptr;
}

// @0x14bd78
void PlayerObject::propellPlayer(float power)
{
	m_isJumping = true;
	m_onGround = false;
	m_canJump = false;
	unk_0x30c = true;

	m_yVelocity = (double)(power * 16.0f * flipMod());
	if (m_rollMode)
		m_yVelocity *= 0.6000000238418579; // (double)0.6f

	runRotateAction();

	CCCircleWave* wave = CCCircleWave::create(10.0f, 40.0f, 0.25f, false);
	wave->setColor(ccYELLOW);
	wave->setPosition(m_portalP);
	m_gameLayer->addChild(wave, 0);

	activateStreak();
	m_lastGroundPos = getPosition();
}

// @0x14b998
void PlayerObject::flipGravity(bool flip)
{
	if (m_gravityFlipped == flip)
		return;

	m_gravityFlipped = flip;
	m_yVelocity *= 0.5;

	m_dragEffect->setAngle(m_dragEffect->getAngle() + 180.0f);
	m_dragEffect->setGravity(ccp(m_dragEffect->getGravity().x, -m_dragEffect->getGravity().y));

	if (!unk_0x308)
		spawnPortalCircle(flip ? ccc3(255, 200, 0) : ccc3(0, 150, 255), 45.0f);

	if (m_flyMode)
		setScaleY(m_gravityFlipped ? -1.0f : 1.0f);

	m_shipDragEffect->setAngle(m_shipDragEffect->getAngle() + 180.0f);
	m_shipDragEffect->setGravity(ccp(m_shipDragEffect->getGravity().x, -m_shipDragEffect->getGravity().y));

	if (!m_rollMode)
		activateStreak();

	m_canJump = false;

	if (m_rollMode) {
		stopRotation();
		runBallRotation2();
	}
}

// @0x14ca60
void PlayerObject::updateShipRotation(float dt)
{
	CCPoint pos = getPosition();
	float dx = pos.x - m_lastP.x;
	float dy = -(pos.y - m_lastP.y);

	if (SquareDistance(0.0f, 0.0f, dx, dy) >= 1.2f) {
		float angle = (float)atan2(dy, dx);
		float current = getRotation() * 0.017453292f;
		setRotation(Slerp2D(current, angle, MIN(0.15f * dt, 1.0f)) * 57.29578f);
	}
}

// @0x14a914
void PlayerObject::saveToCheckpoint(CheckpointObject* check)
{
	check->setPlayerPos(getPosition());
	check->setPlayerYVel((float)m_yVelocity);
	check->setFlipGravity(m_gravityFlipped);
	check->setFlyMode(m_flyMode);
	check->setRollMode(m_rollMode);
	check->setCanJump(m_canJump);
	check->setGhostType((int)m_ghostType);

	if ((m_flyMode || m_rollMode) && m_portalObject)
		check->setPortalObject(m_portalObject);
}

// @0x14cbe8
void PlayerObject::loadFromCheckpoint(CheckpointObject* check)
{
	setPosition(check->getPlayerPos());
	m_yVelocity = check->getPlayerYVel();
	flipGravity(check->getFlipGravity());
	toggleFlyMode(check->getFlyMode());
	toggleRollMode(check->getRollMode());
	m_canJump = check->getCanJump();
	toggleGhostEffect((GhostType)check->getGhostType());

	if (m_flyMode) {
		if (check->getPortalObject())
			PLAY_LAYER->switchToFlyMode(check->getPortalObject(), true);
	} else if (m_rollMode) {
		if (check->getPortalObject())
			PLAY_LAYER->switchToRollMode(check->getPortalObject(), true);
	}

	resetStreak();
}

// @0x14ae70
void PlayerObject::tryPlaceCheckpoint()
{
	if (!PLAY_LAYER || !PLAY_LAYER->getPracticeMode())
		return;
	if (!GameManager::sharedState()->getAutoCheckpoints())
		return;

	if (m_flyMode) {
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

// @0x14ae30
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

// @0x14cd30
void PlayerObject::resetObject()
{
	unk_0x308 = true;

	deactivateStreak();
	removePendingCheckpoint();
	unk_0x314 = 0.0f;
	m_lastGroundPos = CCPointZero;
	m_portalObject = nullptr;
	m_isLocked = false;
	m_snapObject = nullptr;
	unk_0x30c = false;

	setPosition(PLAY_LAYER->getStartPos());
	m_yVelocity = 0.0;

	flipGravity(false);
	toggleFlyMode(false);
	toggleRollMode(false);
	stopRotation();
	setRotation(0.0f);
	m_isDead = false;
	stopActionByTag(3);
	setOpacity(255);
	toggleGhostEffect(GhostType::Disabled);

	if (PLAY_LAYER && !PLAY_LAYER->getCleanReset()) {
		runAction(CCSequence::create(CCBlink::create(0.4f, 4), CCShow::create(), nullptr));
		for (int i = 0; i != 4; i++) {
			runAction(CCSequence::create(
				CCDelayTime::create(i * 0.1f),
				CCCallFunc::create(this, callfunc_selector(PlayerObject::spawnCircle)),
				nullptr));
		}
	}

	resetStreak();
	levelFlipFinished();
	touchedObject(nullptr);

	unk_0x308 = false;
}

// @0x14bb90
void PlayerObject::playerDestroyed()
{
	if (unk_0x314 != 0.0f) {
		PLAY_LAYER->removeLastCheckpoint();
		unk_0x314 = 0.0f;
	}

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
	explode->setStartColor(ccc4FFromccc3B(getColor()));
	explode->resetSystem();

	CCCircleWave* wave = CCCircleWave::create(10.0f, 90.0f, 0.5f, false);
	wave->setColor(getColor());
	wave->setPosition(getPosition());
	m_gameLayer->addChild(wave, 0);
}

// @0x14b6d0
void PlayerObject::lockPlayer()
{
	m_isLocked = true;
	stopActionByTag(0);
	stopActionByTag(1);
	releaseButton(PlayerButton::Jump);
	deactivateParticle();
	m_onGround = false;
}

// @0x14b694
void PlayerObject::activateStreak()
{
	if (!levelFlipping())
		m_playerStreak->resumeStroke();
}

// @0x14b07c
void PlayerObject::deactivateStreak()
{
	m_playerStreak->stopStroke();
}

// @0x14cb58
void PlayerObject::resetStreak()
{
	m_playerStreak->reset();
	m_playerStreak->setPosition(getPosition() + ccp(-5.0f, 0.0f));
}

// @0x14a6ec
void PlayerObject::levelWillFlip()
{
	m_dragEffect2->setLife(unk_0x304 * 0.3f);
}

// @0x14a714
void PlayerObject::levelFlipFinished()
{
	m_dragEffect2->setLife(unk_0x304);
}

// @0x14b6ac
void PlayerObject::deactivateParticle()
{
	if (m_dragEffectActive)
		m_dragEffect->stopSystem();
	m_dragEffectActive = false;
}

// @0x14b798
void PlayerObject::spawnCircle()
{
	CCCircleWave* wave = CCCircleWave::create(70.0f, 2.0f, 0.3f, true);
	wave->setColor(getColor());
	wave->setPosition(getPosition());
	m_gameLayer->addChild(wave, 0);
	wave->followObject(this);
	wave->setCircleMode(CircleMode::Outline);
}

// @0x14b704
void PlayerObject::spawnPortalCircle(ccColor3B color, float radius)
{
	CCCircleWave* wave = CCCircleWave::create(radius, 5.0f, 0.3f, true);
	wave->setColor(color);
	wave->setPosition(m_portalP);
	if (m_portalObject)
		wave->followObject(m_portalObject);
	m_gameLayer->addChild(wave, 0);
}

// @0x14bd44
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

// @0x14b84c
void PlayerObject::runNormalRotation()
{
	if (m_flyMode)
		return;
	CCAction* rotate = CCRotateBy::create(0.43333334f, (float)(flipMod() * 180));
	rotate->setTag(0);
	runAction(rotate);
}

// @0x14b8c0
void PlayerObject::runBallRotation()
{
	CCAction* rotate = CCRepeatForever::create(CCRotateBy::create(0.2f, (float)(flipMod() * 120)));
	rotate->setTag(0);
	runAction(rotate);
}

// @0x14b884
void PlayerObject::runBallRotation2()
{
	CCAction* rotate = CCEaseOut::create(CCRotateBy::create(0.4f, (float)(flipMod() * -200)), 1.6f);
	rotate->setTag(1);
	runAction(rotate);
}

// @0x14b8f0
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

// @0x14c240
void PlayerObject::toggleFlyMode(bool enable)
{
	if (m_flyMode == enable)
		return;

	m_flyMode = enable;
	if (enable)
		toggleRollMode(false);

	stopRotation();
	m_yVelocity *= 0.5;
	setRotation(0.0f);
	m_onGround = false;
	m_canJump = false;
	unk_0x30c = false;
	removePendingCheckpoint();

	if (!m_flyMode) {
		runRotateAction();
		m_iconSprite->setScale(1.0f);
		m_iconSprite->setPosition(CCPointZero);
		m_vehicleSprite->setVisible(false);
		m_dragEffect2->stopSystem();
		m_dragEffect3->stopSystem();
		m_shipDragEffect->stopSystem();
		if (!unk_0x308)
			spawnPortalCircle(ccc3(0, 255, 100), 50.0f);
		deactivateStreak();
		setScaleY(1.0f);
		return;
	}

	m_iconSprite->setScale(0.55f);
	m_iconSprite->setPosition(ccp(0.0f, 5.0f));
	m_vehicleSprite->setVisible(true);
	m_vehicleSprite->setPosition(ccp(0.0f, -5.0f));
	m_dragEffect2->resetSystem();
	m_dragEffect3->resetSystem();
	m_dragEffect3->stopSystem();
	m_dragEffect3Active = false;
	deactivateParticle();
	spawnPortalCircle(ccc3(255, 0, 255), 50.0f);
	activateStreak();
	setScaleY(m_gravityFlipped ? -1.0f : 1.0f);
}

// @0x14c440
void PlayerObject::toggleRollMode(bool enable)
{
	if (m_rollMode == enable)
		return;

	m_rollMode = enable;
	if (enable)
		toggleFlyMode(false);

	if (m_rollMode) {
		CCSpriteFrameCache* cache = CCSpriteFrameCache::sharedSpriteFrameCache();
		m_iconSprite->setDisplayFrame(cache->spriteFrameByName("player_ball_01_001.png"));
		m_iconSpriteSecondary->setDisplayFrame(cache->spriteFrameByName("player_ball_01_2_001.png"));
		CCSize size = m_iconSprite->getContentSize();
		m_iconSpriteSecondary->setPosition(ccp(size.width * 0.5f, size.height * 0.5f));
	} else {
		updatePlayerFrame(GameManager::sharedState()->getPlayerFrame());
	}

	stopRotation();
}

// @0x14b08c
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

	m_ghostTrail = GhostTrailEffect::create();
	m_ghostTrail->setPosTarget(this);
	m_ghostTrail->doBlendAdditive();
	m_ghostTrail->setStartAlpha(200.0f);
	m_ghostTrail->setGhostColor(getColor());
	m_ghostTrail->runWithTarget(m_iconSprite, 0.05f, 0.4f, 0.0f, 0.6f, false);
	m_ghostTrail->setPTarget(PLAY_LAYER->getBatchNodeAdd());
	PLAY_LAYER->getGameLayer()->addChild(m_ghostTrail);
}

// @0x14b188
void PlayerObject::updatePlayerFrame(int frame)
{
	const char* iconFrame = CCString::createWithFormat("player_%02d_001.png", frame)->getCString();
	const char* iconFrame2 = CCString::createWithFormat("player_%02d_2_001.png", frame)->getCString();

	m_iconSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(iconFrame));
	m_iconSpriteSecondary->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(iconFrame2));

	CCSize size = m_iconSprite->getContentSize();
	m_iconSpriteSecondary->setPosition(ccp(size.width * 0.5f, size.height * 0.5f));
}

// @0x14b3e8
void PlayerObject::setPosition(const CCPoint& position)
{
	GameObject::setPosition(position);

	CCPoint worldPos = convertToWorldSpace(m_vehicleSprite->getPosition() + ccp(-12.0f, -4.0f));
	m_dragEffect2->setPosition(m_dragEffect2->getParent()->convertToNodeSpace(worldPos));
	m_dragEffect3->setPosition(m_dragEffect2->getPosition());

	int groundFlip = unk_0x312 ? flipMod() : -flipMod();
	m_dragEffect->setPosition(getPosition() + ccp(-10.0f, groundFlip * -13.0f));
	m_shipDragEffect->setPosition(getPosition() + ccp(1.0f, flipMod() * -15.0f));

	if (m_flyMode)
		m_playerStreak->setPosition(m_dragEffect2->getPosition());
	else
		m_playerStreak->setPosition(getPosition() + ccp(-5.0f, 0.0f));
}

// @0x14a844
CCPoint PlayerObject::getRealPosition()
{
	return getPosition();
}

// @0x14b2e0
void PlayerObject::setColor(const ccColor3B& color)
{
	CCSprite::setColor(color);
	m_dragEffect->setStartColor(ccc4FFromccc3B(color));
	m_landEffect1->setStartColor(ccc4FFromccc3B(color));
	m_landEffect2->setStartColor(ccc4FFromccc3B(color));
	m_iconSprite->setColor(color);
	m_vehicleSprite->setColor(ccc3((GLubyte)(color.r * 0.8f), (GLubyte)(color.g * 0.8f), (GLubyte)(color.b * 0.8f)));
}

// @0x14a7c4
void PlayerObject::setSecondColor(const ccColor3B& color)
{
	m_iconSpriteSecondary->setColor(color);
	m_playerStreak->setColor(color);
}

// @0x14b290
void PlayerObject::setOpacity(GLubyte opacity)
{
	GameObject::setOpacity(opacity);
	m_iconSprite->setOpacity(opacity);
	m_iconSpriteSecondary->setOpacity(opacity);
	m_vehicleSprite->setOpacity(opacity);
}
