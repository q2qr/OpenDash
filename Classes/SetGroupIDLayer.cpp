#include "SetGroupIDLayer.h"
#include "GameObject.h"
#include "TeleportPortalObject.h"
#include "ButtonSprite.h"
#include "GameManager.h"
#include "GameToolbox.h"
#include "LevelEditorLayer.h"
#include "EditorUI.h"
#include "InfoAlertButton.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

// getNextFreeGroupID/setNextFreeGroupID (0x421180/0x421190): CC_SYNTHESIZE in the header

// inlined into create in the binary (0x4247c0)
SetGroupIDLayer::SetGroupIDLayer()
{
	m_targetObject = NULL;
	m_targetObjects = NULL;
	m_editorLayerLabel = NULL;
	m_zOrderLabel = NULL;
	m_groupIDInput = NULL;
	m_groupIDValue = 0;
	m_editorLayerValue = 0;
	m_editorLayer2Value = 0;
	m_zOrderValue = -1000;
	m_zLayerValue = 0;
	m_blockTextUpdates = false;
	m_removeGroupScheduled = false;
	m_dontFade = false;
	m_nextFreeGroupID = 0;
	// 0x1d4, 0x1d8, 0x1e0, 0x204, 0x208 are left to init / determineStartValues
}

// 0x421410
SetGroupIDLayer::~SetGroupIDLayer()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
	CC_SAFE_RELEASE(m_targetObjects);
	CC_SAFE_RELEASE(m_zLayerButtons);
	CC_SAFE_RELEASE(m_groupIDButtons);
}

// 0x4247c0
SetGroupIDLayer* SetGroupIDLayer::create(GameObject* object, CCArray* objects)
{
	SetGroupIDLayer* ret = new SetGroupIDLayer();
	if (ret->init(object, objects)) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return NULL;
}

