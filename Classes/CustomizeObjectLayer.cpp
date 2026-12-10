#include "CustomizeObjectLayer.h"
#include "GameObject.h"
#include "GJSpriteColor.h"
#include "GameManager.h"
#include "LevelEditorLayer.h"
#include "LevelSettingsObject.h"
#include "GJEffectManager.h"
#include "ColorChannelSprite.h"
#include "GJSpecialColorSelect.h"
#include "InfoAlertButton.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "RT_COCOS/CCMenuItemToggler.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x3c7bc0)
CustomizeObjectLayer::CustomizeObjectLayer()
{
	m_targetObject = NULL;
	m_targetObjects = NULL;
	m_colorButtons = NULL;
	m_selectedMode = 1;
	m_customColorChannel = 10;
	m_hasBase = false;
	m_hasDetail = false;
	m_baseHSVButton = NULL;
	m_detailHSVButton = NULL;
	m_showTextInput = false;
	m_blockTextUpdates = false;
}

// 0x3c3580
CustomizeObjectLayer::~CustomizeObjectLayer()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
	CC_SAFE_RELEASE(m_targetObjects);
	CC_SAFE_RELEASE(m_colorButtons);
	CC_SAFE_RELEASE(m_colorNodes);
	CC_SAFE_RELEASE(m_textNodes);
	CC_SAFE_RELEASE(m_toggleNodes);
}

// 0x3c7bc0
CustomizeObjectLayer* CustomizeObjectLayer::create(GameObject* object, CCArray* objects)
{
	CustomizeObjectLayer* ret = new CustomizeObjectLayer();
	if (ret->init(object, objects)) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return NULL;
}

