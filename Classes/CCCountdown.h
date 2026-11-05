#ifndef _CC_COUNTDOWN_H
#define _CC_COUNTDOWN_H

#include "cocos2d.h"

class CCCountdown : public cocos2d::CCSprite {
public:
	CCCountdown() : m_timer(NULL), m_unk1bc(0), m_count(0), m_label(NULL), m_callback(NULL), m_target(NULL) {}

	static CCCountdown* create();
	virtual bool init();
	virtual void setOpacity(GLubyte opacity);

	void lapFinished();
	void startTimerWithSeconds(float seconds, cocos2d::SEL_CallFunc callback, cocos2d::CCNode* target);

	cocos2d::CCProgressTimer* m_timer; // 0x1b8
	int m_unk1bc; // 0x1bc TODO: only zeroed by the (inlined) ctor, never used by CCCountdown's code
	int m_count; // 0x1c0
	cocos2d::CCLabelBMFont* m_label; // 0x1c4
	cocos2d::SEL_CallFunc m_callback; // 0x1c8
	cocos2d::CCNode* m_target; // 0x1d0
};

#endif
