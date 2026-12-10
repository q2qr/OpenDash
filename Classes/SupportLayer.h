#ifndef __SUPPORT_LAYER_H__
#define __SUPPORT_LAYER_H__

#include "cocos2d.h"
#include "GJDropDownLayer.h"
#include "FLAlertLayer.h"
#include "UploadActionDelegate.h"
#include "UploadActionPopup.h"

// size 0x1cc (2.011)
class SupportLayer : public GJDropDownLayer, public FLAlertLayerProtocol, public UploadActionDelegate, public UploadPopupDelegate {
public:
	virtual ~SupportLayer();
	static SupportLayer* create();

	virtual void customSetup();
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked);
	virtual void uploadActionFinished(int id, int type);
	virtual void uploadActionFailed(int id, int type);
	virtual void onClosePopup(UploadActionPopup* popup);
	void sendSupportMail();
	void exitLayer();
	void createToggleButton(std::string text, cocos2d::SEL_MenuHandler callback, bool toggled, cocos2d::CCMenu* menu, cocos2d::CCPoint position);

	void onEmail(cocos2d::CCObject* sender);
	void onFAQ(cocos2d::CCObject* sender);
	void onLowDetail(cocos2d::CCObject* sender);
	void onRestore(cocos2d::CCObject* sender);
	void onRobTop(cocos2d::CCObject* sender);
	void onCocos2d(cocos2d::CCObject* sender);
	void onRequestAccess(cocos2d::CCObject* sender);

	UploadActionPopup* m_uploadPopup = nullptr; // 0x1c8
};

#endif
