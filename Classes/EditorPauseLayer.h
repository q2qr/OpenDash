#ifndef __GeometryDash__EditorPauseLayer__
#define __GeometryDash__EditorPauseLayer__

#include "cocos2d.h"
#include "RT_COCOS/CCBlockLayer.h"
#include "FLAlertLayer.h"

class LevelEditorLayer;
class CCMenuItemSpriteExtra;

// 2.011: size 0x1bc (operator new in EditorPauseLayer::create @0x3347a0); FLAlertLayerProtocol vptr at 0x198
class EditorPauseLayer : public CCBlockLayer, public FLAlertLayerProtocol {
public:
	EditorPauseLayer();
	virtual ~EditorPauseLayer();
	static EditorPauseLayer* create(LevelEditorLayer* editorLayer);
	bool init(LevelEditorLayer* editorLayer);
	virtual void customSetup();
	virtual void keyBackClicked();
	virtual void keyDown(cocos2d::enumKeyCodes key);
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool btn2);

	void onHelp(cocos2d::CCObject* sender);
	void onExitNoSave(cocos2d::CCObject* sender);
	void onResume(cocos2d::CCObject* sender);
	void onSong(cocos2d::CCObject* sender);
	void onExitEditor(cocos2d::CCObject* sender);
	void onSaveAndExit(cocos2d::CCObject* sender);
	void onSaveAndPlay(cocos2d::CCObject* sender);
	void onSaveAndTest(cocos2d::CCObject* sender);
	void saveLevel();
	void updateSongButton();
	void playStep2();
	void playStep3();
	void onKeybindings(cocos2d::CCObject* sender);
	void uncheckAllPortals(cocos2d::CCObject* sender);
	void toggleFollowPlayer(cocos2d::CCObject* sender);
	void togglePlaytestMusic(cocos2d::CCObject* sender);
	void toggleIgnoreDamage(cocos2d::CCObject* sender);
	void onResetUnusedColors(cocos2d::CCObject* sender);
	void doResetUnused();
	void onSave(cocos2d::CCObject* sender);
	void onOptions(cocos2d::CCObject* sender);
	void toggleDebugDraw(cocos2d::CCObject* sender);
	void toggleEditorColorMode(cocos2d::CCObject* sender);
	void toggleEditorGrid(cocos2d::CCObject* sender);
	void toggleEditorGround(cocos2d::CCObject* sender);
	void toggleEffectLines(cocos2d::CCObject* sender);
	void toggleGridOnTop(cocos2d::CCObject* sender);
	void toggleShowObjectInfo(cocos2d::CCObject* sender);

	bool m_saved; // 0x19c (set once a save button was pressed; blocks further saves)
	CCMenuItemSpriteExtra* m_songOnBtn; // 0x1a0
	CCMenuItemSpriteExtra* m_songOffBtn; // 0x1a4
	LevelEditorLayer* m_editorLayer; // 0x1a8
	// TODO: 0x1ac-0x1bb (size 0x1bc) not referenced by any EditorPauseLayer function
};

#endif /* defined(__GeometryDash__EditorPauseLayer__) */
