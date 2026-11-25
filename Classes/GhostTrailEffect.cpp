#include "GhostTrailEffect.h"
USING_NS_CC;

// @0x1928a0
GhostTrailEffect::~GhostTrailEffect()
{
}

// @0x192910
GhostTrailEffect* GhostTrailEffect::create()
{
	GhostTrailEffect* pRet = new GhostTrailEffect();
	if (pRet->init()) {
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

// @0x1923b0
bool GhostTrailEffect::init()
{
	setVisible(false);
	m_ghostColor = ccc3(255, 255, 255);
	m_blendFunc.src = GL_ONE;
	m_blendFunc.dst = GL_ONE_MINUS_SRC_ALPHA;
	m_startAlpha = 255.0f;
	return true;
}

// @0x192430
void GhostTrailEffect::draw()
{
}

// @0x1929f0
void GhostTrailEffect::runWithTarget(CCSprite* target, float snapshotInterval, float fadeTime, float duration, float targetScale, bool fadeIn)
{
	m_target = target;
	m_fadeTime = fadeTime;
	m_snapshotInterval = snapshotInterval;
	m_fadeIn = fadeIn;
	m_targetScale = MAX(targetScale, 0.1f);

	schedule(schedule_selector(GhostTrailEffect::trailSnapshot), snapshotInterval);

	if (duration > 0.0f) {
		runAction(CCSequence::create(
			CCDelayTime::create(duration),
			CCCallFunc::create(this, callfunc_selector(GhostTrailEffect::stopTrail)),
			nullptr));
	}
}

// 1.3 @0x13454c GhostTrailEffect::trailSnapshot()
void GhostTrailEffect::trailSnapshot(float dt)
{
	CCSprite* posTarget = m_posTarget ? m_posTarget : m_target;

	// 1.3 binary: cocos2d-x 2.0.1 CCSprite::create(CCTexture2D*)
	CCSprite* ghost = CCSprite::createWithTexture(m_target->getTexture());
	if (m_target->displayFrame())
		ghost->setDisplayFrame(m_target->displayFrame());
	ghost->setBlendFunc(m_blendFunc);
	ghost->setPosition(posTarget->getPosition());
	ghost->setFlipX(posTarget->isFlipX());
	ghost->setFlipY(posTarget->isFlipY());
	ghost->setRotation(posTarget->getRotation());
	ghost->setColor(m_ghostColor);
	ghost->setScale(m_target->getScale());

	CCNode* parent = m_pTarget ? m_pTarget : posTarget->getParent();
	parent->addChild(ghost, posTarget->getZOrder() - 1);

	if (!m_fadeIn) {
		ghost->setOpacity((GLubyte)(int)m_startAlpha);
		ghost->runAction(CCSequence::create(
			CCFadeTo::create(m_fadeTime, 0),
			CCCallFunc::create(ghost, callfunc_selector(CCNode::removeMeAndCleanup)),
			nullptr));
		if (m_targetScale != 1.0f)
			ghost->runAction(CCScaleTo::create(m_fadeTime, ghost->getScale() * m_targetScale));
	} else {
		ghost->setOpacity(0);
		ghost->setScale(m_targetScale);
		ghost->runAction(CCSequence::create(
			CCFadeTo::create(m_fadeTime * 0.5f, (GLubyte)(int)m_startAlpha),
			CCFadeTo::create(m_fadeTime * 0.5f, 0),
			CCCallFunc::create(ghost, callfunc_selector(CCNode::removeMeAndCleanup)),
			nullptr));
		if (m_targetScale != 1.0f) {
			ghost->runAction(CCSequence::create(
				CCScaleTo::create(m_fadeTime * 0.5f, 1.0f),
				CCScaleTo::create(m_fadeTime * 0.5f, m_targetScale),
				nullptr));
		}
	}
}

// @0x192440
void GhostTrailEffect::stopTrail()
{
	if (m_delegate)
		m_delegate->unknownTrailCallback(this);
	unscheduleAllSelectors();
	stopAllActions();
	removeMeAndCleanup();
}

// @0x192ae0
void GhostTrailEffect::doBlendAdditive()
{
	m_blendFunc.src = GL_SRC_ALPHA;
	m_blendFunc.dst = GL_ONE;
}
