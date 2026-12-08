#ifndef _UPLOAD_POPUP_H_
#define _UPLOAD_POPUP_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "LevelUploadDelegate.h"

class GJGameLevel;
class TextArea;
class LoadingCircle;
class CCMenuItemSpriteExtra;

// 1.93: size 0x1d0
class UploadPopup : public FLAlertLayer, public LevelUploadDelegate {
public:
	UploadPopup();
	virtual ~UploadPopup();
	static UploadPopup* create(GJGameLevel* level);
	bool init(GJGameLevel* level);

	virtual void keyBackClicked();
	virtual void show();
	virtual void levelUploadFinished(GJGameLevel* level);
	virtual void levelUploadFailed(GJGameLevel* level);

	void onClose(cocos2d::CCObject* sender);
	void onBack(cocos2d::CCObject* sender);
	void onReturnToLevel(cocos2d::CCObject* sender);

	GJGameLevel* m_level; // 0x1c0
	TextArea* m_textArea; // 0x1c4
	LoadingCircle* m_loadingCircle; // 0x1c8
	CCMenuItemSpriteExtra* m_backBtn; // 0x1cc
};

#endif
