#ifndef _EDIT_LEVEL_LAYER_H
#define _EDIT_LEVEL_LAYER_H

#include "cocos2d.h"
#include "GJGameLevel.h"
#include "FLAlertLayer.h"
#include "RT_COCOS/CCTextInputNode.h"
#include "UploadActionDelegate.h"
#include "UploadActionPopup.h"

class TextArea;

// 2.011: size 0x148 (operator new in EditLevelLayer::create @0x2eee80; ctor inlined there).
// vptrs: TextInputDelegate 0x118, FLAlertLayerProtocol 0x11c, UploadActionDelegate 0x120, UploadPopupDelegate 0x124
class EditLevelLayer : public cocos2d::CCLayer, public TextInputDelegate, public FLAlertLayerProtocol,
	public UploadActionDelegate, public UploadPopupDelegate {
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
	virtual void uploadActionFinished(int id, int type);
	virtual void uploadActionFailed(int id, int type);
	virtual void onClosePopup(UploadActionPopup* popup);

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
	void confirmMoveToTop(cocos2d::CCObject* sender);
	void onMoveToTop();
	void onUpdateDescription(cocos2d::CCObject* sender);

	cocos2d::CCMenu* m_buttonMenu; // 0x128
	GJGameLevel* m_level; // 0x12c
	TextArea* m_descText; // 0x130
	cocos2d::CCArray* m_textInputs; // 0x134
	bool m_isBusy; // 0x138
	int m_levelType; // 0x13c (GJGameLevel::getLevelType, set in init)
	std::string m_levelName; // 0x140, the level's name when init ran (verifyLevelName compares against it)
	UploadActionPopup* m_uploadPopup; // 0x144 (the "Updating description..." popup)
};

#endif /* defined(_EDIT_LEVEL_LAYER_H) */