// 0x422bb0
bool SetGroupIDLayer::init(GameObject* object, CCArray* objects)
{
	if (!initWithColor(ccc4(0, 0, 0, 75)))
		return false;

	m_blockTextUpdates = true;
	m_showInstant = true;
	if (object) {
		m_targetObject = object;
	}
	else {
		m_targetObjects = objects;
		m_targetObjects->retain();
	}
	m_zLayerButtons = CCArray::create();
	m_zLayerButtons->retain();

	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);
	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);
	setOpacity(200);

	m_groupIDButtons = CCArray::create();
	m_groupIDButtons->retain();
	m_groupIDValue = GameManager::sharedState()->getLastGroupID();

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setContentSize(CCSize(390, 310));
	m_internalLayer->addChild(bg, -2);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	CCScale9Sprite* groupBG = CCScale9Sprite::create("square02_001.png", CCRect(0, 0, 80, 80));
	groupBG->setOpacity(50);
	groupBG->setContentSize(CCSize(360, 68));
	m_internalLayer->addChild(groupBG, -1);
	groupBG->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 17.0f));

	CCLabelBMFont* editorLabel = CCLabelBMFont::create("Editor L", "goldFont.fnt");
	editorLabel->setPosition(ccp(winSize.width * 0.5f - 125.0f, winSize.height * 0.5f + 155.0f - 17.0f));
	m_internalLayer->addChild(editorLabel);
	editorLabel->setScale(0.65f);

	CCLabelBMFont* editorLabel2 = CCLabelBMFont::create("Editor L2", "goldFont.fnt");
	editorLabel2->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 155.0f - 17.0f));
	m_internalLayer->addChild(editorLabel2);
	editorLabel2->setScale(0.65f);

	CCLabelBMFont* addLabel = CCLabelBMFont::create("Add Group ID", "goldFont.fnt");
	addLabel->setPosition(ccp(winSize.width * 0.5f, editorLabel->getPosition().y - 65.0f));
	m_internalLayer->addChild(addLabel);
	addLabel->setScale(0.65f);

	CCLabelBMFont* zOrderTitle = CCLabelBMFont::create("Z Order", "goldFont.fnt");
	zOrderTitle->setPosition(editorLabel->getPosition() + ccp(250.0f, 0.0f));
	m_internalLayer->addChild(zOrderTitle);
	zOrderTitle->setScale(0.65f);

	CCLabelBMFont* zLayerTitle = CCLabelBMFont::create("Z Layer", "goldFont.fnt");
	zLayerTitle->setPosition(addLabel->getPosition() + ccp(0.0f, -137.0f));
	m_internalLayer->addChild(zLayerTitle);
	zLayerTitle->setScale(0.65f);

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);
	m_controlTouchID = -1;

	CCMenuItemSpriteExtra* okBtn = CCMenuItemSpriteExtra::create(
		ButtonSprite::create("OK", 40, 0, 0.8f, true, "goldFont.fnt", "GJ_button_01.png", 30.0f),
		NULL, this, menu_selector(SetGroupIDLayer::onClose));
	m_buttonMenu->addChild(okBtn);
	m_buttonMenu->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 155.0f + 23.0f));

	InfoAlertButton* infoBtn = InfoAlertButton::create("Help",
		"<cg>Editor L1, L2 places the object on an editor layer.</c>\n"
		"<cy>Z-order changes the draw order of the object.</c>\n"
		"<cl>An object can belong to a maximum of 10 different groups</c>\n"
		"<co>Z-layer changes the draw layer of the object. Top is above the player, Mid and Bot are below the player.</c>\n"
		"<cp>Some object can not be moved between layers (portals, coins etc.)</c>\n"
		"<cy>Group parent is used by custom objects. The group parent will be used as the center of a group.</c>",
		0.8f);
	m_buttonMenu->addChild(infoBtn);
	infoBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f + 195.0f - 17.0f, winSize.height * 0.5f + 155.0f - 17.0f)));

	m_editorLayerLabel = CCLabelBMFont::create(" ", "bigFont.fnt");
	m_internalLayer->addChild(m_editorLayerLabel);
	m_editorLayerLabel->setPosition(editorLabel->getPosition() + ccp(0.0f, -30.0f));
	m_editorLayerLabel->setScale(0.7f);

	m_editorLayer2Label = CCLabelBMFont::create(" ", "bigFont.fnt");
	m_internalLayer->addChild(m_editorLayer2Label);
	m_editorLayer2Label->setPosition(editorLabel2->getPosition() + ccp(0.0f, -30.0f));
	m_editorLayer2Label->setScale(0.7f);

	CCPoint inputPos = addLabel->getPosition() + ccp(0.0f, -30.0f);

	CCScale9Sprite* inputBG = CCScale9Sprite::create("square02_small.png", CCRect(0, 0, 40, 40));
	inputBG->setOpacity(100);
	inputBG->setContentSize(CCSize(50, 30));
	m_internalLayer->addChild(inputBG, -1);
	inputBG->setPosition(inputPos);

	m_groupIDInput = CCTextInputNode::create(50.0f, 40.0f, m_groupIDValue == -1 ? "Mixed" : "Num", "Thonburi", 24, "bigFont.fnt");
	m_internalLayer->addChild(m_groupIDInput, 20);
	m_groupIDInput->setPosition(inputPos);
	m_groupIDInput->setMaxLabelScale(0.6f);
	m_groupIDInput->setMaxLabelWidth(80.0f);
	m_groupIDInput->getTextField()->setVisible(false);
	m_groupIDInput->setCharLimit(3);
	m_groupIDInput->setAllowedChars("0123456789");
	m_groupIDInput->setLabelPlaceholderColor(ccc3(120, 170, 240));
	m_groupIDInput->setLabelPlaceholderScale(0.5f);
	m_groupIDInput->setDelegate(this);
	m_groupIDInput->setTag(1);

	CCMenuItemSpriteExtra* nextFreeBtn = CCMenuItemSpriteExtra::create(
		ButtonSprite::create("Next Free", 50, 0, 0.7f, true, "goldFont.fnt", "GJ_button_04.png", 25.0f),
		NULL, this, menu_selector(SetGroupIDLayer::onNextGroupID1));
	m_buttonMenu->addChild(nextFreeBtn);
	nextFreeBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f - 125.0f, m_groupIDInput->getPosition().y)));

	CCMenuItemSpriteExtra* addBtn = CCMenuItemSpriteExtra::create(
		ButtonSprite::create("Add", 50, 0, 0.7f, true, "goldFont.fnt", "GJ_button_04.png", 25.0f),
		NULL, this, menu_selector(SetGroupIDLayer::onAddGroup));
	m_buttonMenu->addChild(addBtn);
	addBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f + 125.0f, m_groupIDInput->getPosition().y)));

	m_zOrderLabel = CCLabelBMFont::create(" ", "bigFont.fnt");
	m_internalLayer->addChild(m_zOrderLabel);
	m_zOrderLabel->setPosition(zOrderTitle->getPosition() + ccp(0.0f, -30.0f));
	m_zOrderLabel->setScale(0.7f);

	// arrow pairs: editor layer, group ID, z order, editor layer 2 (right arrow tag 1, left arrow tag 0)
	for (int i = 0; i < 4; i++) {
		SEL_MenuHandler selector;
		CCNode* target;
		const char* frame = "GJ_arrow_02_001.png";
		float right = 40.0f;
		float left = -40.0f;
		if (i == 0) {
			selector = menu_selector(SetGroupIDLayer::onEditorLayer);
			target = m_editorLayerLabel;
		}
		else if (i == 1) {
			selector = menu_selector(SetGroupIDLayer::onGroupID);
			target = m_groupIDInput;
			frame = "GJ_arrow_01_001.png";
			right = 50.0f;
			left = -50.0f;
		}
		else if (i == 2) {
			selector = menu_selector(SetGroupIDLayer::onZOrder);
			target = m_zOrderLabel;
			frame = "GJ_arrow_03_001.png";
		}
		else {
			selector = menu_selector(SetGroupIDLayer::onEditorLayer2);
			target = m_editorLayer2Label;
		}

		CCSprite* rightSpr = CCSprite::createWithSpriteFrameName(frame);
		rightSpr->setFlipX(true);
		rightSpr->setScale(0.7f);
		CCMenuItemSpriteExtra* rightBtn = CCMenuItemSpriteExtra::create(rightSpr, NULL, this, selector);
		m_buttonMenu->addChild(rightBtn);
		rightBtn->setPosition(m_buttonMenu->convertToNodeSpace(target->getPosition() + ccp(right, 0.0f)));
		rightBtn->setSizeMult(2.0f);
		rightBtn->setTag(1);

		CCSprite* leftSpr = CCSprite::createWithSpriteFrameName(frame);
		leftSpr->setScale(0.7f);
		CCMenuItemSpriteExtra* leftBtn = CCMenuItemSpriteExtra::create(leftSpr, NULL, this, selector);
		m_buttonMenu->addChild(leftBtn);
		leftBtn->setPosition(m_buttonMenu->convertToNodeSpace(target->getPosition() + ccp(left, 0.0f)));
		leftBtn->setSizeMult(2.0f);
		leftBtn->setTag(0);
	}

	// TODO: 2.011 calls isColorObject on the target (or on each target until one is not a color object)
	// and never uses the result
	if (m_targetObject) {
		m_targetObject->isColorObject();
	}
	else {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++) {
			if (!((GameObject*)m_targetObjects->objectAtIndex(i))->isColorObject())
				break;
		}
	}

	CCArray* zLayerItems = CCArray::create();
	for (int i = 0; i < 4; i++) {
		int tag;
		const char* text;
		if (i == 1) {
			tag = 3;
			text = "Mid";
		}
		else if (i == 2) {
			tag = 5;
			text = "Top";
		}
		else if (i == 0) {
			tag = 1;
			text = "Bot";
		}
		else {
			tag = 0;
			text = "Default";
		}
		ButtonSprite* spr = ButtonSprite::create(text, 220, 0, 0.4f, false, "goldFont.fnt", "GJ_button_04.png", 25.0f);
		m_zLayerButtons->addObject(spr);
		CCMenuItemSpriteExtra* btn = CCMenuItemSpriteExtra::create(spr, NULL, this, menu_selector(SetGroupIDLayer::onZLayer));
		btn->setTag(tag);
		spr->setTag(tag);
		m_buttonMenu->addChild(btn);
		zLayerItems->addObject(btn);
	}
	GameToolbox::alignItemsHorisontally(zLayerItems, 20.0f, m_buttonMenu->convertToNodeSpace(zLayerTitle->getPosition() + ccp(0.0f, -28.0f)));

	determineStartValues();

	GameToolbox::createToggleButton("Dont Fade", menu_selector(SetGroupIDLayer::onDontFade), m_dontFade, m_buttonMenu,
		ccp(winSize.width * 0.5f - 195.0f + 20.0f, winSize.height * 0.5f - 155.0f + 20.0f), this, m_internalLayer);

	if (m_targetObject && m_targetObject->getObjectKey() == 747) {
		CCPoint pos = ccp(winSize.width * 0.5f + 195.0f - 115.0f, winSize.height * 0.5f - 155.0f + 20.0f);
		GameToolbox::createToggleButton("Smooth Ease", menu_selector(SetGroupIDLayer::onSmoothEase),
			((TeleportPortalObject*)m_targetObject)->getSmoothEase(), m_buttonMenu, pos, this, m_internalLayer);
	}
	else {
		CCPoint pos = ccp(winSize.width * 0.5f + 195.0f - 115.0f, winSize.height * 0.5f - 155.0f + 20.0f);
		GameToolbox::createToggleButton("Group Parent", menu_selector(SetGroupIDLayer::onToggleGroupParent),
			m_groupParent, m_buttonMenu, pos, this, m_internalLayer);
	}

	updateGroupIDLabel();
	updateEditorLabel();
	updateEditorLabel2();
	updateZOrderLabel();
	updateZLayerButtons();
	updateGroupIDButtons();

	CCPoint copyPos = m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f + 217.0f, winSize.height * 0.5f + 142.0f));
	ButtonSprite* copySpr = ButtonSprite::create("Copy", 20, 0, 0.5f, true, "goldFont.fnt", "GJ_button_04.png", 25.0f);
	ButtonSprite* pasteSpr = ButtonSprite::create("Paste", 20, 0, 0.5f, true, "goldFont.fnt", "GJ_button_04.png", 25.0f);
	CCMenuItemSpriteExtra* copyBtn = CCMenuItemSpriteExtra::create(copySpr, NULL, this, menu_selector(SetGroupIDLayer::onCopy));
	CCMenuItemSpriteExtra* pasteBtn = CCMenuItemSpriteExtra::create(pasteSpr, NULL, this, menu_selector(SetGroupIDLayer::onPaste));
	if (object) {
		m_buttonMenu->addChild(copyBtn);
		copyBtn->setPosition(copyPos);
		m_buttonMenu->addChild(pasteBtn);
		CCPoint pastePos = copyPos;
		pastePos = copyPos + ccp(0.0f, -31.0f);
		pasteBtn->setPosition(pastePos);
	}
	else if (GameManager::sharedState()->getEditorLayer()->canPasteState()) {
		m_buttonMenu->addChild(pasteBtn);
		CCPoint pastePos = copyPos;
		pasteBtn->setPosition(pastePos);
	}

	m_blockTextUpdates = false;
	return true;
}

