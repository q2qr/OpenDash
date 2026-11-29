#include "CCCircleWave.h"
USING_NS_CC;

CCCircleWave::CCCircleWave()
{
	m_target = NULL;
	m_width = 0;
	m_radius = 0;
	m_opacity = 0;
	m_circleMode = CircleMode::Filled;
	m_lineWidth = 0;
	m_opacityMod = 0;
	m_blendAdditive = false;
	m_delegate = NULL;
}

CCCircleWave::~CCCircleWave()
{
	CC_SAFE_RELEASE(m_target);
}

CCCircleWave* CCCircleWave::create(float startRadius, float endRadius, float duration, bool fadeIn)
{
	return CCCircleWave::create(startRadius, endRadius, duration, fadeIn, true);
}

CCCircleWave* CCCircleWave::create(float startRadius, float endRadius, float duration, bool fadeIn, bool easeOut)
{
	CCCircleWave* pRet = new CCCircleWave();

	if (pRet && pRet->init(startRadius, endRadius, duration, fadeIn, easeOut)) {
		pRet->autorelease();
		return pRet;
	}

	CC_SAFE_DELETE(pRet);
	return NULL;
}

bool CCCircleWave::init(float startRadius, float endRadius, float duration, bool fadeIn, bool easeOut)
{
	baseSetup(startRadius);

	CCFiniteTimeAction* action;
	if (!fadeIn) {
		CCActionInterval* radiusTween = CCActionTween::create(duration, "radius", m_radius, endRadius);
		CCActionInterval* opacityTween;
		if (easeOut) {
			radiusTween = CCEaseOut::create(radiusTween, 2.0f);
			opacityTween = CCEaseOut::create(CCActionTween::create(duration, "opacity", m_opacity, 0), 2.0f);
		}
		else {
			opacityTween = CCActionTween::create(duration, "opacity", m_opacity, 0);
		}

		action = CCSequence::create(
			CCSpawn::create(radiusTween, opacityTween, NULL),
			CCCallFunc::create(this, callfunc_selector(CCCircleWave::removeMeAndCleanup)),
			NULL);
	}
	else {
		m_opacity = 0;
		CCActionTween* radiusTween = CCActionTween::create(duration, "radius", m_radius, endRadius);
		CCActionTween* fadeInTween = CCActionTween::create(duration * 0.5f, "opacity", m_opacity, 255);
		CCActionTween* fadeOutTween = CCActionTween::create(duration * 0.5f, "opacity", 255, 0);

		action = CCSpawn::create(
			radiusTween,
			CCSequence::create(fadeInTween, fadeOutTween, CCCallFunc::create(this, callfunc_selector(CCCircleWave::removeMeAndCleanup)), NULL),
			NULL);
	}

	CCDirector::sharedDirector()->getActionManager()->addAction(action, this, false);
	return true;
}

void CCCircleWave::baseSetup(float radius)
{
	m_radius = radius;
	m_opacity = 255;
	m_opacityMod = 1.0f;
	m_color = ccc3(255, 255, 255);
	m_circleMode = CircleMode::Filled;
	m_lineWidth = 2;
	m_target = NULL;
	m_blendAdditive = true;
}

void CCCircleWave::draw()
{
	if (m_blendAdditive)
		ccGLBlendFunc(GL_SRC_ALPHA, GL_ONE);

	float lineWidth = 1.0f;
	glGetFloatv(GL_LINE_WIDTH, &lineWidth);
	if ((float)m_lineWidth != lineWidth)
		glLineWidth((float)m_lineWidth);

	float opacity = m_opacity * m_opacityMod;
	GLubyte alpha = opacity > 0 ? (opacity < 255 ? (GLubyte)opacity : 255) : 0;
	ccDrawColor4B(m_color.r, m_color.g, m_color.b, alpha);

	unsigned int segments;
	if (10.0f > m_radius)
		segments = 10;
	else if (20.0f > m_radius)
		segments = 15;
	else if (40.0f > m_radius)
		segments = 20;
	else
		segments = 200.0f > m_radius ? 30 : 50;
	if (m_circleMode == CircleMode::Filled) {
		ccDrawFilledCircle(m_position, m_radius, 0, segments);
	}
	else {
		ccDrawCircle(m_position, m_radius, 0, segments, false);
	}

	if (m_blendAdditive)
		ccGLBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
}

void CCCircleWave::followObject(CCNode* target, bool onlyOnce)
{
	CC_SAFE_RELEASE(m_target);
	m_target = target;
	target->retain();

	unschedule(schedule_selector(CCCircleWave::updatePosition));
	if (!onlyOnce)
		schedule(schedule_selector(CCCircleWave::updatePosition));

	setPosition(m_target->getPosition());
}

void CCCircleWave::updatePosition(float dt)
{
	if (m_target)
		setPosition(m_target->getPosition());
}

void CCCircleWave::removeMeAndCleanup()
{
	if (m_delegate)
		m_delegate->circleWaveWillBeRemoved(this);
	CCNode::removeMeAndCleanup();
}

void CCCircleWave::updateTweenAction(float value, const char* key)
{
	if (std::string(key) == std::string("opacity"))
		m_opacity = value;
	else if (std::string(key) == std::string("radius"))
		m_radius = value;

	if (m_target)
		setPosition(m_target->getPosition());
}
