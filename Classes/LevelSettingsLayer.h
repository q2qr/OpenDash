#ifndef __GeometryDash__LevelSettingsLayer__
#define __GeometryDash__LevelSettingsLayer__

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "LevelSettingsObject.h"
#include "LevelEditorLayer.h" // LevelSettingsDelegate
#include "SelectArtLayer.h"
#include "ColorSelectPopup.h"
#include "CustomSongLayer.h"
#include "CustomSongWidget.h"
#include "SettingsColorObject.h"

// 1.93: size 0x234 (operator new in LevelSettingsLayer::create @0x232cd0)
// vptrs: ColorSelectDelegate 0x1bc, SelectArtDelegate 0x1c0, FLAlertLayerProtocol 0x1c4, CustomSongLayerDelegate 0x1c8
class LevelSettingsLayer : public FLAlertLayer, public ColorSelectDelegate, public SelectArtDelegate,
	public FLAlertLayerProtocol, public CustomSongLayerDelegate {
public:
	LevelSettingsLayer();
	virtual ~LevelSettingsLayer();
	static LevelSettingsLayer* create(LevelSettingsObject* settings);
	bool init(LevelSettingsObject* settings);
	virtual void keyBackClicked();
	virtual void registerWithTouchDispatcher();
	// declaration order = vtable order (0x294..0x2a0)
	virtual void FLAlert_Clicked(FLAlertLayer* alert, bool btn2);
	virtual void colorSelectClosed(ColorSelectPopup* popup);
	virtual void customSongLayerClosed();
	virtual void selectArtClosed(SelectArtLayer* layer);

	void audioNext(cocos2d::CCObject* sender);
	void audioPrevious(cocos2d::CCObject* sender);
	void createToggleButton(std::string label, cocos2d::SEL_MenuHandler selector, bool toggled, cocos2d::CCMenu* menu, cocos2d::CCPoint pos);
	void on3DLine(cocos2d::CCObject* sender);
	void onBG(cocos2d::CCObject* sender);
	void onBGArt(cocos2d::CCObject* sender);
	void onClose(cocos2d::CCObject* sender);
	void onCol1(cocos2d::CCObject* sender);
	void onCol2(cocos2d::CCObject* sender);
	void onCol3(cocos2d::CCObject* sender);
	void onCol4(cocos2d::CCObject* sender);
	void onG(cocos2d::CCObject* sender);
	void onGArt(cocos2d::CCObject* sender);
	void onLine(cocos2d::CCObject* sender);
	void onMiniMode(cocos2d::CCObject* sender);
	void onDualMode(cocos2d::CCObject* sender);
	void onTwoPlayerMode(cocos2d::CCObject* sender);
	void onTwoPlayerModeInfo(cocos2d::CCObject* sender);
	void onGravityFlipped(cocos2d::CCObject* sender);
	void onObj(cocos2d::CCObject* sender);
	void onOpenCustomSong(cocos2d::CCObject* sender);
	void onSelectMode(cocos2d::CCObject* sender);
	void onSelectSpeed(cocos2d::CCObject* sender);
	void onSongMode(cocos2d::CCObject* sender);
	void selectSong(int song);
	void showCustomSongSelect();
	void showPicker(int tag, SettingsColorObject* color);
	void updateAudioLabel();

	int m_initialAudioTrack; // 0x1cc (level audio track when the layer was opened; not set for limited settings)
	int m_initialStartSpeed; // 0x1d0 (start speed when the layer was opened)
	cocos2d::CCSprite* m_bgColorSprite; // 0x1d4
	cocos2d::CCSprite* m_gColorSprite; // 0x1d8
	cocos2d::CCSprite* m_lineColorSprite; // 0x1dc
	cocos2d::CCSprite* m_objColorSprite; // 0x1e0
	cocos2d::CCSprite* m_3dlColorSprite; // 0x1e4
	cocos2d::CCSprite* m_col1ColorSprite; // 0x1e8
	cocos2d::CCSprite* m_col2ColorSprite; // 0x1ec
	cocos2d::CCSprite* m_col3ColorSprite; // 0x1f0
	cocos2d::CCSprite* m_col4ColorSprite; // 0x1f4
	cocos2d::CCSprite* m_bgArtSprite; // 0x1f8
	cocos2d::CCSprite* m_gArtSprite; // 0x1fc
	LevelSettingsObject* m_settingsObject; // 0x200 (retained)
	cocos2d::CCLabelBMFont* m_audioLabel; // 0x204
	cocos2d::CCArray* m_modeToggles; // 0x208 (retained, CCMenuItemToggler tagged with the start mode)
	cocos2d::CCArray* m_speedButtons; // 0x20c (retained, CCMenuItemSpriteExtra tagged with the start speed)
	CC_SYNTHESIZE(LevelSettingsDelegate*, m_delegate, Delegate); // 0x210
	CC_SYNTHESIZE(LevelEditorLayer*, m_editorLayer, EditorLayer); // 0x214
	cocos2d::CCArray* m_normalSongNodes; // 0x218 (retained; shown in normal song mode)
	cocos2d::CCArray* m_customSongNodes; // 0x21c (retained; shown in custom song mode)
	CCMenuItemSpriteExtra* m_normalSongBtn; // 0x220 (tag 1)
	CCMenuItemSpriteExtra* m_customSongBtn; // 0x224 (tag 2)
	CCMenuItemSpriteExtra* m_selectCustomSongBtn; // 0x228
	CCMenuItemSpriteExtra* m_changeSongBtn; // 0x22c
	CustomSongWidget* m_songWidget; // 0x230
};

#endif /* defined(__GeometryDash__LevelSettingsLayer__) */
