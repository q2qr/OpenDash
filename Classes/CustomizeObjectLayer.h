#ifndef _CUSTOMIZE_OBJECT_LAYER_H_
#define _CUSTOMIZE_OBJECT_LAYER_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "RT_COCOS/CCTextInputNode.h"
#include "HSVWidgetPopup.h"
#include "ColorSelectPopup.h"
#include "GJColorSetupLayer.h"

class GameObject;
class ButtonSprite;
class CCMenuItemSpriteExtra;
class CCMenuItemToggler;
class ColorChannelSprite;

// 2.011: size 0x244 (operator new in CustomizeObjectLayer::create @0x3c7bc0; ctor inlined there).
// vptrs: TextInputDelegate 0x1c8, HSVWidgetPopupDelegate 0x1cc, ColorSelectDelegate 0x1d0,
// ColorSetupDelegate 0x1d4
class CustomizeObjectLayer : public FLAlertLayer, public TextInputDelegate, public HSVWidgetPopupDelegate,
	public ColorSelectDelegate, public ColorSetupDelegate {
public:
	CustomizeObjectLayer();
	virtual ~CustomizeObjectLayer();
	static CustomizeObjectLayer* create(GameObject* object, cocos2d::CCArray* objects);
	bool init(GameObject* object, cocos2d::CCArray* objects);

	virtual void keyBackClicked();

	// declaration order = vtable order (0x2b4..0x2c8)
	virtual void textInputOpened(CCTextInputNode* input);
	virtual void textInputClosed(CCTextInputNode* input);
	virtual void textChanged(CCTextInputNode* input);
	virtual void hsvPopupClosed(HSVWidgetPopup* popup, cocos2d::ccHSVValue hsv);
	virtual void colorSelectClosed(ColorSelectPopup* popup);
	virtual void colorSetupClosed(int colorID);

	void onClose(cocos2d::CCObject* sender);
	void onBreakApart(cocos2d::CCObject* sender);
	void onBrowse(cocos2d::CCObject* sender);
	void onCopy(cocos2d::CCObject* sender);
	void onPaste(cocos2d::CCObject* sender);
	void onClear(cocos2d::CCObject* sender);
	void onHSV(cocos2d::CCObject* sender);
	void onEditColor(cocos2d::CCObject* sender);
	void onUpdateCustomColor(cocos2d::CCObject* sender);
	void onSelectColor(cocos2d::CCObject* sender);
	void onSelectMode(cocos2d::CCObject* sender);
	void onNextColorChannel(cocos2d::CCObject* sender);

	CCMenuItemToggler* createToggleButton(std::string text, cocos2d::SEL_MenuHandler selector, bool toggled, cocos2d::CCMenu* menu, cocos2d::CCPoint pos);
	void determineStartValues();
	cocos2d::ccHSVValue getHSV();
	void updateHSVButtons();
	void updateChannelLabel(int channel);
	int getActiveMode(bool includeDefault);
	void updateColorSprite();
	void updateCustomColorLabels();
	ButtonSprite* getButtonByTag(int tag);
	void updateSelected(int channel);
	void highlightSelected(ButtonSprite* sprite);
	void updateCurrentSelection();
	void toggleVisible();

	GameObject* m_targetObject; // 0x1d8 (not retained)
	cocos2d::CCArray* m_targetObjects; // 0x1dc (retained; only built when m_targetObject is NULL)
	cocos2d::CCArray* m_colorButtons; // 0x1e0 (retained; the color ButtonSprites)
	cocos2d::CCArray* m_colorNodes; // 0x1e4 (retained; hidden in text mode)
	cocos2d::CCArray* m_textNodes; // 0x1e8 (retained; shown only in text mode)
	cocos2d::CCArray* m_unkArray1ec; // 0x1ec (TODO: unknown; 2.011 init creates and retains it, nothing else uses it)
	cocos2d::CCArray* m_toggleNodes; // 0x1f0 (retained; createToggleButton output)
	int m_selectedMode; // 0x1f4 (1 base, 2 detail, 3 text)
	int m_customColorChannel; // 0x1f8
	bool m_hasBase; // 0x1fc
	bool m_hasDetail; // 0x1fd
	CCMenuItemSpriteExtra* m_baseButton; // 0x200
	CCMenuItemSpriteExtra* m_detailButton; // 0x204
	CCMenuItemSpriteExtra* m_textButton; // 0x208
	CCMenuItemSpriteExtra* m_baseHSVButton; // 0x20c
	CCMenuItemSpriteExtra* m_detailHSVButton; // 0x210
	cocos2d::CCLabelBMFont* m_titleLabel; // 0x214
	cocos2d::CCLabelBMFont* m_channelLabel; // 0x218
	CCTextInputNode* m_customColorInput; // 0x21c
	CCTextInputNode* m_textInput; // 0x220
	ButtonSprite* m_customColorButtonSprite; // 0x224
	CCMenuItemSpriteExtra* m_customColorButton; // 0x228
	CCMenuItemSpriteExtra* m_arrowUpButton; // 0x22c
	CCMenuItemSpriteExtra* m_arrowDownButton; // 0x230
	cocos2d::extension::CCScale9Sprite* m_customColorInputBG; // 0x234
	ColorChannelSprite* m_colorSprite; // 0x238
	CCMenuItemSpriteExtra* m_colorSpriteButton; // 0x23c
	bool m_showTextInput; // 0x240
	bool m_blockTextUpdates; // 0x241
};

#endif
