#include "CCCircleAlert.h"
USING_NS_CC;

CCCircleAlert* CCCircleAlert::create(float startRadius, float endRadius, float duration) {
	CCCircleAlert* pRet = new CCCircleAlert();

	if (pRet && pRet->init(startRadius, endRadius, duration)) {
		pRet->autorelease();
		return pRet;
	}

	CC_SAFE_DELETE(pRet);
	return NULL;
}

bool CCCircleAlert::init(float startRadius, float endRadius, float duration) {
	m_opacity = 0; // 0xf4
	m_radius = startRadius; // 0xf0
	m_color = ccc3(255, 255, 255); // 0xf8

	CCActionTween* radiusTween = CCActionTween::create(duration, "radius", startRadius, endRadius);
	CCActionTween* fadeIn = CCActionTween::create(duration - 0.3f, "opacity", m_opacity, 150);
	CCActionTween* fadeOut = CCActionTween::create(0.3f, "opacity", 150, 0);

	CCSpawn* spawn = CCSpawn::create(radiusTween, CCSequence::create(fadeIn, fadeOut, NULL), NULL);
	CCDirector::sharedDirector()->getActionManager()->addAction(spawn, this, false);

	return true;
}
