// this class is pure spaghetti code but it somehow works
#include "MenuGameLayer.h"
#include "GameManager.h"
#include "GameStatsManager.h"
#include "GameSoundManager.h"
#include "AppDelegate.h"
#include "CCCircleWave.h"
#include <cmath>
USING_NS_CC;

MenuGameLayer::MenuGameLayer()
{
	m_playerDestroyed = false;
	m_colorIdx = 0;
	m_playerObject = nullptr;
	m_bgSprite = nullptr;
	m_groundLayer = nullptr;
	m_bgSpeed = 0.0f;
}

MenuGameLayer* MenuGameLayer::create()
{
	MenuGameLayer *pRet = new MenuGameLayer();
	if (pRet && pRet->init())
	{
		pRet->autorelease();
		return pRet;
	}

	CC_SAFE_DELETE(pRet);
	return NULL;
}

bool MenuGameLayer::init()
{
	if (!CCLayer::init())
		return false;

	setTouchEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_bgSprite = CCSprite::create(GameManager::sharedState()->getBGTexture(GameManager::sharedState()->getLoadedBGIdx()));
	ccTexParams bgTexParams = { GL_LINEAR, GL_LINEAR, GL_REPEAT, GL_REPEAT };
	m_bgSprite->getTexture()->setTexParameters(&bgTexParams);
	addChild(m_bgSprite, -1);
	m_bgSprite->setAnchorPoint(ccp(0, 0));
	m_bgSprite->setScale(AppDelegate::get()->bgScale());

	ccColor3B color1 = ccc3(0, 102, 255);
	color1 = getBGColor(0);
	m_colorIdx++;
	m_bgSprite->setColor(color1);

	CCRect bgTexRect = m_bgSprite->getTextureRect();
	m_bgSpeed = bgTexRect.size.width * m_bgSprite->getScale();
	bgTexRect.size.width = bgTexRect.size.width * 2.0f;
	m_bgSprite->setTextureRect(bgTexRect);

	m_groundLayer = GJGroundLayer::create(GameManager::sharedState()->getLoadedGIdx(), 1);
	addChild(m_groundLayer, 2);

	float cube = ceilf(CCRANDOM_0_1() * 63.0f);
	float ship = ceilf(CCRANDOM_0_1() * 24.0f);

	int tmpStreak = GameManager::sharedState()->getPlayerStreak();
	bool tmpGlow = GameManager::sharedState()->getPlayerGlow();
	GameManager::sharedState()->setPlayerStreak(1);
	GameManager::sharedState()->setPlayerGlow(false);
	m_playerObject = PlayerObject::create((int)(cube + 1.0f), (int)(ship + 1.0f), this);
	addChild(m_playerObject, 1);
	m_playerObject->addAllParticles();

	m_playerObject->setPosition(ccp(0.0f, 105.0f));

	m_playerObject->setColor(GameManager::sharedState()->colorForIdx(CCRANDOM_0_1() * 28.0f));
	m_playerObject->setSecondColor(GameManager::sharedState()->colorForIdx(CCRANDOM_0_1() * 28.0f));
	m_playerObject->updateGlowColor();
	m_playerObject->setAudioScale(0.5f);

	GameManager::sharedState()->setPlayerStreak(tmpStreak);
	GameManager::sharedState()->setPlayerGlow(tmpGlow);

	scheduleUpdate();
	schedule(schedule_selector(MenuGameLayer::tryJump), 0.25f);
	schedule(schedule_selector(MenuGameLayer::updateColor), 5.0f);
	updateColor(0.0f);

	return true;
}

void MenuGameLayer::updateColors()
{
	m_groundLayer->updateGround01Color(m_groundLayer->getGroundSprite3()->getColor());
	if (m_groundLayer->getGroundSprite4())
		m_groundLayer->updateGround02Color(m_groundLayer->getGroundSprite4()->getColor());
}

ccColor3B MenuGameLayer::getBGColor(int idx)
{
	switch (idx)
	{
	case 0: return ccc3(0, 102, 255);
	case 1: return GameManager::sharedState()->colorForIdx(7);
	case 2: return GameManager::sharedState()->colorForIdx(8);
	case 3: return GameManager::sharedState()->colorForIdx(9);
	case 4: return GameManager::sharedState()->colorForIdx(10);
	case 5: return GameManager::sharedState()->colorForIdx(11);
	case 6: return GameManager::sharedState()->colorForIdx(1);
	case 7: return GameManager::sharedState()->colorForIdx(3);
	default: return this->getBGColor(idx % 8);
	}
}

