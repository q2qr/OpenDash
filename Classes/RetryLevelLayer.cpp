#include "RetryLevelLayer.h"
#include "GameManager.h"
#include "GameSoundManager.h"
#include "PlatformToolbox.h"
#include "AdToolbox.h"
#include "AppDelegate.h"
USING_NS_CC;

RetryLevelLayer* RetryLevelLayer::create()
{
	RetryLevelLayer* pRet = new RetryLevelLayer();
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
	
	if (AppDelegate::get()->getIsIOS() && GM->getRecordGameplay() && !PLAY_LAYER->getPracticeMode()) {
		// 1.3 binary only calls getTestMode() here and discards the result (recording code stripped)
		PLAY_LAYER->getTestMode();
	}

	m_internalLayer->setPosition(m_endPosition);
	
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
	if (GM->getRecordGameplay() && !PLAY_LAYER->getPracticeMode())
		PLAY_LAYER->getTestMode();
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
	onMenu(nullptr);
}

void RetryLevelLayer::onReplay(CCObject*)
{
	PLAY_LAYER->resetLevel();
	CCNode::removeMeAndCleanup();
}

void RetryLevelLayer::onMenu(CCObject*)
{
	PLAY_LAYER->onQuit();
	this->exitLayer(nullptr);
	GameSoundManager::sharedManager()->playEffect("quitSound_01.ogg", 1.0f, 0.0f, 0.7f);
}

void RetryLevelLayer::onEveryplay(CCObject*) {}

void RetryLevelLayer::onMoreGames(CCObject*)
{
	if (GameManager::sharedState()->showInterstitialForced())
		return;

	if (!AdToolbox::hasCachedMoreApps())
		AdToolbox::cacheMoreApps();
	else
		AdToolbox::showMoreApps();
}

char const* RetryLevelLayer::getEndText()
{
	// 1.3 binary: arc4random() % 5 (case 5 is unreachable but present); rand() used for the Win32 port
	switch ((unsigned int)rand() % 5) {
	case 2: return "Good Job!";
	case 3: return "Well Done!";
	case 4: return "Impressive!";
	case 5: return "Amazing!";
	default: return "Awesome!";
	}
}