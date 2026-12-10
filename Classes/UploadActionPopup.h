#ifndef _UPLOAD_ACTION_POPUP_H_
#define _UPLOAD_ACTION_POPUP_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"

class UploadActionPopup;
class TextArea;
class LoadingCircle;
class CCMenuItemSpriteExtra;

// groups.txt puts UploadPopupDelegate with the editor group; it is defined here (guarded) because
// UploadActionPopup needs it. vtable (2.011): onClosePopup only, called through slot 0.
#ifndef _UPLOAD_POPUP_DELEGATE_H
#define _UPLOAD_POPUP_DELEGATE_H
class UploadPopupDelegate {
public:
	virtual void onClosePopup(UploadActionPopup* popup) {}
};
#endif

// size 0x1d8 (2.011)
class UploadActionPopup : public FLAlertLayer {
public:
	UploadActionPopup();
	virtual ~UploadActionPopup();
	static UploadActionPopup* create(UploadPopupDelegate* delegate, std::string text);
	bool init(UploadPopupDelegate* delegate, std::string text);

	virtual void keyBackClicked();

	void closePopup();
	void onClose(cocos2d::CCObject* sender);
	void showFailMessage(std::string text);
	void showSuccessMessage(std::string text);

	CC_SYNTHESIZE(UploadPopupDelegate*, m_delegate, Delegate); // 0x1c8
	TextArea* m_textArea; // 0x1cc
	LoadingCircle* m_loadingCircle; // 0x1d0
	CCMenuItemSpriteExtra* m_closeBtn; // 0x1d4
};

#endif
