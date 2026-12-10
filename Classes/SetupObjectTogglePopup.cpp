#include "SetupObjectTogglePopup.h"
#include "EffectGameObject.h"
#include "ButtonSprite.h"
#include "GameManager.h"
#include "LevelEditorLayer.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "InfoAlertButton.h"

USING_NS_CC;
USING_NS_CC_EXT;

// inlined into SetupObjectTogglePopup::create @0x406690 (0x1d4 is left to init)
SetupObjectTogglePopup::SetupObjectTogglePopup() {
	m_targetObject = NULL;
	m_targetObjects = NULL;
	m_touchTriggered = false;
	m_spawnedByTrigger = false;
	m_enableGroup = false;
	m_targetGroupID = 0;
	m_touchTriggerToggle = NULL;
	m_spawnTriggerToggle = NULL;
	m_disableTextDelegate = false;
}

// 0x404e40
SetupObjectTogglePopup::~SetupObjectTogglePopup() {
	removeAllChildrenWithCleanup(true);
	CC_SAFE_RELEASE(m_targetObject);
	CC_SAFE_RELEASE(m_targetObjects);
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
}

// 0x406690
SetupObjectTogglePopup* SetupObjectTogglePopup::create(EffectGameObject* target, CCArray* targets) {
	SetupObjectTogglePopup* pRet = new SetupObjectTogglePopup();
	if (pRet->init(target, targets)) {
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return NULL;
}

// 0x405840
bool SetupObjectTogglePopup::init(EffectGameObject* target, CCArray* targets) {
	if (!initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	m_disableTextDelegate = true;
	if (target) {
		m_targetObject = target;
		target->retain();
	}
	else if (targets) {
		m_targetObjects = targets;
		targets->retain();
	}
	determineStartValues();

	setOpacity(150);
	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);
	m_showInstant = true;
	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setContentSize(CCSize(300, 240));
	m_internalLayer->addChild(bg, -2);
	bg->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f));

	CCLabelBMFont* title = CCLabelBMFont::create("Toggle Group", "goldFont.fnt");
	addChild(title);
	title->setScale(0.7f);
	title->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 120.f - 18.f));

	CCMenuItemSpriteExtra* okBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("OK", 40, 0, 0.8f, true, "goldFont.fnt", "GJ_button_01.png", 30.f), NULL, this, menu_selector(SetupObjectTogglePopup::onClose));
	m_buttonMenu = CCMenu::create(okBtn, NULL);
	m_internalLayer->addChild(m_buttonMenu, 10);
	m_buttonMenu->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f - 120.f + 24.f));

	InfoAlertButton* infoBtn = InfoAlertButton::create("Help",
		"<cg>-Toggles on/off a group of objects.</c>\n<cy>-Disabled objects will become invisible and untouchable.</c>\n<cp>-Disabled triggers will not activate.</c>", 1.f);
	m_buttonMenu->addChild(infoBtn);
	infoBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f - 150.f + 18.f, winSize.height * 0.5f + 120.f - 18.f)));
	m_controlTouchID = -1;

	CCPoint idPos(winSize.width * 0.5f, winSize.height * 0.5f + 30.f);

	CCLabelBMFont* idText = CCLabelBMFont::create("Group ID", "goldFont.fnt");
	addChild(idText);
	idText->setScale(0.7f);
	idText->setPosition(idPos + CCPoint(0, 34));

	CCScale9Sprite* idBG = CCScale9Sprite::create("square02b_small.png", CCRect(0, 0, 40, 40));
	idBG->setOpacity(100);
	idBG->setColor(ccc3(0, 0, 0));
	idBG->setContentSize(CCSize(50, 30));
	m_internalLayer->addChild(idBG, -1);
	idBG->setPosition(idPos);

	m_targetIDInput = CCTextInputNode::create(50, 40, "Num", "Thonburi", 24, "bigFont.fnt");
	m_internalLayer->addChild(m_targetIDInput, 20);
	m_targetIDInput->setPosition(idPos);
	m_targetIDInput->setMaxLabelScale(0.6f);
	m_targetIDInput->setMaxLabelWidth(200.f);
	m_targetIDInput->getTextField()->setVisible(false);
	m_targetIDInput->setCharLimit(3);
	m_targetIDInput->setAllowedChars("0123456789");
	m_targetIDInput->setLabelPlaceholderColor(ccc3(120, 170, 240));
	m_targetIDInput->setLabelPlaceholderScale(0.5f);
	m_targetIDInput->setDelegate(this);
	m_targetIDInput->setClearAtZero(true);

	CCPoint idMenuPos = m_buttonMenu->convertToNodeSpace(idPos);

	CCSprite* prevSpr = CCSprite::createWithSpriteFrameName("edit_leftBtn_001.png");
	prevSpr->setScale(1.1f);
	CCMenuItemSpriteExtra* prevBtn = CCMenuItemSpriteExtra::create(prevSpr, NULL, this, menu_selector(SetupObjectTogglePopup::onTargetIDArrow));
	m_buttonMenu->addChild(prevBtn);
	prevBtn->setTag(1);
	prevBtn->setPosition(idMenuPos + CCPoint(-50, 0));
	prevBtn->setSizeMult(2.f);

	CCSprite* nextSpr = CCSprite::createWithSpriteFrameName("edit_rightBtn_001.png");
	nextSpr->setScale(1.1f);
	CCMenuItemSpriteExtra* nextBtn = CCMenuItemSpriteExtra::create(nextSpr, NULL, this, menu_selector(SetupObjectTogglePopup::onTargetIDArrow));
	m_buttonMenu->addChild(nextBtn);
	nextBtn->setTag(2);
	nextBtn->setPosition(idMenuPos + CCPoint(50, 0));
	nextBtn->setSizeMult(2.f);

	updateTextInputLabel();

	CCPoint togglePos(winSize.width * 0.5f - 150.f + 20.f, winSize.height * 0.5f - 120.f + 60.f);
	m_touchTriggerToggle = createToggleButton("Touch\nTriggered", menu_selector(SetupObjectTogglePopup::onTouchTriggered), !m_touchTriggered, m_buttonMenu, togglePos);
	m_spawnTriggerToggle = createToggleButton("Spawn\nTriggered", menu_selector(SetupObjectTogglePopup::onSpawnedByTrigger), !m_spawnedByTrigger, m_buttonMenu, togglePos + CCPoint(0, -35));
	createToggleButton("Activate Group", menu_selector(SetupObjectTogglePopup::onEnableGroup), !m_enableGroup, m_buttonMenu, CCPoint(winSize.width * 0.5f - 50.f, winSize.height * 0.5f - 20.f));

	m_disableTextDelegate = false;
	return true;
}

