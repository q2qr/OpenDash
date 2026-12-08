#include "RetryLevelLayer.h"
#include "GameManager.h"
#include "GameSoundManager.h"
#include "PlatformToolbox.h"
#include "EveryplayToolbox.h"
USING_NS_CC;

RetryLevelLayer* RetryLevelLayer::create()
{
	RetryLevelLayer* pRet = new RetryLevelLayer();
	pRet->setHideBackButton(true);
	if (pRet && pRet->init(" ", 230.0f))
	{
		pRet->autorelease();
		return pRet;
	}
	else
	{
		delete pRet;
		pRet = NULL;
		return NULL;
	}
}

void RetryLevelLayer::customSetup()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	
	CCLabelBMFont* lvlNameLabel = CCLabelBMFont::create(PLAY_LAYER->getLevel()->getLevelName().c_str(), "bigFont.fnt");
	lvlNameLabel->setPosition(ccp(winSize.width * 0.5f, (winSize.height * 0.5f) + 80.0f));
	m_internalLayer->addChild(lvlNameLabel);
	lvlNameLabel->limitLabelWidth(320.0f, 0.0f, 0.0f);
	
	this->setupLastProgress();
	
	m_internalLayer->removeChildByTag(0, true);
	m_internalLayer->removeChildByTag(1, true);
	m_uiMenu->setVisible(false);

	m_endPosition = m_endPosition + ccp(0.0f, 5.0f);
	CCPoint jumpLabelPos = ccp(winSize.width * 0.5f, (winSize.height * 0.5f) - 10.0f);
	
	CCLabelBMFont* jumpsLabel = CCLabelBMFont::create(CCString::createWithFormat("Jumps: %i", PLAY_LAYER->getJumps())->getCString(), "goldFont.fnt");
	m_internalLayer->addChild(jumpsLabel, 3);

	jumpsLabel->setPosition(jumpLabelPos);
	jumpsLabel->setScale(0.8f);

	int time = (int)PLAY_LAYER->getClkTimer();
	int seconds = time % 60;
	int minutes = (time / 60) % 60;
	int hours = time / 3600;
	const char* timeStr;
	if (hours != 0)
		timeStr = CCString::createWithFormat("%02d:%02d:%02d", hours, minutes, seconds)->getCString();
	else
		timeStr = CCString::createWithFormat("%02d:%02d", minutes, seconds)->getCString();

	CCLabelBMFont* timeLabel = CCLabelBMFont::create(CCString::createWithFormat("Time: %s", timeStr)->getCString(), "goldFont.fnt");
	m_internalLayer->addChild(timeLabel, 3);
	timeLabel->setPosition(jumpsLabel->getPosition() + ccp(0.0f, -24.0f));
	timeLabel->setScale(0.8f);

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 1);
	CCPoint buttonBasePos = m_buttonMenu->convertToNodeSpace(m_internalLayer->convertToWorldSpace(ccp(winSize.width * 0.5f, (winSize.height * 0.5f) - 115.0f - 10.0f)));
	
	CCSprite* replayBtnSpr = CCSprite::createWithSpriteFrameName("GJ_replayBtn_001.png");
	CCMenuItemSpriteExtra* replayBtnExtra = CCMenuItemSpriteExtra::create(replayBtnSpr, nullptr, this, menu_selector(RetryLevelLayer::onReplay));
	m_buttonMenu->addChild(replayBtnExtra);
	replayBtnExtra->setPosition(buttonBasePos + ccp(-100.0f, 0.0f));

	CCSprite* menuBtnSpr = CCSprite::createWithSpriteFrameName("GJ_menuBtn_001.png");
	CCMenuItemSpriteExtra* menuBtnExtra = CCMenuItemSpriteExtra::create(menuBtnSpr, nullptr, this, menu_selector(RetryLevelLayer::onMenu));
	m_buttonMenu->addChild(menuBtnExtra);
	menuBtnExtra->setPosition(buttonBasePos + ccp(100.0f, 0.0f));

	if (GM->getRecordGameplay() && !PLAY_LAYER->getPracticeMode()
		&& !PLAY_LAYER->getTestMode() && EveryplayToolbox::isRecordingSupported()) {
		CCSprite* replaySpr = CCSprite::createWithSpriteFrameName("GJ_watchReplay_001.png");
		replaySpr->setRotation(-10.0f);
		CCMenuItemSpriteExtra* everyplayBtn = CCMenuItemSpriteExtra::create(replaySpr, nullptr, this, menu_selector(RetryLevelLayer::onEveryplay));
		m_buttonMenu->addChild(everyplayBtn);
		CCPoint everyplayPos = ccp(winSize.width * 0.5f - 150.0f, winSize.height * 0.5f - 45.0f);
		everyplayPos = m_buttonMenu->convertToNodeSpace(m_internalLayer->convertToWorldSpace(everyplayPos));
		everyplayBtn->setPosition(everyplayPos);
		CCActionInterval* grow = CCEaseInOut::create(CCScaleTo::create(0.7f, 1.025f), 2.0f);
		CCActionInterval* shrink = CCEaseInOut::create(CCScaleTo::create(0.7f, 0.975f), 2.0f);
		replaySpr->runAction(CCRepeatForever::create(CCSequence::create(grow, shrink, nullptr)));
	}
	
	m_internalLayer->setPosition(m_endPosition);

	if (PlatformToolbox::isControllerConnected()) {
		CCSprite* startIcon = CCSprite::createWithSpriteFrameName("controllerBtn_Start_001.png");
		m_internalLayer->addChild(startIcon, 10);
		CCPoint iconPos = m_internalLayer->convertToNodeSpace(replayBtnExtra->getParent()->convertToWorldSpace(replayBtnExtra->getPosition()));
		startIcon->setPosition(iconPos + ccp(0.0f, -25.0f));

		CCSprite* bIcon = CCSprite::createWithSpriteFrameName("controllerBtn_B_001.png");
		m_internalLayer->addChild(bIcon, 10);
		iconPos = m_internalLayer->convertToNodeSpace(menuBtnExtra->getParent()->convertToWorldSpace(menuBtnExtra->getPosition()));
		bIcon->setPosition(iconPos + ccp(0.0f, -25.0f));
		bIcon->setScale(0.8f);
	}
	
	PlatformToolbox::tryShowRateDialog("Geometry Dash");
}

