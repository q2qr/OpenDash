#ifndef _SHARE_COMMENT_LAYER_H_
#define _SHARE_COMMENT_LAYER_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "RT_COCOS/CCTextInputNode.h"
#include "UploadActionDelegate.h"
#include "UploadActionPopup.h"
#include "GameLevelManager.h"

class TextArea;

// size 0x1fc (2.011)
class ShareCommentLayer : public FLAlertLayer, public TextInputDelegate, public UploadActionDelegate, public UploadPopupDelegate {
public:
	ShareCommentLayer();
	virtual ~ShareCommentLayer();
	static ShareCommentLayer* create(std::string title, int charLimit, CommentType type, int id);
	bool init(std::string title, int charLimit, CommentType type, int id);

	virtual void registerWithTouchDispatcher();
	virtual void keyBackClicked();
	// declared in this order to match the primary vtable (0x2b4..0x2c8)
	virtual void textInputOpened(CCTextInputNode* input);
	virtual void textInputClosed(CCTextInputNode* input);
	virtual void textChanged(CCTextInputNode* input);
	virtual void uploadActionFinished(int id, int type);
	virtual void uploadActionFailed(int id, int type);
	virtual void onClosePopup(UploadActionPopup* popup);

	void onClose(cocos2d::CCObject* sender);
	void onShare(cocos2d::CCObject* sender);
	void updateCharCountLabel();
	void updateDescText(const char* text);

	int m_charLimit; // 0x1d4
	int m_id; // 0x1d8, level ID for level comments, account ID for friend requests
	CommentType m_commentType; // 0x1dc; 2 = friend request message
	TextArea* m_descText; // 0x1e0
	CCTextInputNode* m_commentInput; // 0x1e4
	std::string m_commentText; // 0x1e8
	std::string m_placeholder; // 0x1ec
	cocos2d::CCLabelBMFont* m_charCountLabel; // 0x1f0
	UploadActionPopup* m_uploadPopup; // 0x1f4
	bool m_actionFinished; // 0x1f8
};

#endif