// 0x4211e0
void SetGroupIDLayer::textInputClosed(CCTextInputNode* input)
{
	textChanged(input);
}

// 0x421790
void SetGroupIDLayer::textChanged(CCTextInputNode* input)
{
	if (m_blockTextUpdates)
		return;
	if (input->getTag() == 1)
		m_groupIDValue = atoi(input->getString().c_str());
}

// 0x421250
void SetGroupIDLayer::onClose(CCObject* sender)
{
	GameManager::sharedState()->setLastGroupID(m_groupIDValue);
	m_groupIDInput->onClickTrackNode(false);
	m_groupIDInput->setDelegate(NULL);
	if (m_targetObject) {
		m_targetObject->setNeedsReorder(true);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((GameObject*)m_targetObjects->objectAtIndex(i))->setNeedsReorder(true);
	}
	// TODO(EditorUI::updateObjectInfoLabel): needed here
	// GameManager::sharedState()->getEditorLayer()->getUILayer()->updateObjectInfoLabel();
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

// 0x421380
void SetGroupIDLayer::keyBackClicked()
{
	onClose(NULL);
}

// 0x4213b0
void SetGroupIDLayer::onCopy(CCObject* sender)
{
	GameManager::sharedState()->getEditorLayer()->copyObjectState(m_targetObject);
}

// 0x422b00
void SetGroupIDLayer::onPaste(CCObject* sender)
{
	GameManager::sharedState()->getEditorLayer()->pasteAtributeState(m_targetObject, m_targetObjects);
	m_blockTextUpdates = true;
	determineStartValues();
	updateGroupIDLabel();
	updateEditorLabel();
	updateEditorLabel2();
	updateZOrderLabel();
	updateZLayerButtons();
	updateGroupIDButtons();
	m_blockTextUpdates = false;
}

// 0x421200
void SetGroupIDLayer::onSmoothEase(CCObject* sender)
{
	TeleportPortalObject* portal = (TeleportPortalObject*)m_targetObject;
	if (portal)
		portal->setSmoothEase(!portal->getSmoothEase());
}

// 0x421560
void SetGroupIDLayer::onDontFade(CCObject* sender)
{
	m_dontFade = !m_dontFade;
	if (m_targetObject) {
		m_targetObject->setCustomDontFade(m_dontFade);
		return;
	}
	for (unsigned int i = 0; i < m_targetObjects->count(); i++)
		((GameObject*)m_targetObjects->objectAtIndex(i))->setCustomDontFade(m_dontFade);
}

// 0x421600
void SetGroupIDLayer::onToggleGroupParent(CCObject* sender)
{
	m_groupParent = !m_groupParent;
	if (m_targetObject) {
		m_targetObject->setIsGroupParent(m_groupParent);
		return;
	}
	for (unsigned int i = 0; i < m_targetObjects->count(); i++)
		((GameObject*)m_targetObjects->objectAtIndex(i))->setIsGroupParent(m_groupParent);
}

// 0x4216a0
void SetGroupIDLayer::onRemoveFromGroup(CCObject* sender)
{
	if (m_removeGroupScheduled)
		return;
	for (unsigned int i = 0; i < m_groupIDButtons->count(); i++)
		((CCMenuItemSpriteExtra*)m_groupIDButtons->objectAtIndex(i))->setEnabled(false);
	m_removeGroupScheduled = true;
	m_groupIDToRemove = ((CCNode*)sender)->getTag();
	CCDirector::sharedDirector()->getScheduler()->scheduleSelector(schedule_selector(SetGroupIDLayer::callRemoveFromGroup), this, 0.0f, kCCRepeatForever, 0.0f, false);
}

// 0x4223f0
void SetGroupIDLayer::callRemoveFromGroup(float dt)
{
	unschedule(schedule_selector(SetGroupIDLayer::callRemoveFromGroup));
	m_removeGroupScheduled = false;
	removeGroupID(m_groupIDToRemove);
	m_groupIDToRemove = 0;
}

// 0x421840
void SetGroupIDLayer::determineStartValues()
{
	int zLayer;
	bool noCustomZLayer;
	if (m_targetObject) {
		zLayer = m_targetObject->getObjectZLayer();
		noCustomZLayer = m_targetObject->getCustomZLayer() == 0;
		m_dontFade = m_targetObject->getCustomDontFade();
		m_groupParent = m_targetObject->getIsGroupParent();
	}
	else {
		m_dontFade = true;
		m_groupParent = true;
		bool mixed = false;
		zLayer = -1;
		noCustomZLayer = true;
		for (unsigned int i = 0; i < m_targetObjects->count(); i++) {
			GameObject* obj = (GameObject*)m_targetObjects->objectAtIndex(i);
			if (!obj->getCustomDontFade())
				m_dontFade = false;
			if (!obj->getIsGroupParent())
				m_groupParent = false;
			if (!mixed) {
				if (zLayer == -1) {
					zLayer = obj->getObjectZLayer();
				}
				else if (zLayer != obj->getObjectZLayer()) {
					mixed = true;
					zLayer = -1;
				}
			}
			if (noCustomZLayer)
				noCustomZLayer = obj->getCustomZLayer() == 0;
		}
	}
	m_zLayerValue = zLayer;
	if (noCustomZLayer && zLayer == -1)
		m_zLayerValue = 0;

	if (m_targetObject) {
		m_editorLayerValue = m_targetObject->getEditorLayerID();
	}
	else {
		int value = -1;
		for (unsigned int i = 0; i < m_targetObjects->count(); i++) {
			GameObject* obj = (GameObject*)m_targetObjects->objectAtIndex(i);
			if (value == -1) {
				value = obj->getEditorLayerID();
			}
			else if (value != obj->getEditorLayerID()) {
				value = -1;
				break;
			}
		}
		m_editorLayerValue = value;
	}

	if (m_targetObject) {
		m_editorLayer2Value = m_targetObject->getEditorLayerID2();
	}
	else {
		int value = -1;
		for (unsigned int i = 0; i < m_targetObjects->count(); i++) {
			GameObject* obj = (GameObject*)m_targetObjects->objectAtIndex(i);
			if (value == -1) {
				value = obj->getEditorLayerID2();
			}
			else if (value != obj->getEditorLayerID2()) {
				value = -1;
				break;
			}
		}
		m_editorLayer2Value = value;
	}

	if (m_targetObject) {
		m_zOrderValue = m_targetObject->getObjectZOrder();
	}
	else {
		int value = -1000;
		for (unsigned int i = 0; i < m_targetObjects->count(); i++) {
			GameObject* obj = (GameObject*)m_targetObjects->objectAtIndex(i);
			if (value == -1000) {
				value = obj->getObjectZOrder();
			}
			else if (value != obj->getObjectZOrder()) {
				value = -1000;
				break;
			}
		}
		m_zOrderValue = value;
	}
}

// 0x4211b0 (qsort comparator for the CCInteger keys of updateGroupIDButtons' dictionary)
static int groupIDCompare(const void* a, const void* b)
{
	return (int)((float)(*(CCInteger**)a)->getValue() - (float)(*(CCInteger**)b)->getValue());
}

// 0x421bc0
void SetGroupIDLayer::updateGroupIDButtons()
{
	for (unsigned int i = 0; i < m_groupIDButtons->count(); i++)
		((CCNode*)m_groupIDButtons->objectAtIndex(i))->removeFromParent();
	m_groupIDButtons->removeAllObjects();

	// group ID -> CCNode whose tag counts the selected objects in that group
	CCDictionary* groups = CCDictionary::create();
	int perRow;
	float spacing;
	float rowOffset;
	float width;
	if (m_targetObject) {
		for (int i = 0; i < m_targetObject->getGroupCount(); i++)
			groups->setObject(CCNode::create(), m_targetObject->getGroupID(i));
		perRow = 5;
		spacing = 58.0f;
		rowOffset = 2.0f;
		width = 30.0f;
	}
	else {
		int groupCount = 0;
		for (unsigned int i = 0; i < m_targetObjects->count(); i++) {
			GameObject* obj = (GameObject*)m_targetObjects->objectAtIndex(i);
			for (int j = 0; j < obj->getGroupCount(); j++) {
				int group = obj->getGroupID(j);
				CCNode* node = (CCNode*)groups->objectForKey(group);
				if (!groups->objectForKey(group)) {
					node = CCNode::create();
					node->setTag(0);
					groups->setObject(node, group);
					groupCount++;
				}
				node->setTag(node->getTag() + 1);
			}
		}
		if (groupCount > 10) {
			perRow = 10;
			spacing = 35.0f;
			rowOffset = 4.5f;
			width = 15.0f;
		}
		else {
			perRow = 5;
			spacing = 58.0f;
			rowOffset = 2.0f;
			width = 30.0f;
		}
	}

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	CCPoint start = m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f - rowOffset * spacing, winSize.height * 0.5f - 1.0f));

	CCArray* keys = groups->allKeys();
	qsort(keys->data->arr, keys->data->num, sizeof(CCObject*), groupIDCompare);

	for (unsigned int i = 0; i < keys->count(); i++) {
		if (i == 20)
			break;
		int group = ((CCInteger*)keys->objectAtIndex(i))->getValue();
		CCNode* node = (CCNode*)groups->objectForKey(group);
		const char* bg = "GJ_button_04.png";
		if (!m_targetObject && (unsigned int)node->getTag() < m_targetObjects->count())
			bg = "GJ_button_05.png"; // not every selected object is in this group
		ButtonSprite* spr = ButtonSprite::create(CCString::createWithFormat("%i", group)->getCString(), (int)width, 0, 0.5f, true, "goldFont.fnt", bg, 20.0f);
		CCMenuItemSpriteExtra* btn = CCMenuItemSpriteExtra::create(spr, NULL, this, menu_selector(SetGroupIDLayer::onRemoveFromGroup));
		btn->setTag(group);
		m_buttonMenu->addChild(btn);
		int row = (int)floorf((float)((int)i / perRow));
		btn->setPosition(start + ccp((float)((int)i % perRow) * spacing, (float)(row * -30)));
		m_groupIDButtons->addObject(btn);
	}
}