void RetryLevelLayer::setupLastProgress()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCSprite* progressBar = CCSprite::create("GJ_progressBar_001.png");
	progressBar->setColor(ccc3(0, 0, 0)); // yet again robtop could've used ccWHITE here but didn't
	progressBar->setOpacity(125);
	progressBar->setScale(1.0f);
	m_internalLayer->addChild(progressBar, 3);
	progressBar->setPosition(ccp(winSize.width * 0.5f, (winSize.height * 0.5f) + 25.0f));

	CCSprite* progressFill = CCSprite::create("GJ_progressBar_001.png");
	progressFill->setScaleX(0.992f);
	progressFill->setScaleY(0.86f);
	progressFill->setColor(ccGREEN);
	float fillInset = progressFill->getTextureRect().size.width - progressFill->getTextureRect().size.width * 0.992f;
	progressBar->addChild(progressFill, 1);
	progressFill->setAnchorPoint(ccp(0.0f, 0.5f));
	progressFill->setPosition(ccp(fillInset * 0.5f, progressBar->getContentSize().height * 0.5f));

	float progressBarW = progressFill->getTextureRect().size.width;
	progressFill->setTextureRect(CCRect(0, 0,
		MIN(progressBarW, PLAY_LAYER->getLastRunPercent() / 100.0f * progressBarW),
		progressFill->getTextureRect().size.height));

	CCLabelBMFont* pctLabel = CCLabelBMFont::create(CCString::createWithFormat("%i%%", PLAY_LAYER->getLastRunPercent())->getCString(), "bigFont.fnt");
	m_internalLayer->addChild(pctLabel, 4);
	pctLabel->setPosition(progressBar->getPosition());
	pctLabel->setScale(0.5f);

	CCLabelBMFont* atetemptLabel = CCLabelBMFont::create(CCString::createWithFormat("Attempt %i", PLAY_LAYER->getAttempts())->getCString(), "bigFont.fnt");
	m_internalLayer->addChild(atetemptLabel, 4);
	atetemptLabel->setPosition(progressBar->getPosition() + ccp(0.0f, 23.0f));
	atetemptLabel->setScale(0.5f);
}

void RetryLevelLayer::enterAnimFinished()
{
	if (GM->getRecordGameplay() && !PLAY_LAYER->getPracticeMode() && !PLAY_LAYER->getTestMode())
		EveryplayToolbox::stopRecording();
}

void RetryLevelLayer::showLayer(bool instantShow)
{
	m_internalLayer->stopAllActions();
	this->layerVisible();

	if (instantShow) {
		m_internalLayer->setPosition(m_endPosition);
		this->setOpacity(100);
		this->enterAnimFinished();
	}
	else {
		m_internalLayer->setScale(0.1f);
		CCEaseElasticOut* action = CCEaseElasticOut::create(CCScaleTo::create(0.5f, 1.0f), 0.6f);
		CCCallFunc* callback = CCCallFunc::create(this, callfunc_selector(RetryLevelLayer::enterAnimFinished));
		m_internalLayer->runAction(CCSequence::create(action, callback, nullptr));
		this->setOpacity(0);
		this->runAction(CCFadeTo::create(0.5f, 100));
	}
}

void RetryLevelLayer::keyBackClicked()
{
	if (!m_exiting) {
		m_exiting = true;
		onMenu(nullptr);
	}
}

// 0x2b97d0
void RetryLevelLayer::keyDown(enumKeyCodes key)
{
	switch (key) {
	case 0x20: // space
	case 0x3e9: // controller button (unnamed in the engine enum)
	case 0x3ed: // controller button (unnamed in the engine enum)
		onReplay(nullptr);
		break;
	case KEY_Escape:
	case KEY_Controller_B:
		onMenu(nullptr);
		break;
	default:
		CCLayer::keyDown(key);
		break;
	}
}

// 0x2b93a0: empty
void RetryLevelLayer::keyUp(enumKeyCodes key)
{
}

void RetryLevelLayer::onReplay(CCObject* sender)
{
	if (!GM->getGameVariable("0024"))
		PlatformToolbox::hideCursor();
	PLAY_LAYER->resetLevel();
	removeMeAndCleanup();
}

void RetryLevelLayer::onMenu(CCObject* sender)
{
	PLAY_LAYER->onQuit();
	this->exitLayer(nullptr);
	GameSoundManager::sharedManager()->playEffect("quitSound_01.ogg", 1.0f, 0.0f, 0.7f);
}

void RetryLevelLayer::onEveryplay(CCObject* sender)
{
	EveryplayToolbox::stopRecording();
	EveryplayToolbox::playLastRecording();
}

char const* RetryLevelLayer::getEndText()
{
	switch (rand() % 5) {
	case 2: return "Good Job!";
	case 3: return "Well Done!";
	case 4: return "Impressive!";
	default: return "Awesome!";
	}
}