void MenuGameLayer::updateColor(float dt)
{
	ccColor3B color = getBGColor(m_colorIdx);
	m_colorIdx++;

	m_bgSprite->stopAllActions();
	m_bgSprite->runAction(CCTintTo::create(4.0f, color.r, color.g, color.b));

	m_groundLayer->getGroundSprite3()->stopAllActions();
	m_groundLayer->getGroundSprite3()->runAction(CCTintTo::create(4.0f, color.r * 0.8f, color.g * 0.8f, color.b * 0.8f));

	if (m_groundLayer->getGroundSprite4())
	{
		m_groundLayer->getGroundSprite4()->stopAllActions();
		m_groundLayer->getGroundSprite4()->runAction(CCTintTo::create(4.0f, color.r * 0.9f, color.g * 0.9f, color.b * 0.9f));
	}
}

void MenuGameLayer::update(float delta)
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	float step = delta * 60.0f;

	updateColors();

	m_playerObject->setLastP(m_playerObject->getPosition());
	m_playerObject->update(step);
	m_playerObject->updateRotation(step);

	float balancer;
	float playerScale = m_playerObject->getPlayerScale();
	if (playerScale == 1.0f)
		balancer = 0.0f;
	else
		balancer = ((1.0f - playerScale) * m_playerObject->getGroundHeight()) * 0.5f;

	float groundY = (CCDirector::sharedDirector()->getScreenBottom() + 90.0f) + 15.0f - balancer;
	if (m_playerObject->getPosition().y < groundY)
	{
		m_playerObject->setPosition(ccp(m_playerObject->getPosition().x, groundY));
		m_playerObject->hitGround(false);
	}

	if (m_playerObject->getPosition().x > winSize.width + 100.0f)
		resetPlayer();

	m_backgroundPosition = ccp(m_backgroundPosition.x + (step * 5.77f) * 0.9f, 0.0f);
	CCPoint newBGPos = ccp(-m_backgroundPosition.x * 0.1f, -m_backgroundPosition.y * 0.1f);
	while (newBGPos.x < -m_bgSpeed)
		newBGPos.x += m_bgSpeed;
	m_bgSprite->setPosition(newBGPos);

	CCPoint groundPos = ccp(-m_backgroundPosition.x, m_groundLayer->getGroundSprite3()->getPosition().y);
	while (groundPos.x < -m_groundLayer->getGroundWidth())
		groundPos.x += m_groundLayer->getGroundWidth();
	m_groundLayer->updateGroundPos(groundPos);
}

void MenuGameLayer::resetPlayer()
{
	m_playerObject->deactivateStreak();
	m_playerObject->deactivateParticle();

	m_playerObject->setPosition(ccp(-100.0f - CCRANDOM_0_1() * 5.0f * 100.0f, m_playerObject->getPosition().y));
	m_playerObject->resetAllParticles();
	m_playerObject->togglePlayerScale(false);

	m_playerObject->setColor(GameManager::sharedState()->colorForIdx((int)(CCRANDOM_0_1() * 28.0f)));
	m_playerObject->setSecondColor(GameManager::sharedState()->colorForIdx((int)(CCRANDOM_0_1() * 28.0f)));

	m_playerObject->update(0);
	// MAX evaluates its second argument (and so draws a new random number) again when it wins, as in the binary
	m_playerObject->updatePlayerFrame(MAX(1, (int)roundf(CCRANDOM_0_1() * 64.0f)));

	// one random value for the whole chain
	float mode = CCRANDOM_0_1();
	if (mode < 0.15f && !m_playerObject->getFlyMode())
	{
		m_playerObject->toggleFlyMode(true);
		m_playerObject->updatePlayerShipFrame((int)roundf(CCRANDOM_0_1() * 25.0f));
	}
	else if (mode < 0.3f && !m_playerObject->getRollMode())
	{
		m_playerObject->releaseButton(PlayerButton::Jump);
		m_playerObject->toggleRollMode(true);
		if (m_playerObject->getScale() == 1.0f)
			m_playerObject->updatePlayerRollFrame(MAX(1, (int)roundf(CCRANDOM_0_1() * 18.0f)));
	}
	else if (mode < 0.45f && !m_playerObject->getBirdMode())
	{
		m_playerObject->toggleBirdMode(true);
		m_playerObject->updatePlayerBirdFrame((int)roundf(CCRANDOM_0_1() * 18.0f));
	}
	else if (mode < 0.6f && !m_playerObject->getDartMode())
	{
		m_playerObject->toggleDartMode(true);
		m_playerObject->updatePlayerDartFrame((int)roundf(CCRANDOM_0_1() * 13.0f));
	}
	else if (mode < 0.75f && !m_playerObject->getRobotMode())
	{
		m_playerObject->toggleRobotMode(true);
		m_playerObject->updatePlayerRobotFrame((int)roundf(CCRANDOM_0_1() * 6.0f));
	}
	else
	{
		m_playerObject->toggleFlyMode(false);
		m_playerObject->toggleRollMode(false);
		m_playerObject->toggleBirdMode(false);
		m_playerObject->toggleDartMode(false);
		m_playerObject->toggleRobotMode(false);
		m_playerObject->updatePlayerFrame(MAX(1, (int)roundf(CCRANDOM_0_1() * 64.0f)));
	}

	m_playerObject->togglePlayerScale(CCRANDOM_0_1() <= 0.1f);
	m_playerObject->updateGlowColor();

	float speed = CCRANDOM_0_1();
	if (speed < 0.2f)
		m_playerObject->updateTimeMod(1.3f);
	else if (speed < 0.4f)
		m_playerObject->updateTimeMod(1.1f);
	else if (speed < 0.6f)
		m_playerObject->updateTimeMod(0.7f);
	else
		m_playerObject->updateTimeMod(0.9f);

	if (m_playerObject->getDartMode())
	{
		m_playerObject->resetStreak();
		m_playerObject->placeStreakPoint();
	}
}