// 0x405050 (several triggers: a flag only if all have it, the group ID only if they share it, else 0)
void SetupObjectTogglePopup::determineStartValues() {
	if (m_targetObject) {
		m_touchTriggered = m_targetObject->getTouchTriggered();
		m_enableGroup = m_targetObject->getEnableGroup();
		m_targetGroupID = m_targetObject->getTargetID();
		m_spawnedByTrigger = m_targetObject->getSpawnedByTrigger();
	}
	else if (m_targetObjects && m_targetObjects->count()) {
		m_touchTriggered = true;
		m_enableGroup = true;
		m_targetGroupID = -1;
		m_spawnedByTrigger = true;
		for (unsigned int i = 0; i < m_targetObjects->count(); i++) {
			EffectGameObject* obj = (EffectGameObject*)m_targetObjects->objectAtIndex(i);
			if (!obj->getTouchTriggered())
				m_touchTriggered = false;
			if (!obj->getSpawnedByTrigger())
				m_spawnedByTrigger = false;
			if (!obj->getEnableGroup())
				m_enableGroup = false;
			if (m_targetGroupID == -1)
				m_targetGroupID = obj->getTargetID();
			else if (m_targetGroupID != obj->getTargetID())
				m_targetGroupID = 0;
		}
	}
}

// 0x4051c0
CCMenuItemToggler* SetupObjectTogglePopup::createToggleButton(std::string label, SEL_MenuHandler selector, bool toggled, CCMenu* menu, CCPoint pos) {
	CCSprite* onSpr = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
	CCSprite* offSpr = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");
	onSpr->setScale(0.8f);
	offSpr->setScale(0.8f);

	CCMenuItemToggler* toggler = CCMenuItemToggler::create(onSpr, offSpr, this, selector);
	toggler->toggle(toggled);
	menu->addChild(toggler);
	toggler->setPosition(menu->convertToNodeSpace(pos));
	toggler->setSizeMult(1.5f);

	CCLabelBMFont* text = CCLabelBMFont::create(label.c_str(), "bigFont.fnt");
	addChild(text);
	text->setAnchorPoint(CCPoint(0, 0.5f));
	text->setPosition(pos + CCPoint(onSpr->getContentSize().width * 0.5f * 0.8f + 6.f, 0));
	text->limitLabelWidth(110.f, 0.35f, 0);

	return toggler;
}

// 0x404cc0
void SetupObjectTogglePopup::show() {
	CCNode* parent = m_targetScene;
	if (!parent)
		parent = CCDirector::sharedDirector()->getRunningScene();
	if (m_zOrderPriority == 0)
		m_zOrderPriority = 105;
	parent->addChild(this, m_zOrderPriority);
}

