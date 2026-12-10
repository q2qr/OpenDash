#include "GJMoveCommandLayer.h"
#include "EffectGameObject.h"
#include "ButtonSprite.h"
#include "GameToolbox.h"
#include "GroupCommandObject.h"
#include "Slider.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "InfoAlertButton.h"

USING_NS_CC;
USING_NS_CC_EXT;

// inlined into GJMoveCommandLayer::create @0x4005b0 (only these are set; 0x215 is left to determineStartValues)
GJMoveCommandLayer::GJMoveCommandLayer() {
	m_targetObjects = NULL;
	m_targetObject = NULL;
	m_easing = 0;
	m_touchTriggerToggle = NULL;
	m_spawnTriggerToggle = NULL;
	m_touchTriggered = false;
	m_lockX = false;
	m_lockY = false;
}

// 0x3fd710
GJMoveCommandLayer::~GJMoveCommandLayer() {
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
	CC_SAFE_RELEASE(m_targetObject);
	CC_SAFE_RELEASE(m_targetObjects);
}

// 0x4005b0
GJMoveCommandLayer* GJMoveCommandLayer::create(EffectGameObject* target, CCArray* targets) {
	GJMoveCommandLayer* pRet = new GJMoveCommandLayer();
	if (pRet->init(target, targets)) {
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return NULL;
}

// 0x3fe600
bool GJMoveCommandLayer::init(EffectGameObject* target, CCArray* targets) {
	if (!initWithColor(ccc4(0, 0, 0, 75)))
		return false;

	if (target) {
		m_targetObject = target;
		target->retain();
	}
	else {
		m_targetObjects = targets;
		targets->retain();
	}
	m_showInstant = true;
	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);
	setTouchEnabled(true);
	setKeypadEnabled(true);
	m_disableTextDelegate = true;
	setOpacity(200);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setContentSize(CCSize(430, 310));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f));

	CCLabelBMFont* title = CCLabelBMFont::create("Setup move command", "bigFont.fnt");
	title->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 155.f - 15.f));
	m_internalLayer->addChild(title);
	title->setScale(0.6f);

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);
	m_controlTouchID = -1;

	CCMenuItemSpriteExtra* okBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("OK"), NULL, this, menu_selector(GJMoveCommandLayer::onClose));
	m_buttonMenu->addChild(okBtn);
	m_buttonMenu->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f - 155.f + 25.f));

	InfoAlertButton* infoBtn = InfoAlertButton::create("Move command help",
		"Move a target group. <cy>10 points</c> = <cp>1 grid step</c>.\n<cy>- Move commands stack</c>\n<cl>- Lock to player x/y will make the blocks move the same speed as the player for the set duration.</c>\n<cg>- Easing modifies the movement acceleration</c>", 1.f);
	m_buttonMenu->addChild(infoBtn);
	infoBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f + 215.f - 18.f, winSize.height * 0.5f + 155.f - 18.f)));

	determineStartValues();

	// move time
	CCPoint timePos(winSize.width * 0.5f, winSize.height * 0.5f - 60.f);

	CCLabelBMFont* timeLabel = CCLabelBMFont::create("Move Time: ", "goldFont.fnt");
	timeLabel->setScale(0.7f);
	timeLabel->setPosition(timePos);
	timeLabel->setAnchorPoint(CCPoint(1.f, 0.5f));
	m_internalLayer->addChild(timeLabel);

	CCScale9Sprite* timeBG = CCScale9Sprite::create("square02_small.png", CCRect(0, 0, 40, 40));
	timeBG->setOpacity(100);
	timeBG->setContentSize(CCSize(70, 30));
	m_internalLayer->addChild(timeBG, -1);
	timeBG->setPosition(timePos + CCPoint(45, 0));

	m_durationInput = CCTextInputNode::create(50, 40, m_duration == -99999.f ? "Mixed" : "Num", "Thonburi", 24, "bigFont.fnt");
	m_internalLayer->addChild(m_durationInput, 20);
	m_durationInput->setPosition(timeBG->getPosition());
	m_durationInput->setMaxLabelScale(0.6f);
	m_durationInput->setMaxLabelWidth(200.f);
	m_durationInput->getTextField()->setVisible(false);
	m_durationInput->setCharLimit(4);
	m_durationInput->setAllowedChars("0123456789.");
	m_durationInput->setLabelPlaceholderColor(ccc3(120, 170, 240));
	m_durationInput->setLabelPlaceholderScale(0.5f);
	m_durationInput->setClearAtZero(true);
	m_durationInput->setDelegate(this);
	m_durationInput->setTag(3);

	m_durationSlider = Slider::create(this, menu_selector(GJMoveCommandLayer::sliderChanged), 0.8f);
	m_durationSlider->setBarVisibility(false);
	m_internalLayer->addChild(m_durationSlider);
	m_durationSlider->setPosition(timePos + CCPoint(0, -32));
	float durValue = m_duration / 10.f;
	m_durationSlider->setValue(durValue < 1.f ? MAX(durValue, 0.f) : 1.f);
	updateDurLabel(false);

	// easing
	CCLabelBMFont* easingTitle = CCLabelBMFont::create("Easing", "goldFont.fnt");
	easingTitle->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 10.f));
	m_internalLayer->addChild(easingTitle);
	easingTitle->setScale(0.8f);

	m_easingLabel = CCLabelBMFont::create(" ", "bigFont.fnt");
	m_internalLayer->addChild(m_easingLabel);
	m_easingLabel->setPosition(easingTitle->getPosition() + CCPoint(0, -30));
	m_easingLabel->setScale(0.7f);

	CCSprite* nextSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
	nextSpr->setFlipX(true);
	nextSpr->setScale(0.7f);
	CCMenuItemSpriteExtra* nextBtn = CCMenuItemSpriteExtra::create(nextSpr, NULL, this, menu_selector(GJMoveCommandLayer::onEasing));
	m_buttonMenu->addChild(nextBtn);
	nextBtn->setPosition(m_buttonMenu->convertToNodeSpace(m_easingLabel->getPosition() + CCPoint(100, 0)));
	nextBtn->setSizeMult(2.f);
	nextBtn->setTag(1);

	CCSprite* prevSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
	prevSpr->setScale(0.7f);
	CCMenuItemSpriteExtra* prevBtn = CCMenuItemSpriteExtra::create(prevSpr, NULL, this, menu_selector(GJMoveCommandLayer::onEasing));
	m_buttonMenu->addChild(prevBtn);
	prevBtn->setPosition(m_buttonMenu->convertToNodeSpace(m_easingLabel->getPosition() + CCPoint(-100, 0)));
	prevBtn->setSizeMult(2.f);
	prevBtn->setTag(0);

	// move X (i = 0) and move Y (i = 1)
	for (int i = 0; i < 2; i++) {
		CCPoint labelPos(winSize.width * 0.5f + (i ? 105.f : -105.f), winSize.height * 0.5f + 95.f);
		CCLabelBMFont* label = CCLabelBMFont::create(i ? "Move Y:" : "Move X:", "goldFont.fnt");
		label->setScale(0.7f);
		label->setPosition(labelPos);
		label->setAnchorPoint(CCPoint(1.f, 0.5f));
		m_internalLayer->addChild(label);

		CCScale9Sprite* inputBG = CCScale9Sprite::create("square02_small.png", CCRect(0, 0, 40, 40));
		inputBG->setOpacity(100);
		inputBG->setContentSize(CCSize(70, 30));
		m_internalLayer->addChild(inputBG, -1);
		inputBG->setPosition(labelPos + CCPoint(45, 0));

		int value = i ? m_posY : m_posX;
		CCTextInputNode* input = CCTextInputNode::create(60, 40, value == -99999 ? "Mixed" : "Num", "Thonburi", 24, "bigFont.fnt");
		m_internalLayer->addChild(input, 20);
		input->setPosition(inputBG->getPosition());
		input->setMaxLabelScale(0.6f);
		input->setMaxLabelWidth(200.f);
		input->getTextField()->setVisible(false);
		input->setCharLimit(5);
		input->setAllowedChars("0123456789-");
		input->setLabelPlaceholderColor(ccc3(120, 170, 240));
		input->setLabelPlaceholderScale(0.5f);
		input->setDelegate(this);
		input->setClearAtZero(true);
		if (i) {
			m_yInput = input;
			input->setTag(1);
		}
		else {
			m_xInput = input;
			input->setTag(0);
		}

		Slider* slider = Slider::create(this, i ? menu_selector(GJMoveCommandLayer::sliderYChanged) : menu_selector(GJMoveCommandLayer::sliderXChanged), 0.8f);
		slider->setBarVisibility(false);
		m_internalLayer->addChild(slider);
		slider->setPosition(labelPos + CCPoint(0, -32));
		slider->setValue(value == -99999 ? 0.5f : sliderValueFromPos(value));

		CCPoint lockPos(labelPos.x - 60.f, labelPos.y - 60.f);
		if (i) {
			m_ySlider = slider;
			GameToolbox::createToggleButton("Lock to player Y", menu_selector(GJMoveCommandLayer::onLockPlayerY), m_lockY, m_buttonMenu,
				lockPos, this, m_internalLayer, 0.6f, 0.4f, 0, CCPoint(8, 0), "bigFont.fnt", false, 0);
		}
		else {
			m_xSlider = slider;
			GameToolbox::createToggleButton("Lock to player X", menu_selector(GJMoveCommandLayer::onLockPlayerX), m_lockX, m_buttonMenu,
				lockPos, this, m_internalLayer, 0.6f, 0.4f, 0, CCPoint(8, 0), "bigFont.fnt", false, 0);
		}
	}

	CCPoint togglePos(winSize.width * 0.5f - 196.f, winSize.height * 0.5f - 110.f);
	m_touchTriggerToggle = GameToolbox::createToggleButton("Touch Triggered", menu_selector(GJMoveCommandLayer::onTouchTriggered), m_touchTriggered, m_buttonMenu,
		togglePos, this, m_internalLayer, 0.6f, 0.35f, 0, CCPoint(8, 0), "bigFont.fnt", false, 0);
	m_spawnTriggerToggle = GameToolbox::createToggleButton("Spawn Triggered", menu_selector(GJMoveCommandLayer::onSpawnedByTrigger), m_spawnedByTrigger, m_buttonMenu,
		togglePos + CCPoint(0, -25), this, m_internalLayer, 0.6f, 0.35f, 0, CCPoint(8, 0), "bigFont.fnt", false, 0);

	// target group ID
	CCPoint idPos(winSize.width * 0.5f + 170.f, winSize.height * 0.5f - 80.f);

	CCLabelBMFont* idText = CCLabelBMFont::create("Target\nGroup ID", "goldFont.fnt");
	idText->setScale(0.5f);
	m_internalLayer->addChild(idText);
	idText->setPosition(idPos + CCPoint(0, 75));

	CCScale9Sprite* idBG = CCScale9Sprite::create("square02_small.png", CCRect(0, 0, 40, 40));
	idBG->setOpacity(100);
	idBG->setContentSize(CCSize(50, 30));
	m_internalLayer->addChild(idBG, -1);
	idBG->setPosition(idPos);

	m_targetGroupIDInput = CCTextInputNode::create(50, 40, m_targetGroupID == -99999 ? "Mixed" : "Num", "Thonburi", 24, "bigFont.fnt");
	m_internalLayer->addChild(m_targetGroupIDInput, 20);
	m_targetGroupIDInput->setPosition(idPos);
	m_targetGroupIDInput->setMaxLabelScale(0.6f);
	m_targetGroupIDInput->setMaxLabelWidth(80.f);
	m_targetGroupIDInput->getTextField()->setVisible(false);
	m_targetGroupIDInput->setCharLimit(3);
	m_targetGroupIDInput->setAllowedChars("0123456789");
	m_targetGroupIDInput->setLabelPlaceholderColor(ccc3(120, 170, 240));
	m_targetGroupIDInput->setLabelPlaceholderScale(0.5f);
	m_targetGroupIDInput->setDelegate(this);
	m_targetGroupIDInput->setClearAtZero(true);
	m_targetGroupIDInput->setTag(2);

	CCPoint idMenuPos = m_buttonMenu->convertToNodeSpace(idPos);

	CCSprite* upSpr = CCSprite::createWithSpriteFrameName("edit_leftBtn_001.png");
	upSpr->setScale(1.4f);
	upSpr->setRotation(90.f);
	CCMenuItemSpriteExtra* upBtn = CCMenuItemSpriteExtra::create(upSpr, NULL, this, menu_selector(GJMoveCommandLayer::onUpdateGroupID));
	m_buttonMenu->addChild(upBtn);
	upBtn->setTag(1);
	upBtn->setPosition(idMenuPos + CCPoint(0, 40));
	upBtn->setSizeMult(2.f);

	CCSprite* downSpr = CCSprite::createWithSpriteFrameName("edit_rightBtn_001.png");
	downSpr->setScale(1.4f);
	downSpr->setRotation(90.f);
	CCMenuItemSpriteExtra* downBtn = CCMenuItemSpriteExtra::create(downSpr, NULL, this, menu_selector(GJMoveCommandLayer::onUpdateGroupID));
	m_buttonMenu->addChild(downBtn);
	downBtn->setTag(2);
	downBtn->setPosition(idMenuPos + CCPoint(0, -40));
	downBtn->setSizeMult(2.f);

	updateTextInputLabel();
	updateValueXLabel();
	updateValueYLabel();
	updateEasingLabel();
	m_disableTextDelegate = false;
	return true;
}