// 0x3c5460
bool CustomizeObjectLayer::init(GameObject* object, CCArray* objects)
{
	if (!initWithColor(ccc4(0, 0, 0, 75)))
		return false;

	if (object) {
		m_targetObject = object;
	} else {
		m_targetObjects = CCArray::create();
		m_targetObjects->retain();
		if (objects) {
			for (unsigned int i = 0; i < objects->count(); i++) {
				GameObject* obj = (GameObject*)objects->objectAtIndex(i);
				if (obj->canChangeCustomColor())
					m_targetObjects->addObject(obj);
			}
		}
	}

	m_blockTextUpdates = true;
	m_showInstant = true;
	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);
	setTouchEnabled(true);
	setKeypadEnabled(true);
	setOpacity(200);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setContentSize(CCSize(360, 240));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	m_titleLabel = CCLabelBMFont::create(" ", "goldFont.fnt");
	m_titleLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 120.0f - 25.0f));
	m_internalLayer->addChild(m_titleLabel);

	m_colorNodes = CCArray::create();
	m_colorNodes->retain();
	m_textNodes = CCArray::create();
	m_textNodes->retain();
	m_unkArray1ec = CCArray::create();
	m_unkArray1ec->retain();
	m_toggleNodes = CCArray::create();
	m_toggleNodes->retain();

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);
	m_internalLayer->setPosition(ccp(0, -15));
	m_controlTouchID = -1;

	CCMenuItemSpriteExtra* okButton = CCMenuItemSpriteExtra::create(ButtonSprite::create("OK"), NULL, this, menu_selector(CustomizeObjectLayer::onClose));
	m_buttonMenu->addChild(okButton);
	okButton->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 120.0f + 25.0f));

	InfoAlertButton* infoButton = InfoAlertButton::create("Help",
		"<cg>Select color channel to use for this object(s).</c>\n"
		"<cy>Edit the selected channel in the bottom right.</c>\n"
		"<cl>Next free selectes an unused color channel.</c>\n"
		"<cp>Use HSV to modify the color of the object.</c>\n"
		"<co>Copy the color configuration to quickly apply to other objects</c>", 1.0f);
	m_buttonMenu->addChild(infoButton);
	infoButton->setPosition(m_buttonMenu->convertToNodeSpace(m_internalLayer->convertToWorldSpace(
		ccp(winSize.width * 0.5f + 180.0f - 18.0f, winSize.height * 0.5f + 120.0f - 18.0f))));

	CCPoint center = m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	determineStartValues();

	m_baseButton = CCMenuItemSpriteExtra::create(ButtonSprite::create("Base", 70, 0, 0.6f, true, "bigFont.fnt", "GJ_button_04.png", 30.0f),
		NULL, this, menu_selector(CustomizeObjectLayer::onSelectMode));
	m_buttonMenu->addChild(m_baseButton);
	m_baseButton->setPosition(m_buttonMenu->convertToNodeSpace(
		ccp(winSize.width * 0.5f - 180.0f + 35.0f + 8.0f, winSize.height * 0.5f + 120.0f + 19.0f - 15.0f)));
	m_baseButton->setTag(1);

	m_detailButton = CCMenuItemSpriteExtra::create(ButtonSprite::create("Detail", 70, 0, 0.6f, true, "bigFont.fnt", "GJ_button_04.png", 30.0f),
		NULL, this, menu_selector(CustomizeObjectLayer::onSelectMode));
	m_buttonMenu->addChild(m_detailButton);
	m_detailButton->setPosition(m_baseButton->getPosition() + ccp(95, 0));
	m_detailButton->setTag(2);

	if (!m_hasDetail) {
		m_detailButton->setEnabled(false);
		m_detailButton->setVisible(false);
	} else if (!m_hasBase) {
		m_detailButton->setPosition(m_baseButton->getPosition());
		m_baseButton->setEnabled(false);
		m_baseButton->setVisible(false);
	}

	m_channelLabel = CCLabelBMFont::create("1", "goldFont.fnt");
	m_channelLabel->setScale(0.75f);
	m_channelLabel->setAnchorPoint(ccp(1.0f, 0.5f));
	m_internalLayer->addChild(m_channelLabel, 10);
	m_channelLabel->setPosition(ccp(winSize.width * 0.5f + 130.0f, winSize.height * 0.5f - 91.0f));
	m_colorNodes->addObject(m_channelLabel);

	m_baseHSVButton = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_hsvBtn_001.png"), NULL, this, menu_selector(CustomizeObjectLayer::onHSV));
	m_baseHSVButton->setTag(2);
	m_buttonMenu->addChild(m_baseHSVButton);
	m_detailHSVButton = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_hsvBtn_001.png"), NULL, this, menu_selector(CustomizeObjectLayer::onHSV));
	m_detailHSVButton->setTag(3);
	m_buttonMenu->addChild(m_detailHSVButton);
	m_baseHSVButton->setPosition(m_buttonMenu->convertToNodeSpace(
		ccp(winSize.width * 0.5f - 180.0f + 25.0f, winSize.height * 0.5f + 120.0f - 40.0f)));
	m_detailHSVButton->setPosition(m_baseHSVButton->getPosition());
	m_baseHSVButton->setVisible(false);
	m_detailHSVButton->setVisible(false);
	updateHSVButtons();

	m_textButton = CCMenuItemSpriteExtra::create(ButtonSprite::create("Text", 70, 0, 0.6f, true, "bigFont.fnt", "GJ_button_04.png", 30.0f),
		NULL, this, menu_selector(CustomizeObjectLayer::onSelectMode));
	m_buttonMenu->addChild(m_textButton);
	m_textButton->setPosition(m_buttonMenu->convertToNodeSpace(
		ccp(winSize.width * 0.5f + 180.0f - 35.0f - 8.0f, winSize.height * 0.5f + 120.0f + 19.0f - 15.0f)));
	m_textButton->setTag(3);
	if (!m_targetObject || m_targetObject->getObjectKey() != 914) {
		m_textButton->setEnabled(false);
		m_textButton->setVisible(false);
	}

	m_colorButtons = CCArray::create();
	m_colorButtons->retain();

	ButtonSprite* p1Spr = ButtonSprite::create("P-Col 1", 220, 0, 0.4f, false, "bigFont.fnt", "GJ_button_04.png", 25.0f);
	CCMenuItemSpriteExtra* p1Button = CCMenuItemSpriteExtra::create(p1Spr, NULL, this, menu_selector(CustomizeObjectLayer::onSelectColor));
	p1Button->setTag(1005);
	p1Spr->setTag(1005);
	m_buttonMenu->addChild(p1Button);
	m_colorButtons->addObject(p1Spr);
	m_colorNodes->addObject(p1Button);

	ButtonSprite* p2Spr = ButtonSprite::create("P-Col 2", 220, 0, 0.4f, false, "bigFont.fnt", "GJ_button_04.png", 25.0f);
	CCMenuItemSpriteExtra* p2Button = CCMenuItemSpriteExtra::create(p2Spr, NULL, this, menu_selector(CustomizeObjectLayer::onSelectColor));
	p2Button->setTag(1006);
	p2Spr->setTag(1006);
	m_buttonMenu->addChild(p2Button);
	m_colorButtons->addObject(p2Spr);
	m_colorNodes->addObject(p2Button);

	ButtonSprite* lbgSpr = ButtonSprite::create("Light BG", 220, 0, 0.4f, false, "bigFont.fnt", "GJ_button_04.png", 25.0f);
	CCMenuItemSpriteExtra* lbgButton = CCMenuItemSpriteExtra::create(lbgSpr, NULL, this, menu_selector(CustomizeObjectLayer::onSelectColor));
	lbgButton->setTag(1007);
	lbgSpr->setTag(1007);
	m_buttonMenu->addChild(lbgButton);
	m_colorButtons->addObject(lbgSpr);
	m_colorNodes->addObject(lbgButton);

	ButtonSprite* defSpr = ButtonSprite::create("Default", 220, 0, 0.4f, false, "bigFont.fnt", "GJ_button_04.png", 25.0f);
	CCMenuItemSpriteExtra* defButton = CCMenuItemSpriteExtra::create(defSpr, NULL, this, menu_selector(CustomizeObjectLayer::onSelectColor));
	defButton->setTag(0);
	defSpr->setTag(0);
	m_buttonMenu->addChild(defButton);
	m_colorButtons->addObject(defSpr);
	m_colorNodes->addObject(defButton);

	p1Button->setPosition(ccp(-135, 25) + center);
	p2Button->setPosition(ccp(-45, 25) + center);
	lbgButton->setPosition(ccp(45, 25) + center);
	defButton->setPosition(ccp(135, 25) + center);

	ButtonSprite* spr = NULL;
	CCMenuItemSpriteExtra* button = NULL;
	for (int i = 1; ; i++) {
		spr = ButtonSprite::create(CCString::createWithFormat("%i", i)->getCString(), 30, 0, 0.4f, true, "bigFont.fnt", "GJ_button_04.png", 25.0f);
		button = CCMenuItemSpriteExtra::create(spr, NULL, this, menu_selector(CustomizeObjectLayer::onSelectColor));
		spr->setTag(i);
		button->setTag(i);
		m_buttonMenu->addChild(button);
		m_colorButtons->addObject(spr);
		m_colorNodes->addObject(button);
		int idx = i - 1;
		int row = idx / 5;
		int col = idx - row * 5;
		button->setPosition(ccp(col * 65.0f - 130.0f, 25.0f - ((int)floorf((float)row) + 1) * 40.0f) + center);
		if (i == 10)
			break;
	}
	m_customColorButton = button;
	m_customColorButtonSprite = spr;
	m_customColorButtonSprite->setTag(1008);
	m_customColorButton->setTag(1008);
	m_customColorButtonSprite->setString("+");

	CCPoint inputPos(CCDirector::sharedDirector()->getScreenRight() - 30.0f, winSize.height * 0.5f);
	CCRect inputRect(0, 0, 40, 40);
	m_customColorInputBG = CCScale9Sprite::create("square02_small.png", inputRect);
	m_customColorInputBG->setContentSize(CCSize(50, 30));
	m_internalLayer->addChild(m_customColorInputBG, -1);
	m_customColorInputBG->setPosition(inputPos);

	m_customColorInput = CCTextInputNode::create(100, 40, "Num", "Thonburi", 24, "bigFont.fnt");
	m_internalLayer->addChild(m_customColorInput, 20);
	m_customColorInput->setPosition(inputPos);
	m_customColorInput->setMaxLabelScale(0.6f);
	m_customColorInput->setMaxLabelWidth(200);
	m_customColorInput->getTextField()->setVisible(false);
	m_customColorInput->setCharLimit(3);
	m_customColorInput->setAllowedChars("0123456789");
	m_customColorInput->setLabelPlaceholderColor(ccc3(120, 170, 240));
	m_customColorInput->setLabelPlaceholderScale(0.5f);
	m_customColorInput->setDelegate(this);
	m_customColorInput->setTag(0);

	m_customColorButtonSprite->setString("++");

	CCPoint arrowPos = m_buttonMenu->convertToNodeSpace(inputPos + ccp(0, -15));

	CCSprite* upSpr = CCSprite::createWithSpriteFrameName("edit_leftBtn_001.png");
	upSpr->setScale(1.4f);
	upSpr->setRotation(90);
	m_arrowUpButton = CCMenuItemSpriteExtra::create(upSpr, NULL, this, menu_selector(CustomizeObjectLayer::onUpdateCustomColor));
	m_buttonMenu->addChild(m_arrowUpButton);
	m_arrowUpButton->setTag(1);
	m_arrowUpButton->setPosition(arrowPos + ccp(0, 40));
	m_arrowUpButton->setSizeMult(2.0f);

	CCSprite* downSpr = CCSprite::createWithSpriteFrameName("edit_rightBtn_001.png");
	downSpr->setScale(1.4f);
	downSpr->setRotation(90);
	m_arrowDownButton = CCMenuItemSpriteExtra::create(downSpr, NULL, this, menu_selector(CustomizeObjectLayer::onUpdateCustomColor));
	m_buttonMenu->addChild(m_arrowDownButton);
	m_arrowDownButton->setTag(2);
	m_arrowDownButton->setPosition(arrowPos + ccp(0, -40));
	m_arrowDownButton->setSizeMult(2.0f);

	m_customColorChannel = GameManager::sharedState()->getLastCustomColorIdx();
	updateCustomColorLabels();

	m_colorSprite = ColorChannelSprite::create();
	m_colorSpriteButton = CCMenuItemSpriteExtra::create(m_colorSprite, NULL, this, menu_selector(CustomizeObjectLayer::onEditColor));
	m_buttonMenu->addChild(m_colorSpriteButton);
	m_colorSpriteButton->setPosition(m_buttonMenu->convertToNodeSpace(
		ccp(winSize.width * 0.5f + 180.0f - 25.0f, winSize.height * 0.5f - 120.0f + 12.0f)));
	m_colorNodes->addObject(m_colorSpriteButton);

	CCPoint textPos(winSize.width * 0.5f, winSize.height * 0.5f + 50.0f);
	CCScale9Sprite* textBG = CCScale9Sprite::create("square02_small.png", inputRect);
	textBG->setOpacity(100);
	CCSize textBGSize = CCSize(240, 30);
	textBG->setContentSize(textBGSize);
	m_internalLayer->addChild(textBG, -1);
	textBG->setPosition(textPos);
	m_textNodes->addObject(textBG);
	textBG->setVisible(false);

	int fontIdx = GameManager::sharedState()->getLoadedFontIdx();
	m_textInput = CCTextInputNode::create(240, 40, "Text", "Thonburi", 24, GameManager::sharedState()->getFontFile(fontIdx));
	m_internalLayer->addChild(m_textInput, 20);
	m_textInput->setPosition(textPos);
	m_textInput->setMaxLabelScale(0.6f);
	m_textInput->setMaxLabelWidth(240);
	m_textInput->getTextField()->setVisible(false);
	m_textInput->setCharLimit(20);
	m_textInput->setAllowedChars(" abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.,-!?:;)(/\\\"'`*=+-_%[]<>|@&^#{}%$~");
	m_textInput->setLabelPlaceholderColor(ccc3(120, 170, 240));
	m_textInput->setLabelPlaceholderScale(0.5f);
	m_textInput->setDelegate(this);
	m_textInput->setTag(1);
	m_textInput->setVisible(false);
	m_textInput->setTouchEnabled(false);

	if (m_targetObject && m_targetObject->getObjectKey() == 914)
		m_textInput->setString(m_targetObject->getTextBlockString());

	CCMenuItemSpriteExtra* splitButton = CCMenuItemSpriteExtra::create(ButtonSprite::create("Split", 40, 0, 0.6f, true, "bigFont.fnt", "GJ_button_04.png", 30.0f),
		NULL, this, menu_selector(CustomizeObjectLayer::onBreakApart));
	m_buttonMenu->addChild(splitButton);
	m_textNodes->addObject(splitButton);
	splitButton->setPosition(m_buttonMenu->convertToNodeSpace(
		ccp(winSize.width * 0.5f + 180.0f - 36.0f, winSize.height * 0.5f - 120.0f + 10.0f)));

	CCMenuItemSpriteExtra* clearButton = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_resetBtn_001.png"),
		NULL, this, menu_selector(CustomizeObjectLayer::onClear));
	m_buttonMenu->addChild(clearButton);
	m_textNodes->addObject(clearButton);
	clearButton->setPosition(m_buttonMenu->convertToNodeSpace(
		ccp(winSize.width * 0.5f + 120.0f + 24.0f, winSize.height * 0.5f + 35.0f)));

	CCMenuItemSpriteExtra* nextFreeButton = CCMenuItemSpriteExtra::create(ButtonSprite::create("Next Free", 50, 0, 0.7f, true, "goldFont.fnt", "GJ_button_04.png", 25.0f),
		NULL, this, menu_selector(CustomizeObjectLayer::onNextColorChannel));
	m_buttonMenu->addChild(nextFreeButton);
	nextFreeButton->setPosition(m_buttonMenu->convertToNodeSpace(
		ccp(winSize.width * 0.5f - 180.0f + 42.0f, winSize.height * 0.5f - 120.0f + 8.0f)));
	m_colorNodes->addObject(nextFreeButton);

	CCPoint copyPos = m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f + 210.0f, winSize.height * 0.5f + 142.0f));
	ButtonSprite* copySpr = ButtonSprite::create("Copy", 35, 0, 0.5f, true, "goldFont.fnt", "GJ_button_04.png", 25.0f);
	ButtonSprite* pasteSpr = ButtonSprite::create("Paste", 35, 0, 0.5f, true, "goldFont.fnt", "GJ_button_04.png", 25.0f);
	CCMenuItemSpriteExtra* copyButton = CCMenuItemSpriteExtra::create(copySpr, NULL, this, menu_selector(CustomizeObjectLayer::onCopy));
	CCMenuItemSpriteExtra* pasteButton = CCMenuItemSpriteExtra::create(pasteSpr, NULL, this, menu_selector(CustomizeObjectLayer::onPaste));
	if (object) {
		m_buttonMenu->addChild(copyButton);
		copyButton->setPosition(copyPos);
		m_buttonMenu->addChild(pasteButton);
		CCPoint pastePos(copyPos);
		pastePos = pastePos + ccp(0, -31);
		pasteButton->setPosition(pastePos);
	} else if (GameManager::sharedState()->getEditorLayer()->canPasteState()) {
		m_buttonMenu->addChild(pasteButton);
		CCPoint pastePos(copyPos);
		pasteButton->setPosition(pastePos);
	}

	CCMenuItemSpriteExtra* browseButton = CCMenuItemSpriteExtra::create(ButtonSprite::create("Browse", 35, 0, 0.5f, true, "goldFont.fnt", "GJ_button_04.png", 25.0f),
		NULL, this, menu_selector(CustomizeObjectLayer::onBrowse));
	m_buttonMenu->addChild(browseButton);
	browseButton->setPosition(m_buttonMenu->convertToNodeSpace(
		ccp(winSize.width * 0.5f + 210.0f, winSize.height * 0.5f - 140.0f)));

	if (m_hasBase)
		onSelectMode(m_baseButton);
	else
		onSelectMode(m_detailButton);

	m_blockTextUpdates = false;
	return true;
}

