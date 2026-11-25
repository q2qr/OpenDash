#include "GJGroundLayer.h"
#include <cmath>
USING_NS_CC;

// 1.3 @0x181800
GJGroundLayer::~GJGroundLayer()
{
}

// 1.3 @0x181e10
GJGroundLayer* GJGroundLayer::create()
{
	GJGroundLayer *pRet = new GJGroundLayer();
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

// 1.3 @0x181a50
bool GJGroundLayer::init()
{
	if (!CCLayer::init())
		return false;

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_groundSprite = CCSprite::create("groundSquare_001.png");

	ccTexParams texParams = { GL_LINEAR, GL_LINEAR, GL_REPEAT, GL_REPEAT };
	m_groundSprite->getTexture()->setTexParameters(&texParams);

	this->addChild(m_groundSprite, 2);
	m_groundSprite->setAnchorPoint(ccp(0.0f, 1.0f));
	// 1.3 binary: cocos2d-x 2.0.1 CCDirector::m_pobOpenGLView->getScreenScaleFactorMax() / getScreenScaleFactor()
	m_groundSprite->setScale(CCDirector::sharedDirector()->getScreenScaleFactorMax() / CCDirector::sharedDirector()->getScreenScaleFactor());
	m_groundSprite->setColor(ccc3(0, 102, 255));

	CCRect gTexRect = m_groundSprite->getTextureRect();
	m_groundWidth = gTexRect.size.width * m_groundSprite->getScale();
	int gBalancer = ceil(winSize.width / gTexRect.size.width) + 1.0;
	gTexRect.size.width = gBalancer * gTexRect.size.width;
	m_groundSprite->setTextureRect(gTexRect);
	m_groundSprite->setPosition(ccp(0.0f, 90.0f));

	CCSprite* line = CCSprite::createWithSpriteFrameName("floorLine_001.png");
	this->addChild(line, 3);
	line->setPosition(ccp(winSize.width * 0.5f, 90.0f));
	ccBlendFunc lBlendFunc = { GL_SRC_ALPHA, GL_ONE };
	line->setBlendFunc(lBlendFunc);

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

	return true;
}

// 1.3 @0x181884
void GJGroundLayer::fadeInGround(float duration)
{
	CCArray* children = getChildren();
	for (unsigned int i = 0; i < children->count(); ++i)
	{
		CCSprite* child = (CCSprite*)children->objectAtIndex(i);
		child->setOpacity(0);
		GLubyte opacity = child->getTag() ? 255 : 100;
		child->runAction(CCFadeTo::create(duration, opacity));
	}
}

// 1.3 @0x181844 (the duration argument is unused, it always fades over 0.4s)
void GJGroundLayer::fadeOutGround(float duration)
{
	CCArray* children = getChildren();
	for (unsigned int i = 0; i < children->count(); ++i)
	{
		CCSprite* child = (CCSprite*)children->objectAtIndex(i);
		child->stopAllActions();
		child->runAction(CCFadeTo::create(0.4f, 0));
	}
}

// 1.3 @0x1817e8
void GJGroundLayer::draw()
{

}

// 1.3 @0x1818e8
void GJGroundLayer::showGround()
{
	CCArray* children = getChildren();
	for (unsigned int i = 0; i < children->count(); ++i)
	{
		CCSprite* child = (CCSprite*)children->objectAtIndex(i);
		child->setOpacity(child->getTag() ? 255 : 100);
	}
}