// 0x3fd9b0 (several triggers: a flag only if all have it, a value only if all share it, else -99999)
void GJMoveCommandLayer::determineStartValues() {
	m_duration = -99999.f;
	m_easing = -99999;
	m_posX = -99999;
	m_posY = -99999;
	m_targetGroupID = -99999;
	if (m_targetObject) {
		m_duration = m_targetObject->getEffectDuration();
		m_easing = m_targetObject->getMoveCommandEasing();
		m_posX = (int)m_targetObject->getMoveCommandPos().x;
		m_posY = (int)m_targetObject->getMoveCommandPos().y;
		m_targetGroupID = m_targetObject->getTargetID();
		m_touchTriggered = m_targetObject->getTouchTriggered();
		m_spawnedByTrigger = m_targetObject->getSpawnedByTrigger();
		m_lockX = m_targetObject->getMoveLockX();
		m_lockY = m_targetObject->getMoveLockY();
		return;
	}
	m_touchTriggered = true;
	m_spawnedByTrigger = true;
	m_lockX = true;
	m_lockY = true;
	float duration = -99999.f;
	int easing = -99999;
	int posX = -99999;
	int posY = -99999;
	int groupID = -99999;
	bool mixedDuration = false;
	bool mixedEasing = false;
	bool mixedX = false;
	bool mixedY = false;
	bool mixedGroup = false;
	for (unsigned int i = 0; i < m_targetObjects->count(); i++) {
		EffectGameObject* obj = (EffectGameObject*)m_targetObjects->objectAtIndex(i);
		if (!obj->getTouchTriggered())
			m_touchTriggered = false;
		if (!obj->getSpawnedByTrigger())
			m_spawnedByTrigger = false;
		if (!obj->getMoveLockX())
			m_lockX = false;
		if (!obj->getMoveLockY())
			m_lockY = false;
		if (!mixedDuration) {
			if (duration == -99999.f)
				duration = obj->getEffectDuration();
			else if (duration != obj->getEffectDuration()) {
				mixedDuration = true;
				duration = -99999.f;
			}
		}
		if (!mixedEasing) {
			if (easing == -99999)
				easing = obj->getMoveCommandEasing();
			else if (easing != obj->getMoveCommandEasing()) {
				mixedEasing = true;
				easing = -99999;
			}
		}
		if (!mixedX) {
			if (posX == -99999)
				posX = (int)obj->getMoveCommandPos().x;
			else if (posX != (int)obj->getMoveCommandPos().x) {
				mixedX = true;
				posX = -99999;
			}
		}
		if (!mixedY) {
			if (posY == -99999)
				posY = (int)obj->getMoveCommandPos().y;
			else if (posY != (int)obj->getMoveCommandPos().y) {
				mixedY = true;
				posY = -99999;
			}
		}
		if (!mixedGroup) {
			if (groupID == -99999)
				groupID = obj->getTargetID();
			else if (groupID != obj->getTargetID()) {
				mixedGroup = true;
				groupID = -99999;
			}
		}
	}
	if (duration != -99999.f)
		m_duration = duration;
	if (easing != -99999)
		m_easing = easing;
	if (posX != -99999)
		m_posX = posX;
	if (posY != -99999)
		m_posY = posY;
	if (groupID != -99999)
		m_targetGroupID = groupID;
}

