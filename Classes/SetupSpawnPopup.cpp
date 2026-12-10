#include "SetupSpawnPopup.h"
#include "EffectGameObject.h"
#include "ButtonSprite.h"
#include "GameManager.h"
#include "LevelEditorLayer.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "InfoAlertButton.h"

USING_NS_CC;
USING_NS_CC_EXT;

// inlined into SetupSpawnPopup::create @0x408170 (0x1d4 is left to init)
SetupSpawnPopup::SetupSpawnPopup() {
	m_targetObject = NULL;
	m_targetObjects = NULL;
	m_touchTriggered = false;
	m_targetGroupID = 0;
	m_disableTextDelegate = false;
}

// 0x406dd0
SetupSpawnPopup::~SetupSpawnPopup() {
	removeAllChildrenWithCleanup(true);
	CC_SAFE_RELEASE(m_targetObject);
	CC_SAFE_RELEASE(m_targetObjects);
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
}

// 0x408170
SetupSpawnPopup* SetupSpawnPopup::create(EffectGameObject* target, CCArray* targets) {
	SetupSpawnPopup* pRet = new SetupSpawnPopup();
	if (pRet->init(target, targets)) {
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return NULL;
}

// 0x407520
bool SetupSpawnPopup::init(EffectGameObject* target, CCArray* targets) {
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

	CCLabelBMFont* title = CCLabelBMFont::create("Spawn Group", "goldFont.fnt");
	addChild(title);
	title->setScale(0.7f);
	title->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 120.f - 18.f));

	CCMenuItemSpriteExtra* okBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("OK", 40, 0, 0.8f, true, "goldFont.fnt", "GJ_button_01.png", 30.f), NULL, this, menu_selector(SetupSpawnPopup::onClose));
	m_buttonMenu = CCMenu::create(okBtn, NULL);
	m_internalLayer->addChild(m_buttonMenu, 10);
	m_buttonMenu->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f - 120.f + 24.f));

	InfoAlertButton* infoBtn = InfoAlertButton::create("Spawn Group help",
		"<cg>Used to simultaneously activate a group of triggers.</c>\n<cl>The triggers need to be marked as 'Spawn Triggered'</c>.\n<cy>Will activate the triggers regardless of their x-position.</c>\n<cp>Will trigger the objects in order from left to right.</c>", 1.f);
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
	CCMenuItemSpriteExtra* prevBtn = CCMenuItemSpriteExtra::create(prevSpr, NULL, this, menu_selector(SetupSpawnPopup::onTargetIDArrow));
	m_buttonMenu->addChild(prevBtn);
	prevBtn->setTag(1);
	prevBtn->setPosition(idMenuPos + CCPoint(-50, 0));
	prevBtn->setSizeMult(2.f);

	CCSprite* nextSpr = CCSprite::createWithSpriteFrameName("edit_rightBtn_001.png");
	nextSpr->setScale(1.1f);
	CCMenuItemSpriteExtra* nextBtn = CCMenuItemSpriteExtra::create(nextSpr, NULL, this, menu_selector(SetupSpawnPopup::onTargetIDArrow));
	m_buttonMenu->addChild(nextBtn);
	nextBtn->setTag(2);
	nextBtn->setPosition(idMenuPos + CCPoint(50, 0));
	nextBtn->setSizeMult(2.f);

	updateTextInputLabel();

	CCPoint togglePos(winSize.width * 0.5f - 150.f + 20.f, winSize.height * 0.5f - 120.f + 24.f);
	createToggleButton("Touch\nTriggered", menu_selector(SetupSpawnPopup::onTouchTriggered), !m_touchTriggered, m_buttonMenu, togglePos);

	m_disableTextDelegate = false;
	return true;
}