void MenuGameLayer::destroyPlayer()
{
	m_playerDestroyed = true;
	GameStatsManager::sharedState()->incrementStat("9");

	GameSoundManager::sharedManager()->playEffect("explode_11.ogg", 0.95f + CCRANDOM_MINUS1_1() * 0.05f, 0.0f, 0.5f);

	CCParticleSystemQuad* explosion = CCParticleSystemQuad::create("explodeEffect.plist");
	explosion->setPositionType(kCCPositionTypeGrouped);
	this->addChild(explosion, 1);
	explosion->setAutoRemoveOnFinish(true);
	explosion->setPosition(m_playerObject->getPosition());
	ccColor3B glow = m_playerObject->getGlowColor1();
	explosion->setStartColor(ccc4f(glow.r / 255.0f, glow.g / 255.0f, glow.b / 255.0f, 1.0f));
	explosion->resetSystem();

	CCCircleWave* wave = CCCircleWave::create(10.0f, 90.0f, 0.5f, false);
	wave->setColor(m_playerObject->getGlowColor1());
	wave->setPosition(m_playerObject->getPosition());
	this->addChild(wave, 0);

	this->resetPlayer();
}

bool MenuGameLayer::ccTouchBegan(CCTouch* pTouch, CCEvent* pEvent)
{
	CCPoint location = pTouch->getLocation();
	location = convertToNodeSpace(location);

	if (location.x > 50.0f && ccpDistance(m_playerObject->getPosition(), location) <= 30.0f)
	{
		if (!m_playerObject->isFlying() && !m_playerObject->getRollMode() && !m_playerObject->getRobotMode() && m_playerObject->getPlayerScale() == 1.0f)
		{
			if (m_playerObject->getCurrentIcon() == 55)
				GameManager::sharedState()->reportAchievementWithID("geometry.ach.secret11", 100, false);
			else if (m_playerObject->getCurrentIcon() == 50)
				GameManager::sharedState()->reportAchievementWithID("geometry.ach.secret12", 100, false);
		}
		destroyPlayer();
	}

	return true;
}

void MenuGameLayer::ccTouchMoved(CCTouch* pTouch, CCEvent* pEvent)
{
}

void MenuGameLayer::ccTouchEnded(CCTouch* pTouch, CCEvent* pEvent)
{
}

void MenuGameLayer::ccTouchCancelled(CCTouch* pTouch, CCEvent* pEvent)
{
	this->ccTouchEnded(pTouch, pEvent);
}

void MenuGameLayer::registerWithTouchDispatcher()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, 0, true);
}

void MenuGameLayer::tryJump(float dt)
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	float jumpChance = m_playerDestroyed ? 0.4f : 0.2f;

	if (m_playerObject->getFlyMode())
	{
		bool belowCeiling = m_playerObject->getPosition().y < CCDirector::sharedDirector()->getScreenBottom() + 90.0f + 15.0f + 100.0f;
		jumpChance = belowCeiling ? 0.3f : 0.0f;
	}
	else if (m_playerObject->getRollMode())
	{
		jumpChance = -1.0f;
	}
	else if (m_playerObject->getBirdMode())
	{
		bool belowCeiling = m_playerObject->getPosition().y < CCDirector::sharedDirector()->getScreenBottom() + 90.0f + 15.0f + 200.0f;
		jumpChance = belowCeiling ? 0.4f : 0.0f;
	}
	else if (m_playerObject->getDartMode())
	{
		if (m_playerObject->getPosition().y < CCDirector::sharedDirector()->getScreenBottom() + 90.0f + 75.0f)
			jumpChance = 1.0f;
		else
			jumpChance = (winSize.height - 75.0f < m_playerObject->getPosition().y) ? 0.0f : 0.5f;
	}

	if (CCRANDOM_0_1() <= jumpChance
		&& (m_playerObject->getOnGround() || m_playerObject->isFlying()))
	{
		m_playerObject->pushButton(PlayerButton::Jump);
	}
	else
	{
		m_playerObject->releaseButton(PlayerButton::Jump);
	}
}
