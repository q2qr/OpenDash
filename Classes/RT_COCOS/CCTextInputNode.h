#ifndef __GeometryDash__CCTextInputNode__
#define __GeometryDash__CCTextInputNode__

#include "cocos2d.h"
#include <string>

class CCTextInputNode;

class TextInputDelegate {
public:
	virtual void textChanged(CCTextInputNode* input);
	virtual void textInputOpened(CCTextInputNode* input);
	virtual void textInputClosed(CCTextInputNode* input);
	virtual void textInputShouldOffset(CCTextInputNode* input, float offset);
	virtual void textInputReturn(CCTextInputNode* input);
	virtual bool allowTextInput(CCTextInputNode* input);
};

class CCTextInputNode : public cocos2d::CCLayer, public cocos2d::CCIMEDelegate, public cocos2d::CCTextFieldDelegate {
public:
	CCTextInputNode();
	virtual ~CCTextInputNode();

	static CCTextInputNode* create(float width, float height, const char* placeholder, const char* textFont, int fontSize, const char* labelFont);
	bool init(float width, float height, const char* placeholder, const char* textFont, int fontSize, const char* labelFont);

	void setAllowedChars(std::string chars);
	std::string getString();
	void setString(std::string str);
	void updateLabel(std::string str);
	void refreshLabel();
	void updateBlinkLabel();
	void forceOffset();

	void setLabelNormalColor(cocos2d::ccColor3B color);
	void setLabelPlaceholderColor(cocos2d::ccColor3B color);
	void setLabelPlaceholderScale(float scale);
	void setMaxLabelWidth(float width);
	void setMaxLabelScale(float scale);

	virtual void visit();
	virtual bool ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	virtual void ccTouchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	virtual void ccTouchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	virtual void ccTouchCancelled(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	virtual void registerWithTouchDispatcher();

	// overrides CCTextFieldDelegate::textChanged() (slot 0x14, added in engine-robtop.patch); called by CCTextFieldTTF::setString / deleteBackward
	virtual void textChanged();
	virtual void onClickTrackNode(bool selected);
	virtual void keyboardWillShow(cocos2d::CCIMEKeyboardNotificationInfo& info);
	virtual void keyboardWillHide(cocos2d::CCIMEKeyboardNotificationInfo& info);
	virtual bool onTextFieldInsertText(cocos2d::CCTextFieldTTF* sender, const char* text, int nLen);
	virtual bool onTextFieldAttachWithIME(cocos2d::CCTextFieldTTF* sender);
	virtual bool onTextFieldDetachWithIME(cocos2d::CCTextFieldTTF* sender);

protected:
	std::string m_caption; // 0x114
	float m_keyboardOffset; // 0x118
	bool m_selected; // 0x11c
	bool m_keyboardPresent; // 0x11d
	std::string m_allowedChars; // 0x120
	float m_maxLabelWidth; // 0x124
	float m_maxLabelScale; // 0x128
	float m_placeholderScale; // 0x12c
	cocos2d::ccColor3B m_placeholderColor; // 0x130
	cocos2d::ccColor3B m_textColor; // 0x133
	// 1.93 (binary 0x144): repositioned by updateBlinkLabel, shown on attach / hidden on detach;
	// nothing in CCTextInputNode creates it (zeroed by the ctor).
	cocos2d::CCLabelBMFont* m_blinkLabel;

	CC_SYNTHESIZE_READONLY(cocos2d::CCTextFieldTTF*, m_textField, TextField); // 0x138
	CC_SYNTHESIZE(TextInputDelegate*, m_delegate, Delegate); // 0x13c
	CC_SYNTHESIZE(int, m_charLimit, CharLimit); // 0x140
	CC_SYNTHESIZE_READONLY(cocos2d::CCLabelBMFont*, m_label, Label); // 0x144
	CC_SYNTHESIZE(bool, m_profanityFilter, ProfanityFilter); // 0x148
	CC_SYNTHESIZE(bool, m_isPassword, IsPassword); // binary 0x159, label shows one bullet per char
	// 2.011 0x15e (vtable 0x274/0x278); set by forceOffset(): offsets via the delegate on attach instead of on keyboard show
	CC_SYNTHESIZE(bool, m_forceOffset, ForceOffset);

	CC_SYNTHESIZE(bool, m_clearAtZero, ClearAtZero); // 2.011: 0x120 (vtable 0x244/0x248); clears a <= 0 value on attach
};

#endif /* defined(__GeometryDash__CCTextInputNode__) */