// 0x406fd0 (several triggers: touch triggered only if all are, the group ID only if they share it, else 0)
void SetupSpawnPopup::determineStartValues() {
	if (m_targetObject) {
		m_touchTriggered = m_targetObject->getTouchTriggered();
		m_targetGroupID = m_targetObject->getTargetID();
	}
	else if (m_targetObjects && m_targetObjects->count()) {
		m_touchTriggered = true;
		m_targetGroupID = -1;
		for (unsigned int i = 0; i < m_targetObjects->count(); i++) {
			EffectGameObject* obj = (EffectGameObject*)m_targetObjects->objectAtIndex(i);
			if (!obj->getTouchTriggered())
				m_touchTriggered = false;
			if (m_targetGroupID == -1)
				m_targetGroupID = obj->getTargetID();
			else if (m_targetGroupID != obj->getTargetID())
				m_targetGroupID = 0;
		}
	}
}

// 0x4070e0
CCMenuItemToggler* SetupSpawnPopup::createToggleButton(std::string label, SEL_MenuHandler selector, bool toggled, CCMenu* menu, CCPoint pos) {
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

// 0x406c50
void SetupSpawnPopup::show() {
	CCNode* parent = m_targetScene;
	if (!parent)
		parent = CCDirector::sharedDirector()->getRunningScene();
	if (m_zOrderPriority == 0)
		m_zOrderPriority = 105;
	parent->addChild(this, m_zOrderPriority);
}

// 0x406cc0
void SetupSpawnPopup::onClose(CCObject* sender) {
	m_targetIDInput->setDelegate(NULL);
	m_targetIDInput->onClickTrackNode(false);
	CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(false);
	GameManager::sharedState()->getEditorLayer()->setToggleDataDirty(true);
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

// 0x406d90
void SetupSpawnPopup::keyBackClicked() {
	onClose(NULL);
}

// 0x406f20
void SetupSpawnPopup::onTouchTriggered(CCObject* sender) {
	m_touchTriggered = !m_touchTriggered;
	if (m_targetObject) {
		m_targetObject->setTouchTriggered(m_touchTriggered);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setTouchTriggered(m_touchTriggered);
	}
}

// 0x407320 (the trigger's label, tag 999, shows the group ID)
void SetupSpawnPopup::updateEditorLabel() {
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

// 0x407450
void SetupSpawnPopup::updateTextInputLabel() {
	m_disableTextDelegate = true;
	m_targetIDInput->setString(CCString::createWithFormat("%i", m_targetGroupID)->getCString());
	m_disableTextDelegate = false;
}

// 0x408310 (group IDs 0..999)
void SetupSpawnPopup::updateTargetID() {
	m_targetGroupID = MIN(MAX(m_targetGroupID, 0), 999);
	if (m_targetObject) {
		m_targetObject->setTargetID(m_targetGroupID);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setTargetID(m_targetGroupID);
	}
}

// 0x4083d0 (tag 1: previous, else next)
void SetupSpawnPopup::onTargetIDArrow(CCObject* sender) {
	if (((CCNode*)sender)->getTag() == 1)
		m_targetGroupID--;
	else
		m_targetGroupID++;
	updateTargetID();
	updateEditorLabel();
	updateTextInputLabel();
}

// 0x408450
void SetupSpawnPopup::textChanged(CCTextInputNode* input) {
	if (m_disableTextDelegate)
		return;
	m_targetGroupID = atoi(input->getString().c_str());
	updateTargetID();
	updateEditorLabel();
}

// 0x406b10
void SetupSpawnPopup::textInputClosed(CCTextInputNode* input) {
	textChanged(input);
}

// 0x406bd0
void SetupSpawnPopup::textInputShouldOffset(CCTextInputNode* input, float offset) {
	m_internalLayer->stopAllActions();
	m_internalLayer->runAction(CCMoveTo::create(0.2f, CCPoint(0, offset)));
}

// 0x406b40
void SetupSpawnPopup::textInputReturn(CCTextInputNode* input) {
	m_internalLayer->stopAllActions();
	m_internalLayer->runAction(CCMoveTo::create(0.2f, CCPoint(0, 0)));
}
