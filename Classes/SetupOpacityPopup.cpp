#include "SetupOpacityPopup.h"
#include "EffectGameObject.h"
#include "ButtonSprite.h"
#include "GameToolbox.h"
#include "Slider.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "InfoAlertButton.h"

USING_NS_CC;
USING_NS_CC_EXT;

// inlined into SetupOpacityPopup::create @0x404270 (0x1d4..0x1e4 are left to init)
SetupOpacityPopup::SetupOpacityPopup() {
	m_targetObject = NULL;
	m_targetObjects = NULL;
	m_touchTriggered = false;
	m_opacity = 1.f;
	m_duration = 0;
	m_targetGroupID = 0;
	m_spawnedByTrigger = false;
	m_disableTextDelegate = false;
	m_touchTriggerToggle = NULL;
	m_spawnTriggerToggle = NULL;
}

// 0x4029f0
SetupOpacityPopup::~SetupOpacityPopup() {
	removeAllChildrenWithCleanup(true);
	CC_SAFE_RELEASE(m_targetObject);
	CC_SAFE_RELEASE(m_targetObjects);
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
}

// 0x404270
SetupOpacityPopup* SetupOpacityPopup::create(EffectGameObject* target, CCArray* targets) {
	SetupOpacityPopup* pRet = new SetupOpacityPopup();
	if (pRet->init(target, targets)) {
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return NULL;
}

// 0x4030c0
bool SetupOpacityPopup::init(EffectGameObject* target, CCArray* targets) {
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
	bg->setContentSize(CCSize(360, 280));
	m_internalLayer->addChild(bg, -2);
	bg->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f));

	CCLabelBMFont* title = CCLabelBMFont::create("Setup Opacity Effect", "goldFont.fnt");
	addChild(title);
	title->setScale(0.7f);
	title->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 140.f - 18.f));

	CCMenuItemSpriteExtra* okBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("OK", 40, 0, 0.8f, true, "goldFont.fnt", "GJ_button_01.png", 30.f), NULL, this, menu_selector(SetupOpacityPopup::onClose));
	m_buttonMenu = CCMenu::create(okBtn, NULL);
	m_internalLayer->addChild(m_buttonMenu, 10);
	m_buttonMenu->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f - 140.f + 24.f));

	InfoAlertButton* infoBtn = InfoAlertButton::create("Help",
		"Changes the opacity of a group. This value will be multiplied with the opacity of the objects color channel.", 1.f);
	m_buttonMenu->addChild(infoBtn);
	infoBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f - 180.f + 18.f, winSize.height * 0.5f + 140.f - 18.f)));
	m_controlTouchID = -1;

	CCPoint idPos(winSize.width * 0.5f, winSize.height * 0.5f + 50.f);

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
	CCMenuItemSpriteExtra* prevBtn = CCMenuItemSpriteExtra::create(prevSpr, NULL, this, menu_selector(SetupOpacityPopup::onTargetIDArrow));
	m_buttonMenu->addChild(prevBtn);
	prevBtn->setTag(1);
	prevBtn->setPosition(idMenuPos + CCPoint(-50, 0));
	prevBtn->setSizeMult(2.f);

	CCSprite* nextSpr = CCSprite::createWithSpriteFrameName("edit_rightBtn_001.png");
	nextSpr->setScale(1.1f);
	CCMenuItemSpriteExtra* nextBtn = CCMenuItemSpriteExtra::create(nextSpr, NULL, this, menu_selector(SetupOpacityPopup::onTargetIDArrow));
	m_buttonMenu->addChild(nextBtn);
	nextBtn->setTag(2);
	nextBtn->setPosition(idMenuPos + CCPoint(50, 0));
	nextBtn->setSizeMult(2.f);

	updateTextInputLabel();

	m_durLabel = CCLabelBMFont::create(" ", "goldFont.fnt");
	addChild(m_durLabel);
	m_durLabel->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 10.f));
	m_durLabel->setScale(0.8f);

	m_durSlider = Slider::create(this, menu_selector(SetupOpacityPopup::sliderChanged));
	addChild(m_durSlider);
	m_durSlider->setPosition(m_durLabel->getPosition() + CCPoint(0, -23));
	m_durSlider->getThumb()->setTag(1);
	updateDurLabel();
	m_durSlider->setValue(m_duration / 10.f);

	m_opacityLabel = CCLabelBMFont::create(" ", "goldFont.fnt");
	addChild(m_opacityLabel);
	m_opacityLabel->setPosition(m_durLabel->getPosition() + CCPoint(0, -50));
	m_opacityLabel->setScale(0.8f);

	m_opacitySlider = Slider::create(this, menu_selector(SetupOpacityPopup::sliderChanged));
	addChild(m_opacitySlider);
	m_opacitySlider->setPosition(m_opacityLabel->getPosition() + CCPoint(0, -23));
	m_opacitySlider->getThumb()->setTag(2);
	updateOpacityLabel();
	m_opacitySlider->setValue(m_opacity);

	CCPoint togglePos(winSize.width * 0.5f - 180.f + 20.f, winSize.height * 0.5f - 140.f + 50.f);
	m_touchTriggerToggle = GameToolbox::createToggleButton("Touch Triggered", menu_selector(SetupOpacityPopup::onTouchTriggered), m_touchTriggered, m_buttonMenu,
		togglePos, this, m_internalLayer, 0.6f, 0.35f, 0, CCPoint(8, 0), "bigFont.fnt", false, 0);
	m_spawnTriggerToggle = GameToolbox::createToggleButton("Spawn Triggered", menu_selector(SetupOpacityPopup::onSpawnedByTrigger), m_spawnedByTrigger, m_buttonMenu,
		togglePos + CCPoint(0, -30), this, m_internalLayer, 0.6f, 0.35f, 0, CCPoint(8, 0), "bigFont.fnt", false, 0);

	m_disableTextDelegate = false;
	return true;
}

