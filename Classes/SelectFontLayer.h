#ifndef __GeometryDash__SelectFontLayer__
#define __GeometryDash__SelectFontLayer__

#include "cocos2d.h"
#include "FLAlertLayer.h"

class LevelEditorLayer;

// 2.011: sizeof 0x1d4 (operator new in SelectFontLayer::create @0x3ee4c0). Picks the level's font
// (LevelSettingsObject font index 0..11), opened from LevelSettingsLayer.
class SelectFontLayer : public FLAlertLayer {
public:
	SelectFontLayer();
	virtual ~SelectFontLayer();
	static SelectFontLayer* create(LevelEditorLayer* editorLayer);
	bool init(LevelEditorLayer* editorLayer);
	virtual void keyBackClicked();

	void onChangeFont(cocos2d::CCObject* sender);
	void onClose(cocos2d::CCObject* sender);
	void updateFontLabel();

	int m_fontIdx; // 0x1c8 (font the label shows; -1 until updateFontLabel)
	LevelEditorLayer* m_editorLayer; // 0x1cc
	cocos2d::CCLabelBMFont* m_fontLabel; // 0x1d0
};

#endif
