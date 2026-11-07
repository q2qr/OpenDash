#ifndef _CC_LIGHT_FLASH_H
#define _CC_LIGHT_FLASH_H

#include "cocos2d.h"

class CCLightFlash : public cocos2d::CCNode {
public:
	CCLightFlash();
	virtual ~CCLightFlash();

	static CCLightFlash* create();
	virtual bool init();

	void playEffect(cocos2d::CCPoint pos, cocos2d::ccColor3B color,
		float fromWidth, float fromWidthVar, float toWidth, float toWidthVar, float toHeight,
		float duration, float durationVar, float stripInterval, float stripDelay, float stripDelayVar,
		float rotation, float rotationVar, float opacity, float opacityVar,
		int stripCount, bool spreadRotation, bool showFlash, float flashDelay);
	void showFlash();
	void fadeAndRemove();
	void removeLights();
	void cleanupFlash();

protected:
	cocos2d::CCArray* m_lightStrips; // 0xe8
	cocos2d::CCLayerColor* m_flashLayer; // 0xec
	bool m_showFlash; // 0xf0

	CC_SYNTHESIZE(cocos2d::CCNode*, m_flashP, FlashP); // 0xf4
	CC_SYNTHESIZE(int, m_flashZ, FlashZ); // 0xf8
};

#endif