// 0x4220c0
void SetGroupIDLayer::updateEditorLayerID()
{
	if (m_targetObject) {
		m_targetObject->setEditorLayerID(m_editorLayerValue);
		return;
	}
	for (unsigned int i = 0; i < m_targetObjects->count(); i++)
		((GameObject*)m_targetObjects->objectAtIndex(i))->setEditorLayerID(m_editorLayerValue);
}

// 0x422150
void SetGroupIDLayer::updateEditorLayerID2()
{
	if (m_targetObject) {
		m_targetObject->setEditorLayerID2(m_editorLayer2Value);
		return;
	}
	for (unsigned int i = 0; i < m_targetObjects->count(); i++)
		((GameObject*)m_targetObjects->objectAtIndex(i))->setEditorLayerID2(m_editorLayer2Value);
}

// 0x4221e0
void SetGroupIDLayer::addGroupID(int group)
{
	if (m_targetObject) {
		m_targetObject->addToGroup(group);
		GameManager::sharedState()->getEditorLayer()->addToGroup(m_targetObject, group);
	}
	else {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++) {
			GameObject* obj = (GameObject*)m_targetObjects->objectAtIndex(i);
			obj->addToGroup(group);
			GameManager::sharedState()->getEditorLayer()->addToGroup(obj, group);
		}
	}
	updateGroupIDButtons();
}

