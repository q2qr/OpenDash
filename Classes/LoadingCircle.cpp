#include "LoadingCircle.h"
USING_NS_CC;

LoadingCircle::LoadingCircle()
{
	m_circle = NULL;
	m_targetScene = NULL;
	m_darkOverlay = false;
}

bool LoadingCircle::init()
{
	if (!CCLayerColor::initWithColor(ccc4(0, 0, 0, 0)))
		return false;

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_circle = CCSprite::create("loadingCircle.png");
	m_circle->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f));
	ccBlendFunc blendFunc = { GL_SRC_ALPHA, GL_ONE };
	m_circle->setBlendFunc(blendFunc);
	addChild(m_circle);

	return true;
}

void LoadingCircle::show()
{
	CCNode* parent = CCDirector::sharedDirector()->getRunningScene();
	if (m_targetScene)
		parent = m_targetScene;
	parent->addChild(this, 105);

	if (m_darkOverlay)
	{
		setOpacity(0);
		CCFadeTo* fade = CCFadeTo::create(0.4f, 150);
		fade->setTag(1);
		runAction(fade);
	}

	m_circle->runAction(CCRepeatForever::create(CCRotateBy::create(1.0f, 360.0f)));
	m_circle->setOpacity(0);
	CCFadeTo* fade = CCFadeTo::create(0.4f, 200);
	fade->setTag(0);
	m_circle->runAction(fade);
}

void LoadingCircle::fadeAndRemove()
{
	m_circle->stopActionByTag(0);
	m_circle->runAction(CCSequence::create(
		CCFadeTo::create(0.3f, 0),
		CCCallFunc::create(this, callfunc_selector(LoadingCircle::removeMeAndCleanup)),
		NULL));

	if (m_darkOverlay)
	{
		stopActionByTag(1);
		runAction(CCFadeTo::create(0.3f, 0));
	}
}

void LoadingCircle::draw()
{
	if (m_darkOverlay)
		CCLayerColor::draw();
}

void LoadingCircle::registerWithTouchDispatcher()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, -2147483647, true);
}

bool LoadingCircle::ccTouchBegan(CCTouch* touch, CCEvent* event)
{
	return true;
}

void LoadingCircle::ccTouchMoved(CCTouch* touch, CCEvent* event)
{
}

void LoadingCircle::ccTouchEnded(CCTouch* touch, CCEvent* event)
{
}

void LoadingCircle::ccTouchCancelled(CCTouch* touch, CCEvent* event)
{
}
