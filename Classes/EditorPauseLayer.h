#ifndef __GeometryDash__EditorPauseLayer__
#define __GeometryDash__EditorPauseLayer__

#include "cocos2d.h"
#include "RT_COCOS/CCBlockLayer.h"
#include "FLAlertLayer.h"

class LevelEditorLayer;
class CCMenuItemSpriteExtra;

// size 0x1a8 (operator new in EditorPauseLayer::create @0x217a90); FLAlertLayerProtocol vptr at 0x18c
class EditorPauseLayer : public CCBlockLayer, public FLAlertLayerProtocol {
public:
	EditorPauseLayer();
	virtual ~EditorPauseLayer();
	static EditorPauseLayer* create(LevelEditorLayer* editorLayer);
	bool init(LevelEditorLayer* editorLayer);
	virtual void customSetup();
	virtual void keyBackClicked();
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
	void goSaveAndPlay();
	void toggleFollowPlayer(cocos2d::CCObject* sender);
	void togglePlaytestMusic(cocos2d::CCObject* sender);
	void toggleIgnoreDamage(cocos2d::CCObject* sender);

	bool m_saved; // 0x190 (set once a save button was pressed; blocks further saves)
	CCMenuItemSpriteExtra* m_songOnBtn; // 0x194
	CCMenuItemSpriteExtra* m_songOffBtn; // 0x198
	LevelEditorLayer* m_editorLayer; // 0x1a4
};

#endif /* defined(__GeometryDash__EditorPauseLayer__) */