// 0x402b40 (several triggers: a flag only if all have it; the group ID, fade time and opacity only if
// they share it: else group 0, and fade time / opacity keep their defaults)
void SetupOpacityPopup::determineStartValues() {
	if (m_targetObject) {
		m_touchTriggered = m_targetObject->getTouchTriggered();
		m_duration = m_targetObject->getEffectDuration();
		m_opacity = m_targetObject->getTargetOpacity();
		m_targetGroupID = m_targetObject->getTargetID();
		m_spawnedByTrigger = m_targetObject->getSpawnedByTrigger();
	}
	else if (m_targetObjects && m_targetObjects->count()) {
		m_touchTriggered = true;
		m_spawnedByTrigger = true;
		m_opacity = 1.f;
		m_targetGroupID = -1;
		float duration = -1.f;
		float opacity = -1.f;
		for (unsigned int i = 0; i < m_targetObjects->count(); i++) {
			EffectGameObject* obj = (EffectGameObject*)m_targetObjects->objectAtIndex(i);
			if (!obj->getTouchTriggered())
				m_touchTriggered = false;
			if (!obj->getSpawnedByTrigger())
				m_spawnedByTrigger = false;
			if (duration == -1.f)
				duration = obj->getEffectDuration();
			else if (duration != obj->getEffectDuration())
				duration = -2.f;
			if (opacity == -1.f)
				opacity = obj->getTargetOpacity();
			else if (opacity != obj->getTargetOpacity())
				opacity = -2.f;
			if (m_targetGroupID == -1)
				m_targetGroupID = obj->getTargetID();
			else if (m_targetGroupID != obj->getTargetID())
				m_targetGroupID = 0;
		}
		if (duration > 0)
			m_duration = duration;
		if (opacity > 0)
			m_opacity = opacity;
	}
}

// 0x402970
void SetupOpacityPopup::show() {
	CCNode* parent = m_targetScene;
	if (!parent)
		parent = CCDirector::sharedDirector()->getRunningScene();
	if (m_zOrderPriority == 0)
		m_zOrderPriority = 105;
	parent->addChild(this, m_zOrderPriority);
}

