#ifndef __GeometryDash__LevelSettingsLayer__
#define __GeometryDash__LevelSettingsLayer__

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "LevelSettingsObject.h"
#include "LevelEditorLayer.h" // LevelSettingsDelegate
#include "ColorPickerPopup.h"

// 1.3: size 0x1e8 (operator new in LevelSettingsLayer::create @0x1534b0)
// bases: FLAlertLayer, ColorPickerDelegate (vptr at 0x1cc); offsets below are the 1.3 ones
class LevelSettingsLayer : public FLAlertLayer, public ColorPickerDelegate {
public:
	LevelSettingsLayer();
	virtual ~LevelSettingsLayer();
	static LevelSettingsLayer* create(LevelSettingsObject* settings);
	bool init(LevelSettingsObject* settings);
	virtual void keyBackClicked();
	virtual void colorPickerClosed(ColorPickerPopup* popup);

		// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void audioNext(cocos2d::CCObject* = nullptr);
		// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void audioPrevious(cocos2d::CCObject* = nullptr);
		// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onBG(cocos2d::CCObject* = nullptr);
		// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onClose(cocos2d::CCObject* = nullptr);
		// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onG(cocos2d::CCObject* = nullptr);
	void selectSong(int song);
	void updateAudioLabel();

	int m_initialAudioTrack; // 0x1d0 (audio track when the layer was opened)
	cocos2d::CCSprite* m_bgColorSprite; // 0x1d4
	cocos2d::CCSprite* m_gColorSprite; // 0x1d8
	LevelSettingsObject* m_settingsObject; // 0x1dc (retained)
	cocos2d::CCLabelBMFont* m_audioLabel; // 0x1e0
	CC_SYNTHESIZE(LevelSettingsDelegate*, m_delegate, Delegate); // 0x1e4
};

#endif /* defined(__GeometryDash__LevelSettingsLayer__) */
