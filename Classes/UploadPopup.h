#ifndef _UPLOAD_POPUP_H_
#define _UPLOAD_POPUP_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "LevelUploadDelegate.h"

class GJGameLevel;
class TextArea;
class LoadingCircle;
class CCMenuItemSpriteExtra;

// size 0x1b8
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

	void onClose(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onBack(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onReturnToLevel(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments

	GJGameLevel* m_level; // 0x1a8
	TextArea* m_textArea; // 0x1ac
	LoadingCircle* m_loadingCircle; // 0x1b0
	CCMenuItemSpriteExtra* m_backBtn; // 0x1b4
};

#endif