// 0x3fd4a0
void GJMoveCommandLayer::onClose(CCObject* sender) {
	m_durationInput->setDelegate(NULL);
	m_durationInput->onClickTrackNode(false);
	m_targetGroupIDInput->setDelegate(NULL);
	m_targetGroupIDInput->onClickTrackNode(false);
	m_xInput->setDelegate(NULL);
	m_xInput->onClickTrackNode(false);
	m_yInput->setDelegate(NULL);
	m_yInput->onClickTrackNode(false);
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

// 0x3fd5b0
void GJMoveCommandLayer::keyBackClicked() {
	onClose(NULL);
}

// 0x3fd480
void GJMoveCommandLayer::textInputClosed(CCTextInputNode* input) {
	textChanged(input);
}

// 0x3fd680
void GJMoveCommandLayer::textInputShouldOffset(CCTextInputNode* input, float offset) {
	m_internalLayer->stopAllActions();
	m_internalLayer->runAction(CCMoveTo::create(0.2f, CCPoint(0, offset)));
}

// 0x3fd5f0
void GJMoveCommandLayer::textInputReturn(CCTextInputNode* input) {
	m_internalLayer->stopAllActions();
	m_internalLayer->runAction(CCMoveTo::create(0.2f, CCPoint(0, 0)));
}

// 0x400ee0 (input tags: 0 move X, 1 move Y, 2 target group, 3 move time; X / Y are typed in grid units / 3)
void GJMoveCommandLayer::textChanged(CCTextInputNode* input) {
	if (m_disableTextDelegate)
		return;
	switch (input->getTag()) {
	case 0:
		m_posX = atoi(input->getString().c_str()) * 3;
		updateMoveCommandPosX();
		m_xSlider->setValue(MIN(sliderValueFromPos(m_posX), 1.f));
		break;
	case 1:
		m_posY = atoi(input->getString().c_str()) * 3;
		updateMoveCommandPosY();
		m_ySlider->setValue(MIN(sliderValueFromPos(m_posY), 1.f));
		break;
	case 2: {
		int groupID = atoi(input->getString().c_str());
		m_targetGroupID = groupID > 0 ? groupID : 1;
		updateTargetGroupID();
		updateEditorLabel();
		break;
	}
	case 3: {
		m_duration = CCString::createWithFormat("%.02f", (float)strtod(input->getString().c_str(), NULL))->floatValue();
		updateDuration();
		float value = m_duration / 10.f;
		m_durationSlider->setValue(value < 1.f ? MAX(value, 0.f) : 1.f);
		break;
	}
	}
}

// 0x3fde40
float GJMoveCommandLayer::sliderValueFromPos(int pos) {
	float value = floorf(pos / 3) / 200.f + 0.5f;
	return value < 1.f ? MAX(value, 0.f) : 1.f;
}

// 0x3fded0
int GJMoveCommandLayer::posFromSliderValue(float value) {
	return (int)(floorf((value - 0.5f) * 200.f) * 3.f);
}

// 0x3fdf20
void GJMoveCommandLayer::updateEasingLabel() {
	const char* text = "Mixed";
	if (m_easing != -99999)
		text = GroupCommandObject::easeToText(m_easing);
	m_easingLabel->setString(text);
	m_easingLabel->limitLabelWidth(150.f, 0.7f, 0);
}

// 0x3fdfa0 (whole numbers without decimals unless forceDecimals)
void GJMoveCommandLayer::updateDurLabel(bool forceDecimals) {
	m_disableTextDelegate = true;
	const char* text;
	if (m_duration == -99999.f)
		text = "Mixed";
	else if (!forceDecimals && m_duration - (int)m_duration == 0)
		text = CCString::createWithFormat("%i", (int)m_duration)->getCString();
	else
		text = CCString::createWithFormat("%.02f", m_duration)->getCString();
	m_durationInput->setString(text);
	m_disableTextDelegate = false;
}

// 0x3fe0e0
void GJMoveCommandLayer::updateValueXLabel() {
	m_disableTextDelegate = true;
	const char* text = "";
	if (m_posX != -99999)
		text = CCString::createWithFormat("%i", (int)floorf(m_posX / 3))->getCString();
	m_xInput->setString(text);
	m_disableTextDelegate = false;
}

// 0x3fe1e0
void GJMoveCommandLayer::updateValueYLabel() {
	m_disableTextDelegate = true;
	const char* text = "";
	if (m_posY != -99999)
		text = CCString::createWithFormat("%i", (int)floorf(m_posY / 3))->getCString();
	m_yInput->setString(text);
	m_disableTextDelegate = false;
}

// 0x3fe520
void GJMoveCommandLayer::updateTextInputLabel() {
	m_disableTextDelegate = true;
	const char* text = "";
	if (m_targetGroupID != -99999)
		text = CCString::createWithFormat("%i", m_targetGroupID)->getCString();
	m_targetGroupIDInput->setString(text);
	m_disableTextDelegate = false;
}

// 0x3fe2e0
void GJMoveCommandLayer::updateTouchTriggered() {
	if (m_targetObject) {
		m_targetObject->setTouchTriggered(m_touchTriggered);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setTouchTriggered(m_touchTriggered);
	}
}

// 0x3fe380
void GJMoveCommandLayer::updateSpawnedByTrigger() {
	if (m_targetObject) {
		m_targetObject->setSpawnedByTrigger(m_spawnedByTrigger);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setSpawnedByTrigger(m_spawnedByTrigger);
	}
}

// 0x3fe4a0 (touch and spawn triggered exclude each other)
void GJMoveCommandLayer::onTouchTriggered(CCObject* sender) {
	m_touchTriggered = !m_touchTriggered;
	if (m_touchTriggered && m_spawnedByTrigger) {
		m_spawnedByTrigger = false;
		updateSpawnedByTrigger();
		m_spawnTriggerToggle->toggle(m_spawnedByTrigger);
	}
	updateTouchTriggered();
}

// 0x3fe420
void GJMoveCommandLayer::onSpawnedByTrigger(CCObject* sender) {
	m_spawnedByTrigger = !m_spawnedByTrigger;
	if (m_spawnedByTrigger && m_touchTriggered) {
		m_touchTriggered = false;
		updateTouchTriggered();
		m_touchTriggerToggle->toggle(m_touchTriggered);
	}
	updateSpawnedByTrigger();
}

// 0x3fd900
void GJMoveCommandLayer::onLockPlayerX(CCObject* sender) {
	m_lockX = !m_lockX;
	if (m_targetObject) {
		m_targetObject->setMoveLockX(m_lockX);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setMoveLockX(m_lockX);
	}
}

// 0x3fd850
void GJMoveCommandLayer::onLockPlayerY(CCObject* sender) {
	m_lockY = !m_lockY;
	if (m_targetObject) {
		m_targetObject->setMoveLockY(m_lockY);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setMoveLockY(m_lockY);
	}
}

// 0x400770
void GJMoveCommandLayer::updateTargetGroupID() {
	if (m_targetObject) {
		m_targetObject->setTargetID(m_targetGroupID);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setTargetID(m_targetGroupID);
	}
}

// 0x400800
void GJMoveCommandLayer::updateMoveCommandEasing() {
	if (m_targetObject) {
		m_targetObject->setMoveCommandEasing(m_easing);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setMoveCommandEasing(m_easing);
	}
}

// 0x400890 (tag 1: next easing, else previous; 0..18)
void GJMoveCommandLayer::onEasing(CCObject* sender) {
	int easing = m_easing;
	if (static_cast<CCNode*>(sender)->getTag() == 1)
		easing++;
	else
		easing--;
	m_easing = MIN(MAX(easing, 0), 18);
	updateMoveCommandEasing();
	updateEasingLabel();
}

// 0x400900
void GJMoveCommandLayer::updateMoveCommandPosX() {
	if (m_targetObject) {
		m_targetObject->setMoveCommandPos(CCPoint((float)m_posX, m_targetObject->getMoveCommandPos().y));
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++) {
			EffectGameObject* obj = (EffectGameObject*)m_targetObjects->objectAtIndex(i);
			obj->setMoveCommandPos(CCPoint((float)m_posX, obj->getMoveCommandPos().y));
		}
	}
}