// 0x4222c0
void SetGroupIDLayer::onAddGroup(CCObject* sender)
{
	addGroupID(m_groupIDValue);
	updateGroupIDButtons();
}

// 0x422310
void SetGroupIDLayer::removeGroupID(int group)
{
	if (m_targetObject) {
		m_targetObject->removeFromGroup(group);
		GameManager::sharedState()->getEditorLayer()->removeFromGroup(m_targetObject, group);
	}
	else {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++) {
			GameObject* obj = (GameObject*)m_targetObjects->objectAtIndex(i);
			obj->removeFromGroup(group);
			GameManager::sharedState()->getEditorLayer()->removeFromGroup(obj, group);
		}
	}
	updateGroupIDButtons();
}

// 0x422460
void SetGroupIDLayer::updateZOrder()
{
	if (m_targetObject) {
		m_targetObject->setCustomObjectZ(m_zOrderValue);
		m_targetObject->setNeedsReorder(true);
		return;
	}
	for (unsigned int i = 0; i < m_targetObjects->count(); i++) {
		GameObject* obj = (GameObject*)m_targetObjects->objectAtIndex(i);
		obj->setCustomObjectZ(m_zOrderValue);
		obj->setNeedsReorder(true);
	}
}

// 0x422520
void SetGroupIDLayer::updateEditorLabel()
{
	const char* str = "Mixed";
	if (m_editorLayerValue >= 0)
		str = CCString::createWithFormat("%i", m_editorLayerValue)->getCString();
	m_editorLayerLabel->setString(str);
}