// 0x3c32e0
void CustomizeObjectLayer::textInputClosed(CCTextInputNode* input)
{
	textChanged(input);
}

// 0x3c3300
void CustomizeObjectLayer::onClose(CCObject* sender)
{
	m_customColorInput->setDelegate(NULL);
	m_customColorInput->onClickTrackNode(false);
	m_textInput->onClickTrackNode(false);
	m_textInput->setDelegate(NULL);
	GameManager::sharedState()->setLastCustomColorIdx(m_customColorChannel);
	// TODO(EditorUI::updateObjectInfoLabel): needed here
	// GameManager::sharedState()->getEditorLayer()->getUILayer()->updateObjectInfoLabel();
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

// 0x3c3400
void CustomizeObjectLayer::keyBackClicked()
{
	onClose(NULL);
}

// 0x3c3430
void CustomizeObjectLayer::onBreakApart(CCObject* sender)
{
	if (m_targetObject) {
		onClose(NULL);
		GameManager::sharedState()->getEditorLayer()->breakApartTextObject(m_targetObject);
	}
}

// 0x3c34a0
void CustomizeObjectLayer::onBrowse(CCObject* sender)
{
	GJColorSetupLayer* layer = GJColorSetupLayer::create(GameManager::sharedState()->getEditorLayer()->getLevelSettings());
	layer->setCloseOnSelect(true);
	layer->setDelegate(this);
	layer->show();
}

// 0x3c3520
void CustomizeObjectLayer::onCopy(CCObject* sender)
{
	GameManager::sharedState()->getEditorLayer()->copyObjectState(m_targetObject);
}

// 0x3c7dc0
void CustomizeObjectLayer::onPaste(CCObject* sender)
{
	GameManager::sharedState()->getEditorLayer()->pasteColorState(m_targetObject, m_targetObjects);
	updateCurrentSelection();
	updateColorSprite();
	updateChannelLabel(getActiveMode(true));
	updateHSVButtons();
}

// 0x3c3720
void CustomizeObjectLayer::onClear(CCObject* sender)
{
	if (m_targetObject) {
		m_blockTextUpdates = true;
		m_targetObject->updateTextObject("", false);
		m_textInput->setString("");
		m_blockTextUpdates = false;
	}
}

// 0x3c3860
void CustomizeObjectLayer::textInputOpened(CCTextInputNode* input)
{
	if (input->getTag() == 1 && input->getString() == "A") {
		onClear(NULL);
		input->updateLabel(" ");
	}
}

// 0x3c3a30
CCMenuItemToggler* CustomizeObjectLayer::createToggleButton(std::string text, SEL_MenuHandler selector, bool toggled, CCMenu* menu, CCPoint pos)
{
	CCSprite* onSpr = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
	CCSprite* offSpr = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");
	onSpr->setScale(0.8f);
	offSpr->setScale(0.8f);
	CCMenuItemToggler* toggler = CCMenuItemToggler::create(offSpr, onSpr, this, selector);
	toggler->toggle(toggled);
	menu->addChild(toggler);
	toggler->setPosition(menu->convertToNodeSpace(pos));
	toggler->setSizeMult(1.5f);
	m_toggleNodes->addObject(toggler);

	CCLabelBMFont* label = CCLabelBMFont::create(text.c_str(), "bigFont.fnt");
	m_internalLayer->addChild(label);
	label->setAnchorPoint(ccp(0, 0.5f));
	label->setPosition(m_internalLayer->convertToNodeSpace(pos + ccp(onSpr->getContentSize().width * 0.5f * 0.8f + 7.0f, 0)));
	label->setScale(0.5f);
	m_toggleNodes->addObject(label);
	return toggler;
}

// 0x3c3cc0
void CustomizeObjectLayer::determineStartValues()
{
	if (m_targetObject) {
		m_hasBase = m_targetObject->getRelativeSpriteColor(1) != NULL;
		m_hasDetail = m_targetObject->getRelativeSpriteColor(2) != NULL;
		return;
	}
	for (unsigned int i = 0; i < m_targetObjects->count(); i++) {
		GameObject* obj = (GameObject*)m_targetObjects->objectAtIndex(i);
		if (!m_hasBase)
			m_hasBase = obj->getRelativeSpriteColor(1) != NULL;
		if (!m_hasDetail)
			m_hasDetail = obj->getRelativeSpriteColor(2) != NULL;
		if (m_hasBase && m_hasDetail)
			break;
	}
}

// 0x3c3dc0
ccHSVValue CustomizeObjectLayer::getHSV()
{
	if (m_targetObject) {
		GJSpriteColor* color = m_targetObject->getRelativeSpriteColor(m_selectedMode);
		if (color)
			return color->getHSVValue();
		return ccHSVValueDefault;
	}

	ccHSVValue hsv = ccHSVValueDefault;
	bool found = false;
	for (unsigned int i = 0; i < m_targetObjects->count(); i++) {
		GameObject* obj = (GameObject*)m_targetObjects->objectAtIndex(i);
		GJSpriteColor* color = obj->getRelativeSpriteColor(m_selectedMode);
		if (!color)
			continue;
		ccHSVValue cur = color->getHSVValue();
		if (!found) {
			hsv = cur;
			found = true;
		} else if (cur.h != hsv.h || cur.s != hsv.s || cur.v != hsv.v
			|| cur.absoluteSaturation != hsv.absoluteSaturation || cur.absoluteBrightness != hsv.absoluteBrightness) {
			ccHSVValue mixed;
			mixed.h = -0.001f;
			mixed.s = 0;
			mixed.v = 0;
			mixed.absoluteSaturation = false;
			mixed.absoluteBrightness = false;
			return mixed;
		}
	}
	return hsv;
}

// 0x3c4010
void CustomizeObjectLayer::updateHSVButtons()
{
	int mode = m_selectedMode;
	m_selectedMode = 1;
	ccHSVValue baseHSV = getHSV();
	m_selectedMode = 2;
	ccHSVValue detailHSV = getHSV();
	m_selectedMode = mode;

	const ccHSVValue& def = ccHSVValueDefault;
	bool baseDefault = baseHSV.h == def.h && baseHSV.s == def.s && baseHSV.v == def.v
		&& baseHSV.absoluteSaturation == def.absoluteSaturation && baseHSV.absoluteBrightness == def.absoluteBrightness;
	bool detailDefault = detailHSV.h == def.h && detailHSV.s == def.s && detailHSV.v == def.v
		&& detailHSV.absoluteSaturation == def.absoluteSaturation && detailHSV.absoluteBrightness == def.absoluteBrightness;

	CCSpriteFrameCache* cache = CCSpriteFrameCache::sharedSpriteFrameCache();
	((CCSprite*)m_baseHSVButton->getNormalImage())->setDisplayFrame(
		cache->spriteFrameByName(baseDefault ? "GJ_hsvBtn_001.png" : "GJ_hsv2Btn_001.png"));
	((CCSprite*)m_detailHSVButton->getNormalImage())->setDisplayFrame(
		cache->spriteFrameByName(detailDefault ? "GJ_hsvBtn_001.png" : "GJ_hsv2Btn_001.png"));
}

// 0x3c41f0
void CustomizeObjectLayer::hsvPopupClosed(HSVWidgetPopup* popup, ccHSVValue hsv)
{
	int mode = (popup->getTag() != 2) + 1;
	if (m_targetObject) {
		GJSpriteColor* color = m_targetObject->getRelativeSpriteColor(mode);
		if (color)
			color->setHSVValue(hsv);
	} else {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++) {
			GJSpriteColor* color = ((GameObject*)m_targetObjects->objectAtIndex(i))->getRelativeSpriteColor(mode);
			if (color)
				color->setHSVValue(hsv);
		}
	}
	updateHSVButtons();
}