// 0x400a90
void GJMoveCommandLayer::updateMoveCommandPosY() {
	if (m_targetObject) {
		m_targetObject->setMoveCommandPos(CCPoint(m_targetObject->getMoveCommandPos().x, (float)m_posY));
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++) {
			EffectGameObject* obj = (EffectGameObject*)m_targetObjects->objectAtIndex(i);
			obj->setMoveCommandPos(CCPoint(obj->getMoveCommandPos().x, (float)m_posY));
		}
	}
}

// 0x400a30
void GJMoveCommandLayer::sliderXChanged(CCObject* sender) {
	m_posX = posFromSliderValue(static_cast<SliderThumb*>(sender)->getValue());
	updateValueXLabel();
	updateMoveCommandPosX();
}

// 0x400bc0
void GJMoveCommandLayer::sliderYChanged(CCObject* sender) {
	m_posY = posFromSliderValue(static_cast<SliderThumb*>(sender)->getValue());
	updateValueYLabel();
	updateMoveCommandPosY();
}

// 0x400c20
void GJMoveCommandLayer::updateDuration() {
	if (m_targetObject) {
		m_targetObject->setEffectDuration(m_duration);
	}
	else if (m_targetObjects) {
		for (unsigned int i = 0; i < m_targetObjects->count(); i++)
			((EffectGameObject*)m_targetObjects->objectAtIndex(i))->setEffectDuration(m_duration);
	}
}

// 0x400cb0 (move time 0..10)
void GJMoveCommandLayer::sliderChanged(CCObject* sender) {
	m_duration = static_cast<SliderThumb*>(sender)->getValue() * 10.f;
	updateDuration();
	updateDurLabel(true);
}

// 0x400d20 (the trigger's label, tag 999, shows the group ID)
void GJMoveCommandLayer::updateEditorLabel() {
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

// 0x400e50 (tag 1: +1, else -1; group IDs 1..999)
void GJMoveCommandLayer::onUpdateGroupID(CCObject* sender) {
	int groupID = m_targetGroupID;
	if (static_cast<CCNode*>(sender)->getTag() == 1)
		groupID++;
	else
		groupID--;
	m_targetGroupID = MIN(MAX(groupID, 1), 999);
	updateTargetGroupID();
	updateEditorLabel();
	updateTextInputLabel();
}
