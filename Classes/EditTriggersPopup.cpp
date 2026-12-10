#include "EditTriggersPopup.h"
#include "EffectGameObject.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "InfoAlertButton.h"

USING_NS_CC;
USING_NS_CC_EXT;

// inlined into EditTriggersPopup::create @0x3ef0c0 (0x1d0 / 0x1d4 are left to init)
EditTriggersPopup::EditTriggersPopup() {
	m_targetObject = NULL;
	m_targetObjects = NULL;
	m_touchTriggered = false;
	m_spawnedByTrigger = false;
}

// 0x3ec370
EditTriggersPopup::~EditTriggersPopup() {
	removeAllChildrenWithCleanup(true);
	CC_SAFE_RELEASE(m_targetObject);
	CC_SAFE_RELEASE(m_targetObjects);
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
}

// 0x3ef0c0
EditTriggersPopup* EditTriggersPopup::create(EffectGameObject* target, CCArray* targets) {
	EditTriggersPopup* pRet = new EditTriggersPopup();
	if (pRet->init(target, targets)) {
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return NULL;
}

// 0x3ee960
bool EditTriggersPopup::init(EffectGameObject* target, CCArray* targets) {
	if (!initWithColor(ccc4(0, 0, 0, 150)))
		return false;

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

	CCLabelBMFont* title = CCLabelBMFont::create("Edit Triggers", "goldFont.fnt");
	addChild(title);
	title->setScale(0.7f);
	title->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 120.f - 18.f));

	CCMenuItemSpriteExtra* okBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("OK", 40, 0, 0.8f, true, "goldFont.fnt", "GJ_button_01.png", 30.f), NULL, this, menu_selector(EditTriggersPopup::onClose));
	m_buttonMenu = CCMenu::create(okBtn, NULL);
	m_internalLayer->addChild(m_buttonMenu, 10);
	m_buttonMenu->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f - 120.f + 24.f));

	InfoAlertButton* infoBtn = InfoAlertButton::create("Help",
		"<cg>Edit attributes of the selected triggers.</c>\n<cy>Touch Triggers makes the object activate on player touch.</c>\n<cl>Spawn Triggered makes the triggers activate from a spawn trigger.</c>", 1.f);
	m_buttonMenu->addChild(infoBtn);
	infoBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f - 150.f + 18.f, winSize.height * 0.5f + 120.f - 18.f)));
	m_controlTouchID = -1;

	CCPoint togglePos(winSize.width * 0.5f - 90.f, winSize.height * 0.5f + 25.f);
	m_touchTriggerToggle = createToggleButton("Touch Triggered", menu_selector(EditTriggersPopup::onTouchTriggered), !m_touchTriggered, m_buttonMenu, togglePos);
	m_spawnTriggerToggle = createToggleButton("Spawn Triggered", menu_selector(EditTriggersPopup::onSpawnedByTrigger), !m_spawnedByTrigger, m_buttonMenu, togglePos + CCPoint(0, -50));
	return true;
}

// 0x3ee640 (several triggers: a flag stays set only if every trigger has it)
void EditTriggersPopup::determineStartValues() {
	if (m_targetObject) {
		m_touchTriggered = m_targetObject->getTouchTriggered();
		m_spawnedByTrigger = m_targetObject->getSpawnedByTrigger();
	}
	else if (m_targetObjects && m_targetObjects->count()) {
		m_touchTriggered = true;
		m_spawnedByTrigger = true;
		for (unsigned int i = 0; i < m_targetObjects->count(); i++) {
			EffectGameObject* obj = (EffectGameObject*)m_targetObjects->objectAtIndex(i);
			if (!obj->getTouchTriggered())
				m_touchTriggered = false;
			if (!obj->getSpawnedByTrigger())
				m_spawnedByTrigger = false;
		}
	}
}

// 0x3ee720
CCMenuItemToggler* EditTriggersPopup::createToggleButton(std::string label, SEL_MenuHandler selector, bool toggled, CCMenu* menu, CCPoint pos) {
	CCSprite* onSpr = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
	CCSprite* offSpr = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");
	onSpr->setScale(1.f);
	offSpr->setScale(1.f);

	CCMenuItemToggler* toggler = CCMenuItemToggler::create(onSpr, offSpr, this, selector);
	toggler->toggle(toggled);
	menu->addChild(toggler);
	toggler->setPosition(menu->convertToNodeSpace(pos));
	toggler->setSizeMult(1.5f);

	CCLabelBMFont* text = CCLabelBMFont::create(label.c_str(), "bigFont.fnt");
	addChild(text);
	text->setAnchorPoint(CCPoint(0, 0.5f));
	text->setPosition(pos + CCPoint(onSpr->getContentSize().width * 0.5f + 10.f, 0));
	text->limitLabelWidth(200.f, 0.5f, 0);

	return toggler;
}

// 0x3ebac0
void EditTriggersPopup::show() {
	CCNode* parent = m_targetScene;
	if (!parent)
		parent = CCDirector::sharedDirector()->getRunningScene();
	if (m_zOrderPriority == 0)
		m_zOrderPriority = 105;
	parent->addChild(this, m_zOrderPriority);
}

// 0x3eb960
void EditTriggersPopup::onClose(CCObject* sender) {
	CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(false);
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

// 0x3eb9e0
void EditTriggersPopup::keyBackClicked() {
	onClose(NULL);
}

// 0x3ef250
void EditTriggersPopup::updateTouchTriggered() {
	if (m_targetObject) {
		m_targetObject->setTouchTriggered(m_touchTriggered);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setTouchTriggered(m_touchTriggered);
	}
}

// 0x3ef2f0
void EditTriggersPopup::updateSpawnedByTrigger() {
	if (m_targetObject) {
		m_targetObject->setSpawnedByTrigger(m_spawnedByTrigger);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setSpawnedByTrigger(m_spawnedByTrigger);
	}
}

// 0x3ef410 (touch and spawn triggered exclude each other)
void EditTriggersPopup::onTouchTriggered(CCObject* sender) {
	m_touchTriggered = !m_touchTriggered;
	if (m_touchTriggered && m_spawnedByTrigger) {
		m_spawnedByTrigger = false;
		updateSpawnedByTrigger();
		m_spawnTriggerToggle->toggle(!m_spawnedByTrigger);
	}
	updateTouchTriggered();
}

// 0x3ef390
void EditTriggersPopup::onSpawnedByTrigger(CCObject* sender) {
	m_spawnedByTrigger = !m_spawnedByTrigger;
	if (m_spawnedByTrigger && m_touchTriggered) {
		m_touchTriggered = false;
		updateTouchTriggered();
		m_touchTriggerToggle->toggle(!m_touchTriggered);
	}
	updateSpawnedByTrigger();
}