// 0x422590
void SetGroupIDLayer::onEditorLayer(CCObject* sender)
{
	int value = ((CCNode*)sender)->getTag() == 1 ? m_editorLayerValue + 1 : m_editorLayerValue - 1;
	m_editorLayerValue = value < 0 ? 0 : value;
	updateEditorLabel();
	updateEditorLayerID();
}

// 0x422600
void SetGroupIDLayer::updateEditorLabel2()
{
	const char* str = "Mixed";
	if (m_editorLayer2Value >= 0)
		str = CCString::createWithFormat("%i", m_editorLayer2Value)->getCString();
	m_editorLayer2Label->setString(str);
}

// 0x422670
void SetGroupIDLayer::onEditorLayer2(CCObject* sender)
{
	int value = ((CCNode*)sender)->getTag() == 1 ? m_editorLayer2Value + 1 : m_editorLayer2Value - 1;
	m_editorLayer2Value = value < 0 ? 0 : value;
	updateEditorLabel2();
	updateEditorLayerID2();
}

// 0x4226e0
void SetGroupIDLayer::updateGroupIDLabel()
{
	m_blockTextUpdates = true;
	const char* str = "";
	if (m_groupIDValue >= 0)
		str = CCString::createWithFormat("%i", m_groupIDValue)->getCString();
	m_groupIDInput->setString(str);
	m_blockTextUpdates = false;
}

