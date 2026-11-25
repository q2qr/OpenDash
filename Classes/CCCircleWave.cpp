#include "CCCircleWave.h"
USING_NS_CC;

// 1.3 @0x134b98
CCCircleWave::~CCCircleWave()
{
	CC_SAFE_RELEASE(m_target);
}

// 1.3 @0x1351a4
CCCircleWave* CCCircleWave::create(float startRadius, float endRadius, float duration, bool fadeIn)
{
	CCCircleWave* pRet = new CCCircleWave();

	if (pRet && pRet->init(startRadius, endRadius, duration, fadeIn)) {
		pRet->autorelease();
		return pRet;
	}

	CC_SAFE_DELETE(pRet);
	return NULL;
}

// 1.3 @0x135078
bool CCCircleWave::init(float startRadius, float endRadius, float duration, bool fadeIn)
{
	baseSetup(startRadius);

	CCFiniteTimeAction* action;
	if (!fadeIn) {
		CCActionInterval* radiusTween = CCEaseOut::create(CCActionTween::create(duration, "radius", m_radius, endRadius), 2.0f);
		CCActionInterval* opacityTween = CCEaseOut::create(CCActionTween::create(duration, "opacity", m_opacity, 0), 2.0f);

		action = CCSequence::create(
			CCSpawn::create(radiusTween, opacityTween, NULL),
			CCCallFunc::create(this, callfunc_selector(CCNode::removeMeAndCleanup)),
			NULL);
	}
	else {
		m_opacity = 0;
		CCActionTween* radiusTween = CCActionTween::create(duration, "radius", m_radius, endRadius);
		CCActionTween* fadeInTween = CCActionTween::create(duration * 0.5f, "opacity", m_opacity, 255);
		CCActionTween* fadeOutTween = CCActionTween::create(duration * 0.5f, "opacity", 255, 0);

		action = CCSpawn::create(
			radiusTween,
			CCSequence::create(fadeInTween, fadeOutTween, CCCallFunc::create(this, callfunc_selector(CCNode::removeMeAndCleanup)), NULL),
			NULL);
	}

	CCDirector::sharedDirector()->getActionManager()->addAction(action, this, false);
	return true;
}

// 1.3 @0x134a70
void CCCircleWave::baseSetup(float radius)
{
	m_radius = radius;
	m_opacity = 255;
	m_opacityMod = 1.0f;
	m_color = ccc3(255, 255, 255);
	m_circleMode = CircleMode::Filled;
	m_lineWidth = 2;
	m_target = NULL;
}

// 1.3 @0x134f4c
void CCCircleWave::draw()
{
	// 1.3 binary: glBlendFunc (raw GL); ccGLBlendFunc keeps the 2.2.3 engine's blend state cache in sync
	ccGLBlendFunc(GL_SRC_ALPHA, GL_ONE);

	glLineWidth((float)m_lineWidth);

	float opacity = m_opacity * m_opacityMod;
	GLubyte alpha = opacity > 0 ? (opacity < 255 ? (GLubyte)opacity : 255) : 0;
	ccDrawColor4B(m_color.r, m_color.g, m_color.b, alpha);

	unsigned int segments = m_radius > 200 ? 60 : 30;
	if (m_circleMode == CircleMode::Filled) {
		ccDrawFilledCircle(m_position, m_radius, 0, segments);
	}
	else {
		ccDrawCircle(m_position, m_radius, 0, segments, false);
	}

	// 1.3 binary: glBlendFunc (raw GL)
	ccGLBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
}

// 1.3 @0x135024
void CCCircleWave::followObject(CCNode* target)
{
	if (m_target) {
		m_target->release();
		m_target = NULL;
	}
	m_target = target;
	target->retain();

	unschedule(schedule_selector(CCCircleWave::updatePosition));
	schedule(schedule_selector(CCCircleWave::updatePosition));
}

// 1.3 @0x134ad8
void CCCircleWave::updatePosition(float dt)
{
	if (m_target)
		setPosition(m_target->getPosition());
}

// 1.3 @0x1352ec
void CCCircleWave::updateTweenAction(float value, const char* key)
{
	if (std::string(key) == std::string("opacity"))
		m_opacity = value;
	else if (std::string(key) == std::string("radius"))
		m_radius = value;

	if (m_target)
		setPosition(m_target->getPosition());
}
