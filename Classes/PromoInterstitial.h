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

	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onClick(cocos2d::CCObject* = nullptr);
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onClose(cocos2d::CCObject* = nullptr);

	cocos2d::CCMenu* m_closeMenu; // 0x1a4
	bool m_closeMenuTouched; // 0x1a8
	std::string m_url; // 0x1ac
	CC_SYNTHESIZE(bool, m_enableBannerOnClose, EnableBannerOnClose); // 0x1b0
};

#endif
