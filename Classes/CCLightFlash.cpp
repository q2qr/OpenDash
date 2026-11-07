#include "CCLightFlash.h"
#include "CCLightStrip.h"
USING_NS_CC;

CCLightFlash::CCLightFlash()
{
	m_lightStrips = NULL;
	m_flashLayer = NULL;
	m_showFlash = false;
	m_flashP = NULL;
	m_flashZ = 0;
}

CCLightFlash::~CCLightFlash()
{
	CC_SAFE_RELEASE(m_lightStrips);
}

CCLightFlash* CCLightFlash::create()
{
	CCLightFlash* pRet = new CCLightFlash();
	if (pRet && pRet->init()) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

bool CCLightFlash::init()
{
	return true;
}

void CCLightFlash::playEffect(CCPoint pos, ccColor3B color,
	float fromWidth, float fromWidthVar, float toWidth, float toWidthVar, float toHeight,
	float duration, float durationVar, float stripInterval, float stripDelay, float stripDelayVar,
	float rotation, float rotationVar, float opacity, float opacityVar,
	int stripCount, bool spreadRotation, bool showFlash, float flashDelay)
{
	m_lightStrips = CCArray::create();
	m_lightStrips->retain();
	m_showFlash = showFlash;

	// spreadRotation: hand out rotations from an evenly spaced pool instead of pure random
	CCArray* rotations = CCArray::create();
	float rotationStep = 0.0f;
	if (spreadRotation) {
		float minRotation = rotation - rotationVar;
		rotationStep = ((rotation + rotationVar) - minRotation) / static_cast<float>(stripCount);
		for (int i = 0; i < stripCount; i++)
			rotations->addObject(CCString::createWithFormat("%0.1f", i * rotationStep + minRotation));
	}

	float maxDelay = 0.0f;
	for (int i = 0; i < stripCount; i++) {
		float delay = i * stripInterval + stripDelay;
		delay = CCRANDOM_MINUS1_1() * stripDelayVar + delay;
		float stripDuration = CCRANDOM_MINUS1_1() * durationVar + duration;
		float stripToWidth = CCRANDOM_MINUS1_1() * toWidthVar + toWidth;
		float stripFromWidth = CCRANDOM_MINUS1_1() * fromWidthVar + fromWidth;

		CCLightStrip* strip = CCLightStrip::create(stripFromWidth, stripToWidth, toHeight, stripDuration, delay);
		this->addChild(strip, 1);
		strip->setPosition(pos);

		if (spreadRotation) {
			float random = CCRANDOM_0_1();
			unsigned int idx = static_cast<int>(random * rotations->count() - 1.0f);
			float baseRotation = static_cast<CCString*>(rotations->objectAtIndex(idx))->floatValue();
			rotations->removeObjectAtIndex(idx, true);
			strip->setRotation(CCRANDOM_0_1() * rotationStep + baseRotation);
		}
		else {
			strip->setRotation(CCRANDOM_MINUS1_1() * rotationVar + rotation);
		}

		strip->setOpacity(CCRANDOM_MINUS1_1() * opacityVar + opacity);
		strip->setColor(color);
		m_lightStrips->addObject(strip);
		maxDelay = MAX(delay, maxDelay);
	}

	this->runAction(CCSequence::create(
		CCDelayTime::create(maxDelay + flashDelay),
		CCCallFunc::create(this, callfunc_selector(CCLightFlash::showFlash)), NULL));
}

void CCLightFlash::showFlash()
{
	if (!m_showFlash) {
		this->fadeAndRemove();
		return;
	}

	if (!m_flashP)
		m_flashP = this;

	m_flashLayer = CCLayerColor::create(ccc4(255, 255, 255, 0));
	ccBlendFunc blendFunc = { GL_SRC_ALPHA, GL_ONE };
	m_flashLayer->setBlendFunc(blendFunc);
	m_flashP->addChild(m_flashLayer, m_flashZ);

	CCEaseIn* fadeIn = CCEaseIn::create(CCFadeIn::create(0.3f), 2.0f);
	CCCallFunc* removeLights = CCCallFunc::create(this, callfunc_selector(CCLightFlash::removeLights));
	CCDelayTime* delay = CCDelayTime::create(0.5f);
	CCEaseInOut* fadeOut = CCEaseInOut::create(CCFadeOut::create(1.5f), 2.0f);
	CCCallFunc* cleanup = CCCallFunc::create(this, callfunc_selector(CCLightFlash::cleanupFlash));
	m_flashLayer->runAction(CCSequence::create(fadeIn, removeLights, delay, fadeOut, cleanup, NULL));
}

void CCLightFlash::fadeAndRemove()
{
	float maxTime = 0.0f;
	for (unsigned int i = 0; i < m_lightStrips->count(); i++) {
		CCLightStrip* strip = static_cast<CCLightStrip*>(m_lightStrips->objectAtIndex(i));
		float delay = CCRANDOM_0_1() * 0.2f;
		float duration = CCRANDOM_MINUS1_1() * 0.1f + 0.5f;
		CCDelayTime* delayAction = CCDelayTime::create(delay);
		CCActionTween* fade = CCActionTween::create(duration, "opacity", strip->getOpacity(), 0.0f);
		strip->runAction(CCSequence::create(delayAction, fade,
			CCCallFunc::create(strip, callfunc_selector(CCNode::removeMeAndCleanup)), NULL));
		maxTime = MAX(duration + delay, maxTime);
	}

	this->runAction(CCSequence::create(
		CCDelayTime::create(maxTime),
		CCCallFunc::create(this, callfunc_selector(CCNode::removeMeAndCleanup)), NULL));
}

void CCLightFlash::removeLights()
{
	for (unsigned int i = 0; i < m_lightStrips->count(); i++)
		static_cast<CCNode*>(m_lightStrips->objectAtIndex(i))->removeFromParentAndCleanup(true);
}

void CCLightFlash::cleanupFlash()
{
	m_flashLayer->removeFromParentAndCleanup(true);
	this->removeFromParentAndCleanup(true);
}
