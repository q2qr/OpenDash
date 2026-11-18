#ifndef _OPTIONS_LAYER_H_
#define _OPTIONS_LAYER_H_

#include "cocos2d.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "GJDropDownLayer.h"
#include "FLAlertLayer.h"
#include "GooglePlayManager.h"

// TODO(GooglePlayDelegate): the binary also derives from GooglePlayDelegate (subobject at 0x1ac,
// googlePlaySignedIn() override); that class isn't defined in GooglePlayManager.h yet. Once it is, also add
// ~OptionsLayer() (0x2275b0): if (GooglePlayManager::sharedState()->getDelegate2() == this) setDelegate2(NULL).
class OptionsLayer : public GJDropDownLayer, public FLAlertLayerProtocol {
public:
	static OptionsLayer* create();

	virtual void customSetup();
	virtual void layerHidden();
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked);
	virtual void googlePlaySignedIn();

	void createToggleButton(std::string text, cocos2d::SEL_MenuHandler callback, bool toggled, cocos2d::CCMenu* menu, cocos2d::CCPoint position);
	void exitLayer();
	void toggleGP();

	void onGC(CCObject* sender);
	void onGPSignIn(CCObject* sender);
	void onGPSignOut(CCObject* sender);
	void onSupport(CCObject* sender);
	void onSoundtracks(CCObject* sender);
	void onHelp(CCObject* sender);
	void onRate(CCObject* sender);
	void onMusic(CCObject* sender);
	void onFX(CCObject* sender);
	void onAutoCheckpoints(CCObject* sender);
	void onAutoRetry(CCObject* sender);
	void onProgressBar(CCObject* sender);
	void onRecordReplays(CCObject* sender);

	cocos2d::CCMenu* m_optionsMenu; // 0x1b0
	CCMenuItemSpriteExtra* m_gpSignIn; // 0x1b4
	CCMenuItemSpriteExtra* m_gpSignOut; // 0x1b8
	bool m_openSupport; // 0x1bc
	bool m_openSongs; // 0x1bd
};

#endif