// 0x4227c0
void SetGroupIDLayer::onGroupID(CCObject* sender)
{
	int value = ((CCNode*)sender)->getTag() == 1 ? m_groupIDValue + 1 : m_groupIDValue - 1;
	m_groupIDValue = value < 0 ? 0 : value;
	updateGroupIDLabel();
}

// 0x422830
void SetGroupIDLayer::onNextGroupID1(CCObject* sender)
{
	m_groupIDValue = GameManager::sharedState()->getEditorLayer()->getNextFreeGroupID();
	updateGroupIDLabel();
}

// 0x422880
void SetGroupIDLayer::updateZOrderLabel()
{
	const char* str = "Mixed";
	if (m_zOrderValue != -1000)
		str = CCString::createWithFormat("%i", m_zOrderValue)->getCString();
	m_zOrderLabel->setString(str);
}

// 0x4228f0
void SetGroupIDLayer::onZOrder(CCObject* sender)
{
	if (m_zOrderValue == -1000)
		m_zOrderValue = 0;
	if (((CCNode*)sender)->getTag() == 1) {
		m_zOrderValue++;
		if (m_zOrderValue == 0)
			m_zOrderValue = 1;
		else
			m_zOrderValue = MIN(MAX(m_zOrderValue, -100), 100);
	}
	else {
		m_zOrderValue--;
		if (m_zOrderValue == 0)
			m_zOrderValue = -1;
		else
			m_zOrderValue = MIN(MAX(m_zOrderValue, -100), 100);
	}
	updateZOrderLabel();
	updateZOrder();
}

// 0x4229a0
void SetGroupIDLayer::updateZLayerButtons()
{
	for (unsigned int i = 0; i < m_zLayerButtons->count(); i++) {
		ButtonSprite* spr = (ButtonSprite*)m_zLayerButtons->objectAtIndex(i);
		spr->updateBGImage(m_zLayerValue == spr->getTag() ? "GJ_button_02.png" : "GJ_button_04.png");
	}
}

// 0x422a30
void SetGroupIDLayer::onZLayer(CCObject* sender)
{
	m_zLayerValue = ((CCNode*)sender)->getTag();
	if (m_targetObject) {
		m_targetObject->setCustomZLayer(m_zLayerValue);
		m_targetObject->setNeedsReorder(true);
	}
	else {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++) {
			GameObject* obj = (GameObject*)m_targetObjects->objectAtIndex(i);
			obj->setCustomZLayer(m_zLayerValue);
			obj->setNeedsReorder(true);
		}
	}
	updateZLayerButtons();
}
