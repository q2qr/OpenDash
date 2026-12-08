#ifndef __SUPPORT_LAYER_H__
#define __SUPPORT_LAYER_H__

#include "cocos2d.h"
#include "GJDropDownLayer.h"
#include "FLAlertLayer.h"

class SupportLayer : public GJDropDownLayer, public FLAlertLayerProtocol {
public:
	static SupportLayer* create();

	virtual void customSetup();
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked);
	void sendSupportMail();
	void exitLayer();
	void createToggleButton(std::string text, cocos2d::SEL_MenuHandler callback, bool toggled, cocos2d::CCMenu* menu, cocos2d::CCPoint position);

	void onEmail(cocos2d::CCObject* sender);
	void onFAQ(cocos2d::CCObject* sender);
	void onLowDetail(cocos2d::CCObject* sender);
	void onRestore(cocos2d::CCObject* sender);
	void onRobTop(cocos2d::CCObject* sender);
	void onCocos2d(cocos2d::CCObject* sender);
};

#endif
