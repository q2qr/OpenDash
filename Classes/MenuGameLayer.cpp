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
	m_groundSprite = nullptr;
	m_groundLayer = nullptr;
	m_groundSpeed = 0.0f;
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
    if ( !CCLayer::init() )
        return false;
    
	this->setTouchEnabled(true);
    
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

    // ground
    m_groundLayer = CCLayer::create();
    this->addChild(m_groundLayer, 3);

	m_bgSprite = CCSprite::create(GameManager::sharedState()->getBGTexture(GameManager::sharedState()->getLoadedBGIdx()));
    ccTexParams bgTexParams = {GL_LINEAR, GL_LINEAR, GL_REPEAT, GL_REPEAT};
    m_bgSprite->getTexture()->setTexParameters(&bgTexParams);
    this->addChild(m_bgSprite, -1);
    m_bgSprite->setAnchorPoint(ccp(0, 0));
	m_bgSprite->setScale(AppDelegate::get()->bgScale());

	ccColor3B color1 = ccc3(0, 102, 255);
	color1 = this->getBGColor(0);
	m_colorIdx++;
	m_bgSprite->setColor(color1);
    
	CCRect bgTexRect = m_bgSprite->getTextureRect();
	m_bgSpeed = bgTexRect.size.width * m_bgSprite->getScale();
	bgTexRect.size.width = bgTexRect.size.width * 2.0f;
	m_bgSprite->setTextureRect(bgTexRect);
    
#pragma region Ground
	char const* gIdx = GameManager::sharedState()->getGTexture(GameManager::sharedState()->getLoadedGIdx());
	m_groundSprite = CCSprite::create(gIdx);
	ccTexParams gTexParams = { GL_LINEAR, GL_LINEAR, GL_REPEAT, GL_REPEAT };
    m_groundSprite->getTexture()->setTexParameters(&gTexParams);
    m_groundLayer->addChild(m_groundSprite, 2);
    m_groundSprite->setAnchorPoint(ccp(0, 1));
	m_groundSprite->setScale(CCDirector::sharedDirector()->getScreenScaleFactorMax());
	m_groundSprite->setColor(ccc3(color1.r * 0.8f, color1.g * 0.8f, color1.b * 0.8f));

	CCRect gTexRect = m_groundSprite->getTextureRect();
	m_groundSpeed = gTexRect.size.width * m_groundSprite->getScale();
	int gBalancer = ceil(winSize.width / gTexRect.size.width) + 1.0;
	gTexRect.size.width = gBalancer * gTexRect.size.width;
	m_groundSprite->setTextureRect(gTexRect);
	m_groundSprite->setPosition(ccp(0.0f, CCDirector::sharedDirector()->getScreenBottom() + 90.0f));
    
    CCSprite* lineSprite = CCSprite::createWithSpriteFrameName("floorLine_001.png");
    m_groundLayer->addChild(lineSprite, 3);
	lineSprite->setPosition(ccp(winSize.width * 0.5f, CCDirector::sharedDirector()->getScreenBottom() + 90.0f));
	ccBlendFunc lineBlendFunc = { GL_SRC_ALPHA, GL_ONE };
	lineSprite->setBlendFunc(lineBlendFunc);
	lineSprite->setOpacity(200);

    CCSprite* leftShadow = CCSprite::createWithSpriteFrameName("groundSquareShadow_001.png");
    leftShadow->setAnchorPoint(ccp(0.0f, 1.0f));
	leftShadow->setPosition(ccp(CCDirector::sharedDirector()->getScreenLeft() - 1.0f, CCDirector::sharedDirector()->getScreenBottom() + 90.0f));
    m_groundLayer->addChild(leftShadow, 3);
    
    CCSprite* rightShadow = CCSprite::createWithSpriteFrameName("groundSquareShadow_001.png");
    rightShadow->setAnchorPoint(ccp(1.0f, 1.0f));
	rightShadow->setPosition(ccp(CCDirector::sharedDirector()->getScreenRight() + 1.0f, CCDirector::sharedDirector()->getScreenBottom() + 90.0f));
    m_groundLayer->addChild(rightShadow, 3);
    rightShadow->setFlipX(true);

    leftShadow->setOpacity(100);
    rightShadow->setOpacity(100);

	leftShadow->setScaleX(0.7f);
	rightShadow->setScaleX(0.7f);
	
	ccBlendFunc sBlendFunc = { GL_DST_COLOR, GL_ONE_MINUS_SRC_ALPHA };
	leftShadow->setBlendFunc(sBlendFunc);
    rightShadow->setBlendFunc(sBlendFunc);
#pragma endregion

