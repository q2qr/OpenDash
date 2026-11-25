#ifndef _EDIT_LEVEL_LAYER_H
#define _EDIT_LEVEL_LAYER_H

#include "cocos2d.h"
#include "GJGameLevel.h"
#include "FLAlertLayer.h"
#include "RT_COCOS/CCTextInputNode.h"

class TextArea;

// 1.3: size 0x158 (operator new in EditLevelLayer::create); offsets below are the 1.3 ones
class EditLevelLayer : public cocos2d::CCLayer, public TextInputDelegate, public FLAlertLayerProtocol {
public:
	EditLevelLayer();
	virtual ~EditLevelLayer();
	static EditLevelLayer* create(GJGameLevel* level);
	static cocos2d::CCScene* scene(GJGameLevel* level);
	bool init(GJGameLevel* level);

	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked);
	virtual void textInputOpened(CCTextInputNode* input);
	virtual void textInputClosed(CCTextInputNode* input);
	virtual void textChanged(CCTextInputNode* input);
	virtual void keyBackClicked();

	void setupLevelInfo();
	void closeTextInputs();
	void updateDescText(char const* text);

	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onEdit(cocos2d::CCObject* = nullptr);
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onPlay(cocos2d::CCObject* = nullptr);
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onTest(cocos2d::CCObject* = nullptr);
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onShare(cocos2d::CCObject* = nullptr);
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onHelp(cocos2d::CCObject* = nullptr);
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onBack(cocos2d::CCObject* = nullptr);
	void onDelete();
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void confirmDelete(cocos2d::CCObject* = nullptr);

	cocos2d::CCMenu* m_buttonMenu; // 0x144
	GJGameLevel* m_level; // 0x148
	TextArea* m_descText; // 0x14c
	cocos2d::CCArray* m_textInputs; // 0x150
	int m_levelType; // 0x154 (GJGameLevel::getLevelType, set in init)
};

#endif /* defined(_EDIT_LEVEL_LAYER_H) */