// 0x3c42f0
void CustomizeObjectLayer::onHSV(CCObject* sender)
{
	std::string title;
	if (((CCNode*)sender)->getTag() == 2 && m_hasBase)
		title = "Base HSV";
	else
		title = "Detail HSV";
	// note: getHSV reads the current m_selectedMode, not the sender's tag
	HSVWidgetPopup* popup = HSVWidgetPopup::create(getHSV(), this, title);
	popup->setTag(((CCNode*)sender)->getTag());
	popup->show();
}

// 0x3c4550
void CustomizeObjectLayer::updateChannelLabel(int channel)
{
	const char* text;
	if (channel > 999)
		text = GJSpecialColorSelect::textForColorIdx(channel);
	else if (channel <= 0)
		text = " ";
	else
		text = CCString::createWithFormat("%i", channel)->getCString();
	m_channelLabel->setString(text);
}

// 0x3c45c0
int CustomizeObjectLayer::getActiveMode(bool includeDefault)
{
	if (m_targetObject) {
		GJSpriteColor* color = m_targetObject->getRelativeSpriteColor(m_selectedMode);
		int mode = 0;
		if (color) {
			mode = color->getColorMode();
			if (!includeDefault && mode == color->getDefaultColorMode())
				mode = 0;
		}
		return mode;
	}

	int mode = -1;
	bool allDefault = !includeDefault;
	for (unsigned int i = 0; i < m_targetObjects->count(); i++) {
		GJSpriteColor* color = ((GameObject*)m_targetObjects->objectAtIndex(i))->getRelativeSpriteColor(m_selectedMode);
		if (!color)
			continue;
		int cur = color->getColorMode();
		if (allDefault)
			allDefault = cur == color->getDefaultColorMode();
		if (mode == -1) {
			mode = cur;
		} else if (cur != mode) {
			mode = -1;
			break;
		}
	}
	return allDefault ? 0 : mode;
}

