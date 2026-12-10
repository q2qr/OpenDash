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
#include "ColorChannelSprite.h"

class ColorAction;

// 2.011: size 0x238 (operator new in LevelSettingsLayer::create @0x2b00b0)
// vptrs: ColorSelectDelegate 0x1c8, SelectArtDelegate 0x1cc, FLAlertLayerProtocol 0x1d0, CustomSongLayerDelegate 0x1d4
class LevelSettingsLayer : public FLAlertLayer, public ColorSelectDelegate, public SelectArtDelegate,
	public FLAlertLayerProtocol, public CustomSongLayerDelegate {
public:
	LevelSettingsLayer();
	virtual ~LevelSettingsLayer();
	static LevelSettingsLayer* create(LevelSettingsObject* settings, LevelEditorLayer* editorLayer);
	bool init(LevelSettingsObject* settings, LevelEditorLayer* editorLayer);
	virtual void keyBackClicked();
	virtual void registerWithTouchDispatcher();
	// declaration order = vtable order (0x2b4..0x2c0)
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
	void onCol(cocos2d::CCObject* sender);
	void onG(cocos2d::CCObject* sender);
	void onG2(cocos2d::CCObject* sender);
	void onGArt(cocos2d::CCObject* sender);
	void onLine(cocos2d::CCObject* sender);
	void onMiniMode(cocos2d::CCObject* sender);
	void onDualMode(cocos2d::CCObject* sender);
	void onTwoPlayerMode(cocos2d::CCObject* sender);
	void onTwoPlayerModeInfo(cocos2d::CCObject* sender);
	void onGravityFlipped(cocos2d::CCObject* sender);
	void onObj(cocos2d::CCObject* sender);
	void onOpenCustomSong(cocos2d::CCObject* sender);
	void onSelectFont(cocos2d::CCObject* sender);
	void onSelectMode(cocos2d::CCObject* sender);
	void onSelectSpeed(cocos2d::CCObject* sender);
	void onSongMode(cocos2d::CCObject* sender);
	void selectSong(int song);
	void showCustomSongSelect();
	void showPicker(int tag, ColorAction* action);
	void updateAudioLabel();
	void updateColorSprite(ColorChannelSprite* sprite);
	void updateColorSprites();

	int m_initialAudioTrack; // 0x1d8 (level audio track when the layer was opened; not set for limited settings)
	int m_initialStartSpeed; // 0x1dc (start speed when the layer was opened)
	ColorChannelSprite* m_bgColorSprite; // 0x1e0 (tag 1000)
	ColorChannelSprite* m_gColorSprite; // 0x1e4 (tag 1001)
	ColorChannelSprite* m_g2ColorSprite; // 0x1e8 (tag 1009)
	ColorChannelSprite* m_lineColorSprite; // 0x1ec (tag 1002)
	ColorChannelSprite* m_objColorSprite; // 0x1f0 (tag 1004)
	ColorChannelSprite* m_3dlColorSprite; // 0x1f4 (tag 1003)
	cocos2d::CCSprite* m_moreColorSprite; // 0x1f8 ("More:" button, opens GJColorSetupLayer)
	cocos2d::CCSprite* m_bgArtSprite; // 0x1fc
	cocos2d::CCSprite* m_gArtSprite; // 0x200
	LevelSettingsObject* m_settingsObject; // 0x204 (retained)
	cocos2d::CCLabelBMFont* m_audioLabel; // 0x208
	cocos2d::CCArray* m_modeToggles; // 0x20c (retained, CCMenuItemToggler tagged with the start mode)
	cocos2d::CCArray* m_speedButtons; // 0x210 (retained, CCMenuItemSpriteExtra tagged with the start speed)
	CC_SYNTHESIZE(LevelSettingsDelegate*, m_delegate, Delegate); // 0x214
	LevelEditorLayer* m_editorLayer; // 0x218
	cocos2d::CCArray* m_normalSongNodes; // 0x21c (retained; shown in normal song mode)
	cocos2d::CCArray* m_customSongNodes; // 0x220 (retained; shown in custom song mode)
	CCMenuItemSpriteExtra* m_normalSongBtn; // 0x224 (tag 1)
	CCMenuItemSpriteExtra* m_customSongBtn; // 0x228 (tag 2)
	CCMenuItemSpriteExtra* m_selectCustomSongBtn; // 0x22c
	CCMenuItemSpriteExtra* m_changeSongBtn; // 0x230
	CustomSongWidget* m_songWidget; // 0x234
};

#endif /* defined(__GeometryDash__LevelSettingsLayer__) */