#pragma region Player
	float cube = ceilf(CCRANDOM_0_1() * 47.0f);
	float ship = ceilf(CCRANDOM_0_1() * 17.0f);

	int tmpStreak = GameManager::sharedState()->getPlayerStreak();
	GameManager::sharedState()->setPlayerStreak(1);
	m_playerObject = PlayerObject::create((int)(cube + 1.0f), (int)(ship + 1.0f), this);
	this->addChild(m_playerObject, 0);
	m_playerObject->addAllParticles();

	m_playerObject->setPosition(ccp(0.0f, 105.0f));

	m_playerObject->setColor(GameManager::sharedState()->colorForIdx(CCRANDOM_0_1() * 24.0f));
	m_playerObject->setSecondColor(GameManager::sharedState()->colorForIdx(CCRANDOM_0_1() * 24.0f));
	m_playerObject->updateGlowColor();
	m_playerObject->setAudioScale(0.5f);

	GameManager::sharedState()->setPlayerStreak(tmpStreak);
#pragma endregion

    scheduleUpdate();
	this->schedule(schedule_selector(MenuGameLayer::tryJump), 0.25f);
	this->schedule(schedule_selector(MenuGameLayer::updateColor), 5.0f);
	this->updateColor(0.0f);
    
    return true;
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
	ccColor3B color = this->getBGColor(m_colorIdx);
	m_colorIdx++;

	m_bgSprite->stopAllActions();
	m_bgSprite->runAction(CCTintTo::create(4.0f, color.r, color.g, color.b));

	m_groundSprite->stopAllActions();
	m_groundSprite->runAction(CCTintTo::create(4.0f, color.r * 0.8f, color.g * 0.8f, color.b * 0.8f));
}

void MenuGameLayer::update(float delta)
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	float step = delta * 60.0f;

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
		this->resetPlayer();

	m_backgroundPosition = ccp(m_backgroundPosition.x + (step * 5.77f) * 0.9f, 0.0f);
	CCPoint newBGPos = ccp(-m_backgroundPosition.x * 0.1f, -m_backgroundPosition.y * 0.1f);
	while (newBGPos.x < -m_bgSpeed)
		newBGPos.x += m_bgSpeed;
	m_bgSprite->setPosition(newBGPos);

	CCPoint groundPos = ccp(-m_backgroundPosition.x, CCDirector::sharedDirector()->getScreenBottom() + 90.0f);
	while (groundPos.x < -m_groundSpeed)
		groundPos.x += m_groundSpeed;
	m_groundSprite->setPosition(groundPos);
}

void MenuGameLayer::resetPlayer()
{
	m_playerObject->deactivateStreak();
	m_playerObject->deactivateParticle();

	m_playerObject->setPosition(ccp(-100.0f - (CCRANDOM_0_1() * 5.0f * 100.0f), m_playerObject->getPosition().y));
	m_playerObject->resetAllParticles();
	m_playerObject->togglePlayerScale(false);

	m_playerObject->setColor(GameManager::sharedState()->colorForIdx((int)(CCRANDOM_0_1() * 24.0f)));
	m_playerObject->setSecondColor(GameManager::sharedState()->colorForIdx((int)(CCRANDOM_0_1() * 24.0f)));

	m_playerObject->updatePlayerFrame((int)roundf(CCRANDOM_0_1() * 48.0f));
	m_playerObject->update(0);

	// one random value for the whole chain
	float mode = CCRANDOM_0_1();
	if (mode < 0.2f && !m_playerObject->getFlyMode())
	{
		m_playerObject->toggleFlyMode(true);
		m_playerObject->updatePlayerShipFrame((int)roundf(CCRANDOM_0_1() * 18.0f));
	}
	else if (mode < 0.4f && !m_playerObject->getRollMode())
	{
		m_playerObject->releaseButton(PlayerButton::Jump);
		m_playerObject->toggleRollMode(true);
		if (m_playerObject->getScale() == 1.0f)
			m_playerObject->updatePlayerRollFrame((int)roundf(CCRANDOM_0_1() * 10.0f));
	}
	else if (mode < 0.6f && !m_playerObject->getBirdMode())
	{
		m_playerObject->toggleBirdMode(true);
		m_playerObject->updatePlayerBirdFrame((int)roundf(CCRANDOM_0_1() * 10.0f));
	}
	else if (mode < 0.7f && !m_playerObject->getDartMode())
	{
		m_playerObject->toggleDartMode(true);
		m_playerObject->updatePlayerDartFrame((int)roundf(CCRANDOM_0_1() * 10.0f));
	}
	else
	{
		m_playerObject->toggleFlyMode(false);
		m_playerObject->toggleRollMode(false);
		m_playerObject->toggleBirdMode(false);
		m_playerObject->toggleDartMode(false);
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
	location = this->convertToNodeSpace(location);

	if (location.x > 50.0f && ccpDistance(m_playerObject->getPosition(), location) <= 30.0f)
		this->destroyPlayer();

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