// 0x3c4730
void CustomizeObjectLayer::updateColorSprite()
{
	if (m_selectedMode == 3) {
		m_colorSpriteButton->setVisible(false);
		return;
	}
	int mode = getActiveMode(true);
	GJEffectManager* effects = GameManager::sharedState()->getEditorLayer()->getLevelSettings()->getColorManager();
	if (mode > 0 && effects->colorExists(mode))
		m_colorSprite->updateValues(effects->getColorAction(mode));
	else
		m_colorSprite->updateValues(NULL);

	bool visible = mode > 0;
	switch (mode) {
	case 1005: case 1006: case 1007: case 1010: case 1011: case 1012:
		visible = false;
		break;
	}
	m_colorSpriteButton->setVisible(visible);
}

// 0x3c4870
void CustomizeObjectLayer::colorSelectClosed(ColorSelectPopup* popup)
{
	updateColorSprite();
}

// 0x3c48a0
void CustomizeObjectLayer::onEditColor(CCObject* sender)
{
	int mode = getActiveMode(true);
	GJEffectManager* effects = GameManager::sharedState()->getEditorLayer()->getLevelSettings()->getColorManager();
	ColorSelectPopup* popup = ColorSelectPopup::create(effects->getColorAction(mode));
	popup->setDelegate(this);
	popup->show();
}

