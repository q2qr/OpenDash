#ifndef _PROMO_INTERSTITIAL_H_
#define _PROMO_INTERSTITIAL_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"

class PromoInterstitial : public FLAlertLayer {
public:
	PromoInterstitial();
	~PromoInterstitial();

	static PromoInterstitial* create();
	bool init();
	void setup();

	virtual bool ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	virtual void ccTouchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	virtual void ccTouchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	virtual void ccTouchCancelled(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	virtual void keyBackClicked();
	virtual void registerWithTouchDispatcher();
	virtual void show();

	void onClick(cocos2d::CCObject* sender);
	void onClose(cocos2d::CCObject* sender);

	cocos2d::CCMenu* m_closeMenu; // 0x1a4
	bool m_closeMenuTouched; // 0x1a8
	std::string m_url; // 0x1ac
	CC_SYNTHESIZE(bool, m_enableBannerOnClose, EnableBannerOnClose); // 0x1b0
};

#endif
