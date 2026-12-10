#ifndef _OPTIONS_LAYER_H_
#define _OPTIONS_LAYER_H_

#include "cocos2d.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "RT_COCOS/CCMenuItemToggler.h"
#include "GJDropDownLayer.h"
#include "FLAlertLayer.h"

class Slider;

// size 0x1d8 (1.93); FLAlertLayerProtocol subobject at 0x1bc
class OptionsLayer : public GJDropDownLayer, public FLAlertLayerProtocol {
public:
	virtual ~OptionsLayer();
	static OptionsLayer* create();

	virtual void customSetup();
	virtual void layerHidden();
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked);

	CCMenuItemToggler* createToggleButton(std::string text, cocos2d::SEL_MenuHandler callback, bool toggled, cocos2d::CCMenu* menu, cocos2d::CCPoint position);
	void exitLayer();
	void tryEnableRecord();

	void onAccount(CCObject* sender);
	void onOptions(CCObject* sender);
	void onVideo(CCObject* sender);
	void onSupport(CCObject* sender);
	void onSecretVault(CCObject* sender);

	void onSoundtracks(CCObject* sender);
	void onHelp(CCObject* sender);
	void onRate(CCObject* sender);
	void onProgressBar(CCObject* sender);
	void onRecordReplays(CCObject* sender);
	void musicSliderChanged(CCObject* sender);
	void sfxSliderChanged(CCObject* sender);

	cocos2d::CCMenu* m_optionsMenu; // 0x1c0
	CCMenuItemToggler* m_recordToggle; // 0x1c4
	int m_layerToOpen; // 0x1c8: layerHidden opens 1 SongsLayer, 2 SupportLayer, 3 AccountLayer
	bool m_recordSetupPending; // 0x1cc: onRecordReplays is waiting on tryEnableRecord
	Slider* m_musicSlider; // 0x1d0
	Slider* m_sfxSlider; // 0x1d4
};

#endif