// 0x404d30
void SetupObjectTogglePopup::onClose(CCObject* sender) {
	m_targetIDInput->setDelegate(NULL);
	m_targetIDInput->onClickTrackNode(false);
	CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(false);
	GameManager::sharedState()->getEditorLayer()->setToggleDataDirty(true);
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

// 0x404e00
void SetupObjectTogglePopup::keyBackClicked() {
	onClose(NULL);
}

// 0x405400
void SetupObjectTogglePopup::updateTouchTriggered() {
	if (m_targetObject) {
		m_targetObject->setTouchTriggered(m_touchTriggered);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setTouchTriggered(m_touchTriggered);
	}
}

// 0x4054a0
void SetupObjectTogglePopup::updateSpawnedByTrigger() {
	if (m_targetObject) {
		m_targetObject->setSpawnedByTrigger(m_spawnedByTrigger);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setSpawnedByTrigger(m_spawnedByTrigger);
	}
}

// 0x4055c0 (touch and spawn triggered exclude each other)
void SetupObjectTogglePopup::onTouchTriggered(CCObject* sender) {
	m_touchTriggered = !m_touchTriggered;
	if (m_touchTriggered && m_spawnedByTrigger) {
		m_spawnedByTrigger = false;
		updateSpawnedByTrigger();
		m_spawnTriggerToggle->toggle(!m_spawnedByTrigger);
	}
	updateTouchTriggered();
}

// 0x405540
void SetupObjectTogglePopup::onSpawnedByTrigger(CCObject* sender) {
	m_spawnedByTrigger = !m_spawnedByTrigger;
	if (m_spawnedByTrigger && m_touchTriggered) {
		m_touchTriggered = false;
		updateTouchTriggered();
		m_touchTriggerToggle->toggle(!m_touchTriggered);
	}
	updateSpawnedByTrigger();
}

// 0x404f90
void SetupObjectTogglePopup::onEnableGroup(CCObject* sender) {
	m_enableGroup = !m_enableGroup;
	if (m_targetObject) {
		m_targetObject->setEnableGroup(m_enableGroup);
		m_targetObject->updateSpecialColor();
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++) {
			EffectGameObject* obj = (EffectGameObject*)m_targetObjects->objectAtIndex(i);
			obj->setEnableGroup(m_enableGroup);
			obj->updateSpecialColor();
		}
	}
}

// 0x405640 (the trigger's label, tag 999, shows the group ID)
void SetupObjectTogglePopup::updateEditorLabel() {
	if (m_targetObject) {
		CCLabelBMFont* label = (CCLabelBMFont*)m_targetObject->getChildByTag(999);
		if (label)
			label->setString(CCString::createWithFormat("%i", m_targetObject->getTargetID())->getCString());
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++) {
			EffectGameObject* obj = (EffectGameObject*)m_targetObjects->objectAtIndex(i);
			CCLabelBMFont* label = (CCLabelBMFont*)obj->getChildByTag(999);
			if (label)
				label->setString(CCString::createWithFormat("%i", obj->getTargetID())->getCString());
		}
	}
}

// 0x405770
void SetupObjectTogglePopup::updateTextInputLabel() {
	m_disableTextDelegate = true;
	m_targetIDInput->setString(CCString::createWithFormat("%i", m_targetGroupID)->getCString());
	m_disableTextDelegate = false;
}

// 0x406850 (group IDs 0..999)
void SetupObjectTogglePopup::updateTargetID() {
	m_targetGroupID = MIN(MAX(m_targetGroupID, 0), 999);
	if (m_targetObject) {
		m_targetObject->setTargetID(m_targetGroupID);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setTargetID(m_targetGroupID);
	}
}

// 0x406910 (tag 1: previous, else next)
void SetupObjectTogglePopup::onTargetIDArrow(CCObject* sender) {
	if (((CCNode*)sender)->getTag() == 1)
		m_targetGroupID--;
	else
		m_targetGroupID++;
	updateTargetID();
	updateEditorLabel();
	updateTextInputLabel();
}

// 0x406990
void SetupObjectTogglePopup::textChanged(CCTextInputNode* input) {
	if (m_disableTextDelegate)
		return;
	m_targetGroupID = atoi(input->getString().c_str());
	updateTargetID();
	updateEditorLabel();
}

// 0x404b80
void SetupObjectTogglePopup::textInputClosed(CCTextInputNode* input) {
	textChanged(input);
}

// 0x404c40
void SetupObjectTogglePopup::textInputShouldOffset(CCTextInputNode* input, float offset) {
	m_internalLayer->stopAllActions();
	m_internalLayer->runAction(CCMoveTo::create(0.2f, CCPoint(0, offset)));
}

// 0x404bb0
void SetupObjectTogglePopup::textInputReturn(CCTextInputNode* input) {
	m_internalLayer->stopAllActions();
	m_internalLayer->runAction(CCMoveTo::create(0.2f, CCPoint(0, 0)));
}
