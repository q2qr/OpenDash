#ifndef _EDIT_LEVEL_LAYER_H
#define _EDIT_LEVEL_LAYER_H

#include "cocos2d.h"
#include "GJGameLevel.h"
#include "FLAlertLayer.h"
#include "RT_COCOS/CCTextInputNode.h"

class TextArea;

// size 0x12c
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

	void onEdit(cocos2d::CCObject* sender);
	void onPlay(cocos2d::CCObject* sender);
	void onTest(cocos2d::CCObject* sender);
	void onShare(cocos2d::CCObject* sender);
	void onHelp(cocos2d::CCObject* sender);
	void onBack(cocos2d::CCObject* sender);
	void onClone();
	void onDelete();
	void confirmClone(cocos2d::CCObject* sender);
	void confirmDelete(cocos2d::CCObject* sender);

	cocos2d::CCMenu* m_buttonMenu; // 0x114
	GJGameLevel* m_level; // 0x118
	TextArea* m_descText; // 0x11c
	cocos2d::CCArray* m_textInputs; // 0x120
	bool m_isBusy; // 0x124
	int m_levelType; // 0x128 (GJGameLevel::getLevelType, set in init)
};

#endif /* defined(_EDIT_LEVEL_LAYER_H) */
