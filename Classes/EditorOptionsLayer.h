#ifndef __EDITOR_OPTIONS_LAYER_H__
#define __EDITOR_OPTIONS_LAYER_H__

#include "cocos2d.h"
#include "GJOptionsLayer.h"

// 2.011: editor options (EditorPauseLayer::onOptions), new in 2.0. size 0x1f4
class EditorOptionsLayer : public GJOptionsLayer {
public:
	EditorOptionsLayer();
	virtual ~EditorOptionsLayer();

	static EditorOptionsLayer* create();
	bool init();

	// vtable 0x2b4, 0x2b8
	virtual void setupOptions();
	virtual void onClose(cocos2d::CCObject* sender);

	void onButtonsPerRow(cocos2d::CCObject* sender);
	void onButtonRows(cocos2d::CCObject* sender);

protected:
	int m_buttonsPerRow; // 0x1e4, game variable "0049" (6..12)
	int m_buttonRows; // 0x1e8, game variable "0050" (2..3)
	cocos2d::CCLabelBMFont* m_buttonsPerRowLabel; // 0x1ec
	cocos2d::CCLabelBMFont* m_buttonRowsLabel; // 0x1f0
};

#endif
