#ifndef _OPTIONS_LAYER_H_
#define _OPTIONS_LAYER_H_

#include "cocos2d.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "GJDropDownLayer.h"
#include "FLAlertLayer.h"
#include "GooglePlayManager.h"

// FLAlertLayerProtocol subobject at 0x1a8, GooglePlayDelegate subobject at 0x1ac
class OptionsLayer : public GJDropDownLayer, public FLAlertLayerProtocol, public GooglePlayDelegate {
public:
	virtual ~OptionsLayer();
	static OptionsLayer* create();

	virtual void customSetup();
	virtual void layerHidden();
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked);
	virtual void googlePlaySignedIn();

	void createToggleButton(std::string text, cocos2d::SEL_MenuHandler callback, bool toggled, cocos2d::CCMenu* menu, cocos2d::CCPoint position);
	virtual void exitLayer(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void toggleGP();

	void onGC(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onGPSignIn(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onGPSignOut(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onSupport(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onSoundtracks(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onHelp(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onRate(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onMusic(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onFX(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onAutoCheckpoints(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onAutoRetry(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onRecordReplays(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments

	cocos2d::CCMenu* m_optionsMenu; // 0x1b0
	CCMenuItemSpriteExtra* m_gpSignIn; // 0x1b4
	CCMenuItemSpriteExtra* m_gpSignOut; // 0x1b8
	bool m_openSupport; // 0x1bc
	bool m_openSongs; // 0x1bd
};

#endif
