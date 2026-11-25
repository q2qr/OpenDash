#include "CCLightStrip.h"
USING_NS_CC;

CCLightStrip::CCLightStrip()
{
	m_fromWidth = 0;
	m_toWidth = 0;
	m_toHeight = 0;
	m_duration = 0;
	m_opacity = 0;
	m_width = 0;
	m_height = 0;
}

CCLightStrip* CCLightStrip::create(float fromWidth, float toWidth, float toHeight, float duration, float delay)
{
	CCLightStrip* pRet = new CCLightStrip();
	if (pRet && pRet->init(fromWidth, toWidth, toHeight, duration, delay)) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

bool CCLightStrip::init(float fromWidth, float toWidth, float toHeight, float duration, float delay)
{
	m_fromWidth = fromWidth;
	m_width = fromWidth;
	m_toWidth = toWidth;
	m_toHeight = toHeight;
	m_duration = duration;
	m_height = 1.0f;
	m_opacity = 255.0f;
	this->setVisible(false);

	CCDelayTime* delayAction = CCDelayTime::create(delay);
	CCShow* show = CCShow::create();
	CCEaseOut* height = CCEaseOut::create(CCActionTween::create(duration, "height", m_height, toHeight), 2.0f);
	CCEaseOut* width = CCEaseOut::create(CCActionTween::create(duration, "width", m_width, m_toWidth), 2.0f);
	CCSequence* seq = CCSequence::create(delayAction, show, CCSpawn::create(height, width, NULL), NULL);
	CCDirector::sharedDirector()->getActionManager()->addAction(seq, this, false);
	return true;
}

void CCLightStrip::draw()
{
	if (!this->isVisible())
		return;

	// 1.3 binary: glBlendFunc (both calls); kept on ccGLBlendFunc so the 2.2.3 GL state cache stays in sync
	ccGLBlendFunc(GL_SRC_ALPHA, GL_ONE);
	ccDrawColor4B(m_color.r, m_color.g, m_color.b, static_cast<GLubyte>(static_cast<int>(m_opacity)));

	float baseWidth = (m_width - m_fromWidth) * 0.25f + m_fromWidth;
	CCPoint vertices[4] = {
		CCPoint(-baseWidth * 0.5f, 0.0f),
		CCPoint(baseWidth * 0.5f, 0.0f),
		CCPoint(m_width * 0.5f, m_height),
		CCPoint(-m_width * 0.5f, m_height)
	};
	ccDrawSolidPoly(vertices, 4, ccc4f(m_color.r / 255.0f, m_color.g / 255.0f, m_color.b / 255.0f, m_opacity / 255.0f));

	ccGLBlendFunc(CC_BLEND_SRC, CC_BLEND_DST);
}

void CCLightStrip::updateTweenAction(float value, const char* key)
{
	if (std::string(key) == std::string("height"))
		m_height = value;
	else if (std::string(key) == std::string("width"))
		m_width = value;
	else if (std::string(key) == std::string("opacity"))
		m_opacity = value;
}
