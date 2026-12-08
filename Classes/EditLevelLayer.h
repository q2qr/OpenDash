#ifndef _EDIT_LEVEL_LAYER_H
#define _EDIT_LEVEL_LAYER_H

#include "cocos2d.h"
#include "GJGameLevel.h"
#include "FLAlertLayer.h"
#include "RT_COCOS/CCTextInputNode.h"

class TextArea;

// size 0x13c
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
	virtual void keyDown(cocos2d::enumKeyCodes key);

	void setupLevelInfo();
	void closeTextInputs();
	void updateDescText(char const* text);
	void verifyLevelName();

	void onEdit(cocos2d::CCObject* sender);
	void onPlay(cocos2d::CCObject* sender);
	void playStep2();
	void playStep3();
	void onTest(cocos2d::CCObject* sender);
	void onShare(cocos2d::CCObject* sender);
	void onHelp(cocos2d::CCObject* sender);
	void onBack(cocos2d::CCObject* sender);
	void onLevelInfo(cocos2d::CCObject* sender);
	void onClone();
	void onDelete();
	void confirmClone(cocos2d::CCObject* sender);
	void confirmDelete(cocos2d::CCObject* sender);

	cocos2d::CCMenu* m_buttonMenu; // 0x120
	GJGameLevel* m_level; // 0x124
	TextArea* m_descText; // 0x128
	cocos2d::CCArray* m_textInputs; // 0x12c
	bool m_isBusy; // 0x130
	int m_levelType; // 0x134 (GJGameLevel::getLevelType, set in init)
	std::string m_levelName; // 0x138, the level's name when init ran (verifyLevelName compares against it)
};

#endif /* defined(_EDIT_LEVEL_LAYER_H) */
