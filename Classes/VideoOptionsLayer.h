#ifndef __VIDEO_OPTIONS_LAYER_H__
#define __VIDEO_OPTIONS_LAYER_H__

#include "cocos2d.h"
#include "FLAlertLayer.h"

class CCMenuItemSpriteExtra;
class CCMenuItemToggler;

// 1.93: fullscreen toggle, windowed resolution and texture quality pickers
class VideoOptionsLayer : public FLAlertLayer {
public:
	virtual ~VideoOptionsLayer();

	static VideoOptionsLayer* create();
	bool init();

	virtual void keyBackClicked();

	CCMenuItemToggler* createToggleButton(std::string text, cocos2d::SEL_MenuHandler callback, bool toggled, cocos2d::CCMenu* menu,
		cocos2d::CCPoint position, float checkScale, float maxLabelWidth, bool labelAbove);
	void updateTextureQuality(int quality);
	void updateResolution(int index);
	void toggleResolution();

	void onClose(cocos2d::CCObject* sender);
	void onApply(cocos2d::CCObject* sender);
	void onAdvanced(cocos2d::CCObject* sender);
	void onInfo(cocos2d::CCObject* sender);
	void onFullscreen(cocos2d::CCObject* sender);
	void onResolutionPrev(cocos2d::CCObject* sender);
	void onResolutionNext(cocos2d::CCObject* sender);
	void onTextureQualityPrev(cocos2d::CCObject* sender);
	void onTextureQualityNext(cocos2d::CCObject* sender);

protected:
	CCMenuItemSpriteExtra* m_resPrev; // 0x1bc
	CCMenuItemSpriteExtra* m_resNext; // 0x1c0
	cocos2d::CCLabelBMFont* m_resolutionTitle; // 0x1c4, "Windowed Resolution"
	cocos2d::CCLabelBMFont* m_resolutionLabel; // 0x1c8
	cocos2d::CCLabelBMFont* m_qualityLabel; // 0x1cc
	cocos2d::TextureQuality m_textureQuality; // 0x1d0
	cocos2d::CCArray* m_resolutions; // 0x1d4, CCStrings of GameManager::resolutionForKey keys
	bool m_fullscreen; // 0x1d8, the inverse of game variable "0025"
	int m_resolutionIndex; // 0x1dc, index into m_resolutions
};

#endif