// 0x3c4940
void CustomizeObjectLayer::updateCustomColorLabels()
{
	const char* text = CCString::createWithFormat("%i", m_customColorChannel)->getCString();
	m_customColorButtonSprite->setString(text);
	m_customColorInput->setString(text);
}

// 0x3c4a10
ButtonSprite* CustomizeObjectLayer::getButtonByTag(int tag)
{
	for (unsigned int i = 0; i < m_colorButtons->count(); i++) {
		ButtonSprite* spr = (ButtonSprite*)m_colorButtons->objectAtIndex(i);
		if (spr->getTag() == tag)
			return spr;
	}
	return NULL;
}

// 0x3c4a80
void CustomizeObjectLayer::updateSelected(int channel)
{
	bool reset = channel == 0;
	if (m_targetObject) {
		GJSpriteColor* color = m_targetObject->getRelativeSpriteColor(m_selectedMode);
		if (!color)
			return;
		if (reset)
			color->resetCustomColorMode();
		else
			color->setCustomColorMode(channel);
		m_targetObject->setNeedsReorder(true);
		return;
	}
	if (!m_targetObjects)
		return;
	for (unsigned int i = 0; i < m_targetObjects->count(); i++) {
		GameObject* obj = (GameObject*)m_targetObjects->objectAtIndex(i);
		GJSpriteColor* color = obj->getRelativeSpriteColor(m_selectedMode);
		if (!color)
			continue;
		if (reset)
			color->resetCustomColorMode();
		else
			color->setCustomColorMode(channel);
		obj->setNeedsReorder(true);
	}
}

