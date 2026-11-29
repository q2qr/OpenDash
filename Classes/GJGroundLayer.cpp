#include "GJGroundLayer.h"
#include "GameManager.h"
#include <cmath>
USING_NS_CC;

GJGroundLayer::GJGroundLayer()
{
	m_groundWidth = 0.0f;
	m_groundSprite = NULL;
	m_line = NULL;
	m_isActive = false;
}

GJGroundLayer::~GJGroundLayer()
{
}

GJGroundLayer* GJGroundLayer::create(int gID)
{
	GJGroundLayer *pRet = new GJGroundLayer();
	if (pRet && pRet->init(gID))
	{
		pRet->autorelease();
		return pRet;
	}
	else
	{
		delete pRet;
		pRet = NULL;
		return NULL;
	}
}

bool GJGroundLayer::init(int gID)
{
	if (!CCLayer::init())
    	return false;

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_groundSprite = CCSprite::create(GameManager::sharedState()->getGTexture(gID));
    
    ccTexParams texParams = { GL_LINEAR, GL_LINEAR, GL_REPEAT, GL_REPEAT };
    m_groundSprite->getTexture()->setTexParameters(&texParams);
    
    this->addChild(m_groundSprite, 2);
	m_groundSprite->setAnchorPoint(ccp(0.0f, 1.0f));
	m_groundSprite->setColor(ccc3(0, 102, 255));
	ccBlendFunc gBlendFunc = { GL_ONE, GL_ZERO };
	m_groundSprite->setBlendFunc(gBlendFunc);

	CCRect gTexRect = m_groundSprite->getTextureRect();
	m_groundWidth = gTexRect.size.width * m_groundSprite->getScale();
	int gBalancer = ceil(winSize.width / gTexRect.size.width) + 1.0;
	gTexRect.size.width = gBalancer * gTexRect.size.width;
	m_groundSprite->setTextureRect(gTexRect);
    m_groundSprite->setPosition(ccp(0.0f, 90.0f));

	m_line = CCSprite::createWithSpriteFrameName("floorLine_001.png");
	this->addChild(m_line, 3);
	m_line->setPosition(ccp(winSize.width * 0.5f, 90.5f));
	m_line->setAnchorPoint(ccp(0.5f, 1.0f));
	ccBlendFunc lBlendFunc = { GL_SRC_ALPHA, GL_ONE };
	m_line->setBlendFunc(lBlendFunc);
	m_line->setTag(1);
	m_line->setColor(ccGREEN);
    
    CCSprite* leftShadow = CCSprite::createWithSpriteFrameName("groundSquareShadow_001.png");
    leftShadow->setAnchorPoint(ccp(0.0f, 1.0f));
	leftShadow->setPosition(ccp(CCDirector::sharedDirector()->getScreenLeft() - 1.0f, 90.0f));
    this->addChild(leftShadow, 3);
    leftShadow->setTag(0);
    
    CCSprite* rightShadow = CCSprite::createWithSpriteFrameName("groundSquareShadow_001.png");
    rightShadow->setAnchorPoint(ccp(1.0f, 1.0f));
	rightShadow->setPosition(ccp(CCDirector::sharedDirector()->getScreenRight() + 1.0f, 90.0f));
    this->addChild(rightShadow, 3);
    rightShadow->setFlipX(true);
	rightShadow->setTag(0);

    leftShadow->setOpacity(100);
    rightShadow->setOpacity(100);
	
	leftShadow->setScaleX(0.7f);
	rightShadow->setScaleX(0.7f);

	ccBlendFunc sBlendFunc = { GL_DST_COLOR, GL_ONE_MINUS_SRC_ALPHA };
	leftShadow->setBlendFunc(sBlendFunc);
	rightShadow->setBlendFunc(sBlendFunc);
    
    m_isActive = false;
    
    return true;
}

// @0x284230 (1.8 no longer fades the children)
void GJGroundLayer::fadeInGround(float duration)
{
	this->stopActionByTag(2);

	CCAction* seq = CCSequence::create(
		CCDelayTime::create(duration),
		CCCallFunc::create(this, callfunc_selector(GJGroundLayer::fadeInFinished)),
		NULL
	);
	seq->setTag(2);
	this->runAction(seq);
}

void GJGroundLayer::fadeInFinished()
{
	m_isActive = true;
}

// @0x284130 (1.8: only clears the flag)
void GJGroundLayer::fadeOutGround(float duration)
{
	m_isActive = false;
}


void GJGroundLayer::draw()
{

}

// @0x284120
void GJGroundLayer::showGround()
{
	m_isActive = true;
}

// @0x284ad0
void GJGroundLayer::deactivateGround()
{
	this->stopAllActions();
	m_isActive = false;
}

// GJFlyGroundLayer
GJFlyGroundLayer::~GJFlyGroundLayer()
{
}

GJFlyGroundLayer* GJFlyGroundLayer::create()
{
	GJFlyGroundLayer *pRet = new GJFlyGroundLayer();
	if (pRet && pRet->init())
	{
		pRet->autorelease();
		return pRet;
	}
	else
	{
		delete pRet;
		pRet = NULL;
		return NULL;
	}
}


bool GJFlyGroundLayer::init()
{
	if (!CCLayer::init())
		return false;

	m_isActive = false;
	return true;
}