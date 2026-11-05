#include "CCCountdown.h"
USING_NS_CC;

CCCountdown* CCCountdown::create() {
	CCCountdown* pRet = new CCCountdown();

	if (pRet && pRet->init()) {
		pRet->autorelease();
		return pRet;
	}

	CC_SAFE_DELETE(pRet);
	return NULL;
}

bool CCCountdown::init() {
	if (!CCSprite::initWithFile("timer_outerCircle.png"))
		return false;

	m_timer = CCProgressTimer::create(CCSprite::create("timer_innerCircle.png"));
	m_timer->setType(kCCProgressTimerTypeRadial);
	this->addChild(m_timer, -1);
	m_timer->setPosition(ccp(this->getContentSize().width * 0.5f, this->getContentSize().height * 0.5f));
	m_timer->setPercentage(100);
	// binary: m_timer->getSprite()->setColor(...) + CCProgressTimer::updateColor() (protected), i.e. the inlined CCProgressTimer::setColor
	m_timer->setColor(ccc3(0, 40, 70));
	m_timer->setReverseDirection(true);

	m_label = CCLabelBMFont::create("0", "levelFont.fnt");
	m_label->setPosition(ccp(this->getContentSize().width * 0.5f, this->getContentSize().height * 0.5f));
	m_label->setAnchorPoint(ccp(0.5f, 0.5f));
	m_label->setPosition(m_label->getPosition() + ccp(0, -3));
	this->addChild(m_label, 1);

	return true;
}

void CCCountdown::setOpacity(GLubyte opacity) {
	CCSprite::setOpacity(opacity);
	m_timer->getSprite()->setOpacity(opacity);
}

void CCCountdown::lapFinished() {
	m_count--;

	if (m_count > 0) {
		m_label->setString(CCString::createWithFormat("%i", m_count)->getCString());
		m_timer->setPercentage(100);

		CCSequence* seq = CCSequence::create(
			CCProgressFromTo::create(1.0f, 100, 0),
			CCCallFunc::create(this, callfunc_selector(CCCountdown::lapFinished)),
			NULL);
		seq->setTag(0);
		CCDirector::sharedDirector()->getActionManager()->addAction(seq, m_timer, false);
	}
	else {
		if (m_target)
			(m_target->*m_callback)();

		this->removeFromParentAndCleanup(true);
	}
}

void CCCountdown::startTimerWithSeconds(float seconds, SEL_CallFunc callback, CCNode* target) {
	CCDirector::sharedDirector()->getActionManager()->removeAllActionsFromTarget(m_timer);
	m_count = (int)seconds;
	m_callback = callback;
	m_target = target;
	this->lapFinished();
}
