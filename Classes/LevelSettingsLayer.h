#ifndef __GeometryDash__LevelSettingsLayer__
#define __GeometryDash__LevelSettingsLayer__

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "LevelSettingsObject.h"
#include "LevelEditorLayer.h" // LevelSettingsDelegate
#include "SelectArtLayer.h"
#include "ColorPickerPopup.h"

// size 0x1e8 (operator new in LevelSettingsLayer::create @0x1d8ba0)
// ColorPickerDelegate vptr at 0x1a4, SelectArtDelegate vptr at 0x1a8
class LevelSettingsLayer : public FLAlertLayer, public ColorPickerDelegate, public SelectArtDelegate {
public:
	LevelSettingsLayer();
	virtual ~LevelSettingsLayer();
	static LevelSettingsLayer* create(LevelSettingsObject* settings);
	bool init(LevelSettingsObject* settings);
	virtual void keyBackClicked();
	// declaration order = vtable order (0x27c..0x290)
	virtual void colorPickerClosed(ColorPickerPopup* popup);
	virtual void selectArtClosed(SelectArtLayer* layer);

	void audioNext(cocos2d::CCObject* sender);
	void audioPrevious(cocos2d::CCObject* sender);
	void createToggleButton(std::string label, cocos2d::SEL_MenuHandler selector, bool toggled, cocos2d::CCMenu* menu, cocos2d::CCPoint pos);
	void onBG(cocos2d::CCObject* sender);
	void onBGArt(cocos2d::CCObject* sender);
	void onClose(cocos2d::CCObject* sender);
	void onG(cocos2d::CCObject* sender);
	void onGArt(cocos2d::CCObject* sender);
	void onLine(cocos2d::CCObject* sender);
	void onMiniMode(cocos2d::CCObject* sender);
	void onDualMode(cocos2d::CCObject* sender);
	void onTwoPlayerMode(cocos2d::CCObject* sender);
	void onTwoPlayerModeInfo(cocos2d::CCObject* sender);
	void onGravityFlipped(cocos2d::CCObject* sender);
	void onObj(cocos2d::CCObject* sender);
	void onSelectMode(cocos2d::CCObject* sender);
	void onSelectSpeed(cocos2d::CCObject* sender);
	void onTObj(cocos2d::CCObject* sender);
	void selectSong(int song);
	void updateAudioLabel();

	int m_initialAudioTrack; // 0x1ac (audio track when the layer was opened)
	int m_initialStartSpeed; // 0x1b0 (start speed when the layer was opened)
	cocos2d::CCSprite* m_bgColorSprite; // 0x1b4
	cocos2d::CCSprite* m_gColorSprite; // 0x1b8
	cocos2d::CCSprite* m_lineColorSprite; // 0x1bc
	cocos2d::CCSprite* m_objColorSprite; // 0x1c0
	cocos2d::CCSprite* m_tintObjColorSprite; // 0x1c4
	cocos2d::CCSprite* m_bgArtSprite; // 0x1c8
	cocos2d::CCSprite* m_gArtSprite; // 0x1cc
	LevelSettingsObject* m_settingsObject; // 0x1d0 (retained)
	cocos2d::CCLabelBMFont* m_audioLabel; // 0x1d4
	cocos2d::CCArray* m_modeToggles; // 0x1d8 (retained, CCMenuItemToggler tagged with the start mode)
	cocos2d::CCArray* m_speedButtons; // 0x1dc (retained, CCMenuItemSpriteExtra tagged with the start speed)
	CC_SYNTHESIZE(LevelSettingsDelegate*, m_delegate, Delegate); // 0x1e0
	CC_SYNTHESIZE(LevelEditorLayer*, m_editorLayer, EditorLayer); // 0x1e4
};

#endif /* defined(__GeometryDash__LevelSettingsLayer__) */
