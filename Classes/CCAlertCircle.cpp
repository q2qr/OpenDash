#include "CCAlertCircle.h"
#include <math.h>
#include "CCCircleAlert.h"
USING_NS_CC;

CCAlertCircle::~CCAlertCircle() {
	CC_SAFE_RELEASE(m_circle);
}

CCAlertCircle* CCAlertCircle::create() {
	CCAlertCircle* pRet = new CCAlertCircle();

	if (pRet && pRet->init()) {
		pRet->autorelease();
		return pRet;
	}

	CC_SAFE_DELETE(pRet);
	return NULL;
}

bool CCAlertCircle::init() {
	m_circle = CCCircleAlert::create(100, 0.1f, 0.9f);
	m_circle->retain();

	CCSequence* seq = CCSequence::create(
		CCDelayTime::create(0.9f),
		CCCallFunc::create(this, callfunc_selector(CCNode::removeMeAndCleanup)),
		NULL);
	CCDirector::sharedDirector()->getActionManager()->addAction(seq, this, false);

	return true;
}

void CCAlertCircle::draw() {
	ccGLBlendFunc(GL_SRC_ALPHA, GL_ONE);

	float lineWidth = 1.0f;
	glGetFloatv(GL_LINE_WIDTH, &lineWidth);
	if (lineWidth != 2.0f)
		glLineWidth(2.0f);

	ccDrawColor4B(m_circle->getColor().r, m_circle->getColor().g, m_circle->getColor().b, (GLubyte)m_circle->getOpacity());
	ccDrawCircle(CCPointZero, m_circle->getRadius(), 0, 30, false);

	ccGLBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
}

// 0x1c5930 (1.71: 0x193f90): a global helper compiled in this file, right after CCAlertCircle::create
float Slerp2D(float a, float b, float t)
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