// 0x3c4c10
void CustomizeObjectLayer::onUpdateCustomColor(CCObject* sender)
{
	m_blockTextUpdates = true;
	int channel = m_customColorChannel;
	if (((CCNode*)sender)->getTag() == 1)
		channel++;
	else
		channel--;
	if (channel < 10)
		channel = 10;
	if (channel > 999)
		channel = 999;
	m_customColorChannel = channel;
	updateCustomColorLabels();
	updateSelected(m_customColorChannel);
	m_blockTextUpdates = false;
	updateColorSprite();
	updateChannelLabel(m_customColorChannel);
}

// 0x3c4cd0
void CustomizeObjectLayer::textChanged(CCTextInputNode* input)
{
	if (m_blockTextUpdates)
		return;
	int tag = input->getTag();
	if (tag == 0) {
		m_customColorChannel = atoi(input->getString().c_str());
		m_customColorButtonSprite->setString(CCString::createWithFormat("%i", m_customColorChannel)->getCString());
		updateSelected(m_customColorChannel);
		updateColorSprite();
		updateChannelLabel(m_customColorChannel);
	} else if (tag == 1) {
		m_targetObject->updateTextObject(input->getString(), false);
	}
}

// 0x3c4ed0
void CustomizeObjectLayer::highlightSelected(ButtonSprite* sprite)
{
	for (unsigned int i = 0; i < m_colorButtons->count(); i++) {
		ButtonSprite* spr = (ButtonSprite*)m_colorButtons->objectAtIndex(i);
		spr->updateBGImage(spr->getTag() == 1008 ? "GJ_button_05.png" : "GJ_button_04.png");
	}
	bool custom = false;
	if (sprite) {
		sprite->updateBGImage("GJ_button_02.png");
		custom = sprite->getTag() == 1008;
	}
	m_arrowUpButton->setVisible(custom);
	m_arrowDownButton->setVisible(custom);
	m_customColorInput->setTouchEnabled(custom);
	m_customColorInput->setVisible(custom);
	m_customColorInputBG->setVisible(custom);
}

