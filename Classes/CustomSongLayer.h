#ifndef __CUSTOM_SONG_LAYER_H__
#define __CUSTOM_SONG_LAYER_H__

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "GJDropDownLayer.h"
#include "RT_COCOS/CCTextInputNode.h"

class LevelSettingsObject;
class CustomSongWidget;

class CustomSongLayerDelegate {
public:
	virtual void customSongLayerClosed() {}
};

// 1.93: "Custom Song Selection" popup (enter a newgrounds song ID).
// 2.011: object size 0x1e4 (create). FLAlertLayerProtocol at 0x1c8, TextInputDelegate at 0x1cc, GJDropDownLayerDelegate at 0x1d0.
class CustomSongLayer : public FLAlertLayer, public FLAlertLayerProtocol, public TextInputDelegate, public GJDropDownLayerDelegate {
public:
	CustomSongLayer();
	virtual ~CustomSongLayer();

	static CustomSongLayer* create(LevelSettingsObject* levelSettings);
	bool init(LevelSettingsObject* levelSettings);

	virtual void keyBackClicked();
	virtual void show();

	virtual void textChanged(CCTextInputNode* input);
	virtual void textInputOpened(CCTextInputNode* input);
	virtual void textInputClosed(CCTextInputNode* input);
	virtual void textInputShouldOffset(CCTextInputNode* input, float offset);
	virtual void textInputReturn(CCTextInputNode* input);

	virtual void dropDownLayerWillClose(GJDropDownLayer* layer);

	void onClose(cocos2d::CCObject* sender);
	void onInfo(cocos2d::CCObject* sender);
	void onNewgrounds(cocos2d::CCObject* sender);
	void onOptions(cocos2d::CCObject* sender);
	void onSearch(cocos2d::CCObject* sender);
	void onSongBrowser(cocos2d::CCObject* sender);
	void onCreateLines(cocos2d::CCObject* sender);
	void onGuidelines(cocos2d::CCObject* sender);
	void showNewgroundsMessage();

	LevelSettingsObject* m_levelSettings; // 0x1d4 (retained)
	CCTextInputNode* m_songIDInput; // 0x1d8
	CustomSongWidget* m_songWidget; // 0x1dc
	CC_SYNTHESIZE(CustomSongLayerDelegate*, m_delegate, Delegate); // 0x1e0
};

#endif
