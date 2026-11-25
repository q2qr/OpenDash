#ifndef _SHARE_COMMENT_LAYER_H_
#define _SHARE_COMMENT_LAYER_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "RT_COCOS/CCTextInputNode.h"

class GJGameLevel;
class TextArea;

// size 0x1b8
class ShareCommentLayer : public FLAlertLayer, public TextInputDelegate {
public:
	ShareCommentLayer();
	virtual ~ShareCommentLayer();
	static ShareCommentLayer* create(GJGameLevel* level);
	bool init(GJGameLevel* level);

	virtual void registerWithTouchDispatcher();
	virtual void keyBackClicked();
	// declared in this order to match the primary vtable (0x27c, 0x280, 0x284)
	virtual void textInputOpened(CCTextInputNode* input);
	virtual void textInputClosed(CCTextInputNode* input);
	virtual void textChanged(CCTextInputNode* input);

	void onClose(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onShare(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void updateDescText(const char* text);

	GJGameLevel* m_level; // 0x1a8
	TextArea* m_descText; // 0x1ac
	CCTextInputNode* m_commentInput; // 0x1b0
	std::string m_commentText; // 0x1b4
};

#endif