// 0x3c5000
void CustomizeObjectLayer::onSelectColor(CCObject* sender)
{
	CCMenuItemSpriteExtra* button = (CCMenuItemSpriteExtra*)sender;
	int tag = button->getTag();
	if (tag == 1008)
		tag = m_customColorChannel;
	updateSelected(tag);
	highlightSelected((ButtonSprite*)button->getNormalImage());
	updateColorSprite();
	updateChannelLabel(getActiveMode(true));
}

// 0x3c50a0
void CustomizeObjectLayer::updateCurrentSelection()
{
	int mode = getActiveMode(false);
	if ((unsigned int)(mode - 10) <= 989) {
		m_customColorChannel = mode;
		m_blockTextUpdates = true;
		updateCustomColorLabels();
		m_blockTextUpdates = false;
		mode = 1008;
	}
	highlightSelected(getButtonByTag(mode));
}

// 0x3c5120
void CustomizeObjectLayer::toggleVisible()
{
	m_showTextInput = m_selectedMode == 3;
	getActiveMode(false); // TODO: result unused in 2.011
	for (unsigned int i = 0; i < m_colorNodes->count(); i++)
		((CCNode*)m_colorNodes->objectAtIndex(i))->setVisible(!m_showTextInput);
	for (unsigned int i = 0; i < m_toggleNodes->count(); i++)
		((CCNode*)m_toggleNodes->objectAtIndex(i))->setVisible(!m_showTextInput);
	for (unsigned int i = 0; i < m_textNodes->count(); i++)
		((CCNode*)m_textNodes->objectAtIndex(i))->setVisible(m_showTextInput);
	m_textInput->setTouchEnabled(m_showTextInput);
	m_textInput->setVisible(m_showTextInput);
	updateCurrentSelection();
}

// 0x3c5270
void CustomizeObjectLayer::onSelectMode(CCObject* sender)
{
	m_selectedMode = ((CCNode*)sender)->getTag();
	if (m_selectedMode == 1)
		m_titleLabel->setString("Base Color");
	else if (m_selectedMode == 2)
		m_titleLabel->setString("Detail Color");
	else
		m_titleLabel->setString("Insert Text");

	((ButtonSprite*)m_baseButton->getNormalImage())->updateBGImage(m_selectedMode == 1 ? "GJ_button_03.png" : "GJ_button_04.png");
	((ButtonSprite*)m_detailButton->getNormalImage())->updateBGImage(m_selectedMode == 2 ? "GJ_button_03.png" : "GJ_button_04.png");
	((ButtonSprite*)m_textButton->getNormalImage())->updateBGImage(m_selectedMode == 3 ? "GJ_button_03.png" : "GJ_button_04.png");
	toggleVisible();
	m_baseHSVButton->setVisible(m_selectedMode == 1);
	m_baseHSVButton->setEnabled(m_selectedMode == 1);
	m_detailHSVButton->setVisible(m_selectedMode == 2);
	m_detailHSVButton->setEnabled(m_selectedMode == 2);
	updateHSVButtons();
	updateColorSprite();
	updateChannelLabel(getActiveMode(true));
}

// 0x3c7e60
void CustomizeObjectLayer::onNextColorChannel(CCObject* sender)
{
	int channel = GameManager::sharedState()->getEditorLayer()->getNextColorChannel();
	int tag = channel;
	if ((unsigned int)(channel - 10) <= 989) {
		m_customColorChannel = channel;
		m_blockTextUpdates = true;
		tag = 1008;
		updateCustomColorLabels();
		m_blockTextUpdates = false;
	}
	updateSelected(channel);
	highlightSelected(getButtonByTag(tag));
	updateColorSprite();
	updateChannelLabel(channel);
}

// 0x3c7f30
void CustomizeObjectLayer::colorSetupClosed(int colorID)
{
	updateSelected(colorID);
	int tag = colorID;
	if ((unsigned int)(colorID - 10) <= 989) {
		m_customColorChannel = colorID;
		m_blockTextUpdates = true;
		updateCustomColorLabels();
		m_blockTextUpdates = false;
		tag = 1008;
	}
	highlightSelected(getButtonByTag(tag));
	updateColorSprite();
	updateChannelLabel(colorID);
}