// 0x402890
void SetupOpacityPopup::onClose(CCObject* sender) {
	m_targetIDInput->setDelegate(NULL);
	m_targetIDInput->onClickTrackNode(false);
	CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(false);
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

// 0x402940
void SetupOpacityPopup::keyBackClicked() {
	onClose(NULL);
}

// 0x402dc0
void SetupOpacityPopup::updateDurLabel() {
	m_durLabel->setString(CCString::createWithFormat("FadeTime: %.01f", m_duration)->getCString());
}

// 0x402e40
void SetupOpacityPopup::updateOpacityLabel() {
	m_opacityLabel->setString(CCString::createWithFormat("Opacity: %.02f", m_opacity)->getCString());
}

// 0x404440
void SetupOpacityPopup::updateDuration() {
	if (m_targetObject) {
		m_targetObject->setEffectDuration(m_duration);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setEffectDuration(m_duration);
	}
}

// 0x4044e0
void SetupOpacityPopup::updateOpacity() {
	if (m_targetObject) {
		m_targetObject->setTargetOpacity(m_opacity);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setTargetOpacity(m_opacity);
	}
}

// 0x404580 (thumb tag 1: fade time 0..10, tag 2: opacity, snapped to 0 / 1 near the ends)
void SetupOpacityPopup::sliderChanged(CCObject* sender) {
	float value = static_cast<SliderThumb*>(sender)->getValue();
	if (static_cast<CCNode*>(sender)->getTag() == 1) {
		m_duration = value * 10.f;
		updateDuration();
		updateDurLabel();
	}
	else if (static_cast<CCNode*>(sender)->getTag() == 2) {
		m_opacity = CCString::createWithFormat("%.02f", value)->floatValue();
		if (m_opacity <= 0.02f)
			m_opacity = 0;
		else if (m_opacity >= 0.98f)
			m_opacity = 1.f;
		updateOpacity();
		updateOpacityLabel();
	}
}

// 0x404870
void SetupOpacityPopup::updateTouchTriggered() {
	if (m_targetObject) {
		m_targetObject->setTouchTriggered(m_touchTriggered);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setTouchTriggered(m_touchTriggered);
	}
}

// 0x404910
void SetupOpacityPopup::updateSpawnedByTrigger() {
	if (m_targetObject) {
		m_targetObject->setSpawnedByTrigger(m_spawnedByTrigger);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setSpawnedByTrigger(m_spawnedByTrigger);
	}
}

// 0x404a30 (touch and spawn triggered exclude each other; the GameToolbox toggles are on when the flag is set)
void SetupOpacityPopup::onTouchTriggered(CCObject* sender) {
	m_touchTriggered = !m_touchTriggered;
	if (m_touchTriggered && m_spawnedByTrigger) {
		m_spawnedByTrigger = false;
		updateSpawnedByTrigger();
		m_spawnTriggerToggle->toggle(m_spawnedByTrigger);
	}
	updateTouchTriggered();
}

// 0x4049b0
void SetupOpacityPopup::onSpawnedByTrigger(CCObject* sender) {
	m_spawnedByTrigger = !m_spawnedByTrigger;
	if (m_spawnedByTrigger && m_touchTriggered) {
		m_touchTriggered = false;
		updateTouchTriggered();
		m_touchTriggerToggle->toggle(m_touchTriggered);
	}
	updateSpawnedByTrigger();
}

// 0x402ec0 (the trigger's label, tag 999, shows the group ID)
void SetupOpacityPopup::updateEditorLabel() {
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

// 0x402ff0
void SetupOpacityPopup::updateTextInputLabel() {
	m_disableTextDelegate = true;
	m_targetIDInput->setString(CCString::createWithFormat("%i", m_targetGroupID)->getCString());
	m_disableTextDelegate = false;
}

// 0x404680 (group IDs 0..999)
void SetupOpacityPopup::updateTargetID() {
	m_targetGroupID = MIN(MAX(m_targetGroupID, 0), 999);
	if (m_targetObject) {
		m_targetObject->setTargetID(m_targetGroupID);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setTargetID(m_targetGroupID);
	}
}

// 0x404740 (tag 1: previous, else next)
void SetupOpacityPopup::onTargetIDArrow(CCObject* sender) {
	if (((CCNode*)sender)->getTag() == 1)
		m_targetGroupID--;
	else
		m_targetGroupID++;
	updateTargetID();
	updateEditorLabel();
	updateTextInputLabel();
}

// 0x4047c0
void SetupOpacityPopup::textChanged(CCTextInputNode* input) {
	if (m_disableTextDelegate)
		return;
	m_targetGroupID = atoi(input->getString().c_str());
	updateTargetID();
	updateEditorLabel();
}

// 0x402750
void SetupOpacityPopup::textInputClosed(CCTextInputNode* input) {
	textChanged(input);
}

// 0x402810
void SetupOpacityPopup::textInputShouldOffset(CCTextInputNode* input, float offset) {
	m_internalLayer->stopAllActions();
	m_internalLayer->runAction(CCMoveTo::create(0.2f, CCPoint(0, offset)));
}

// 0x402780
void SetupOpacityPopup::textInputReturn(CCTextInputNode* input) {
	m_internalLayer->stopAllActions();
	m_internalLayer->runAction(CCMoveTo::create(0.2f, CCPoint(0, 0)));
}
