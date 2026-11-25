#ifndef __GeometryDash__EditorPauseLayer__
#define __GeometryDash__EditorPauseLayer__

#include "cocos2d.h"
#include "RT_COCOS/CCBlockLayer.h"
#include "FLAlertLayer.h"

class LevelEditorLayer;
class CCMenuItemSpriteExtra;

// 1.3: size 0x1cc (operator new in EditorPauseLayer::create); offsets below are the 1.3 ones
class EditorPauseLayer : public CCBlockLayer, public FLAlertLayerProtocol {
public:
	EditorPauseLayer();
	virtual ~EditorPauseLayer();
	static EditorPauseLayer* create(LevelEditorLayer* editorLayer);
	bool init(LevelEditorLayer* editorLayer);
	virtual void customSetup();
	virtual void keyBackClicked();
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool btn2);

	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onHelp(cocos2d::CCObject* = nullptr);
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onExitNoSave(cocos2d::CCObject* = nullptr);
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onResume(cocos2d::CCObject* = nullptr);
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onSong(cocos2d::CCObject* = nullptr);
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onBPM(cocos2d::CCObject* = nullptr);
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onExitEditor(cocos2d::CCObject* = nullptr);
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onSaveAndExit(cocos2d::CCObject* = nullptr);
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onSaveAndPlay(cocos2d::CCObject* = nullptr);
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onSaveAndTest(cocos2d::CCObject* = nullptr);
	void saveLevel();
	void updateSongButton();
	void updateBPMButton();

	CCMenuItemSpriteExtra* m_songOnBtn; // 0x1b8
	CCMenuItemSpriteExtra* m_songOffBtn; // 0x1bc
	CCMenuItemSpriteExtra* m_bpmOnBtn; // 0x1c0
	CCMenuItemSpriteExtra* m_bpmOffBtn; // 0x1c4
	LevelEditorLayer* m_editorLayer; // 0x1c8
};

#endif /* defined(__GeometryDash__EditorPauseLayer__) */
