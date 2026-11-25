#include "EndLevelLayer.h"
#include "GameManager.h"
#include "GameSoundManager.h"
#include "TextArea.h"
#include "CCCircleWave.h"
#include "AdToolbox.h"
#include "AppDelegate.h"
#include "PlatformToolbox.h"
#include "SimpleAudioEngine.h"
USING_NS_CC;
using namespace CocosDenshion;

EndLevelLayer::EndLevelLayer()
{
	m_buttonMenu = nullptr;
}

EndLevelLayer::~EndLevelLayer()
{
}

EndLevelLayer* EndLevelLayer::create()
{
	EndLevelLayer* pRet = new EndLevelLayer();
	if (pRet->init(" ", 230.0f)) {
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

void EndLevelLayer::customSetup()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCSprite* title = CCSprite::createWithSpriteFrameName(
		PLAY_LAYER->getPracticeMode() ? "GJ_practiceComplete_001.png" : "GJ_levelComplete_001.png");
	title->setScale(0.8f);
	m_internalLayer->addChild(title, 15);
	title->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 65.0f));

	m_uiMenu->setVisible(false);
	m_endPosition = m_endPosition + ccp(0.0f, 5.0f);

	CCPoint attemptsPos = title->getPosition() + ccp(0.0f, -35.0f);
	CCLabelBMFont* attemptsLabel = CCLabelBMFont::create(
		CCString::createWithFormat("Attempts: %i", PLAY_LAYER->getAttempts())->getCString(), "goldFont.fnt");
	m_internalLayer->addChild(attemptsLabel, 3);
	attemptsLabel->setPosition(attemptsPos);
	attemptsLabel->setScale(0.8f);

	CCLabelBMFont* jumpsLabel = CCLabelBMFont::create(
		CCString::createWithFormat("Jumps: %i", PLAY_LAYER->getJumps())->getCString(), "goldFont.fnt");
	m_internalLayer->addChild(jumpsLabel, 3);
	jumpsLabel->setPosition(attemptsLabel->getPosition() + ccp(0.0f, -24.0f));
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

	CCLabelBMFont* timeLabel = CCLabelBMFont::create(
		CCString::createWithFormat("Time: %s", timeStr)->getCString(), "goldFont.fnt");
	m_internalLayer->addChild(timeLabel, 3);
	timeLabel->setPosition(jumpsLabel->getPosition() + ccp(0.0f, -24.0f));
	timeLabel->setScale(0.8f);

	if (PLAY_LAYER->getLevel()->getLevelType() == GJLevelType::LocalLevel) {
		TextArea* text = TextArea::create(" ", 620.0f, 0, ccp(0.5f, 1.0f), "bigFont.fnt");
		m_internalLayer->addChild(text);
		text->setScale(0.55f);
		text->setLineSpace(34.0f);
		text->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 51.0f));
		if (PLAY_LAYER->getTestMode())
			text->setString("You cannot verify a level if it contains a start pos.");
		else if (!PLAY_LAYER->getPracticeMode() || PLAY_LAYER->getLevel()->getIsVerified())
			text->setString("Level Verified!");
		else
			text->setString("Complete the level in normal mode to verify it!");
	}
	else if (PLAY_LAYER->getPracticeMode()) {
		TextArea* text = TextArea::create(" ", 620.0f, 0, ccp(0.5f, 1.0f), "bigFont.fnt");
		m_internalLayer->addChild(text);
		text->setScale(0.55f);
		text->setLineSpace(34.0f);
		text->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 51.0f));
		text->setString("Well done... Now try to complete it without any checkpoints!");
	}
	else {
		CCLabelBMFont* endText = CCLabelBMFont::create(this->getEndText(), "bigFont.fnt");
		m_internalLayer->addChild(endText, 3);
		endText->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 60.0f));
		if (endText->getContentSize().width > 346.0f)
			endText->setScale(346.0f / endText->getContentSize().width);
		endText->setScale(MIN(endText->getScale(), 0.9f));
	}

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 1);
	float buttonY = winSize.height * 0.5f - 115.0f - 10.0f;
	CCPoint buttonPos = m_buttonMenu->convertToNodeSpace(
		m_internalLayer->convertToWorldSpace(ccp(winSize.width * 0.5f, buttonY)));

	CCMenuItemSpriteExtra* replayBtn = CCMenuItemSpriteExtra::create(
		CCSprite::createWithSpriteFrameName("GJ_replayBtn_001.png"), nullptr, this, menu_selector(EndLevelLayer::onReplay));
	m_buttonMenu->addChild(replayBtn);
	replayBtn->setPosition(buttonPos + ccp(-100.0f, 0.0f));

	CCSprite* menuSpr = CCSprite::createWithSpriteFrameName("GJ_menuBtn_001.png");
	CCMenuItemSpriteExtra* menuBtn = CCMenuItemSpriteExtra::create(menuSpr, nullptr, this, menu_selector(EndLevelLayer::onMenu));
	m_buttonMenu->addChild(menuBtn);
	menuBtn->setPosition(buttonPos + ccp(100.0f, 0.0f));

	if (AppDelegate::get()->getIsIOS() && GM->getRecordGameplay() && !PLAY_LAYER->getPracticeMode()) {
		// 1.3 binary only calls getTestMode() here and discards the result (recording code stripped)
		PLAY_LAYER->getTestMode();
	}

	PlatformToolbox::tryShowRateDialog("Geometry Dash");
}

char const* EndLevelLayer::getEndText()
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

void EndLevelLayer::showLayer(bool instant)
{
	m_internalLayer->stopAllActions();
	this->layerVisible();

	if (!instant) {
		CCEaseBounceOut* move = CCEaseBounceOut::create(CCMoveTo::create(1.0f, m_endPosition));
		m_internalLayer->runAction(CCSequence::create(
			move, CCCallFunc::create(this, callfunc_selector(EndLevelLayer::enterAnimFinished)), nullptr));
		this->setOpacity(0);
		this->runAction(CCFadeTo::create(1.0f, 100));
		this->playStarEffect(0.7f);
	}
	else {
		m_internalLayer->setPosition(m_endPosition);
		this->setOpacity(100);
		this->enterAnimFinished();
		this->playStarEffect(0.0f);
	}
}

void EndLevelLayer::enterAnimFinished()
{
	if (GameManager::sharedState()->getRecordGameplay() && !PLAY_LAYER->getPracticeMode()) {
		if (!PLAY_LAYER->getTestMode()) {
			// TODO: only the getTestMode() call survives in the 1.71 Android binary (recording code stripped)
		}
	}
}

void EndLevelLayer::playStarEffect(float delay)
{
	if (!PLAY_LAYER->getDidAwardStars())
		return;

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	m_starPos = ccp(winSize.width * 0.5f + 120.0f, winSize.height * 0.5f - 10.0f);

	CCNode* starNode = CCNode::create();
	m_internalLayer->addChild(starNode, 10);
	int stars = PLAY_LAYER->getLevel()->getStars();

	CCSprite* star = CCSprite::createWithSpriteFrameName("GJ_bigStar_001.png");
	starNode->addChild(star);
	star->setPosition(ccp(0.0f, 15.0f));

	CCLabelBMFont* starLabel = CCLabelBMFont::create(CCString::createWithFormat("+%i", stars)->getCString(), "bigFont.fnt");
	starNode->addChild(starLabel);
	starLabel->setPosition(ccp(-2.0f, -16.0f));
	starLabel->setScale(0.7f);
	// TODO: the binary calls the virtual CCObject::setObjType with the raw value 4 on this label
	starLabel->setObjType((CCObjectType)4);

	starNode->setPosition(m_starPos);
	starNode->setScale(3.0f);

	CCCallFunc* finished = CCCallFunc::create(this, callfunc_selector(EndLevelLayer::starEnterFinished));
	CCEaseBounceOut* scale = CCEaseBounceOut::create(CCScaleTo::create(0.3f, 1.0f));
	starNode->runAction(CCSequence::create(CCDelayTime::create(delay), scale, nullptr));
	starNode->runAction(CCSequence::create(CCDelayTime::create(delay + 0.2f), finished, nullptr));

	star->setOpacity(0);
	starLabel->setOpacity(0);
	CCSequence* starFade = CCSequence::create(CCDelayTime::create(delay), CCFadeIn::create(0.3f), nullptr);
	CCSequence* labelFade = CCSequence::create(CCDelayTime::create(delay), CCFadeIn::create(0.3f), nullptr);
	star->runAction(starFade);
	starLabel->runAction(labelFade);
}

void EndLevelLayer::starEnterFinished()
{
	CCPoint pos = m_starPos + ccp(0.0f, 8.0f);

	CCParticleSystemQuad* particles = CCParticleSystemQuad::create("starEffect.plist");
	particles->setAutoRemoveOnFinish(true);
	m_internalLayer->addChild(particles, 9);
	particles->setPosition(pos);

	GameSoundManager::sharedManager()->playEffect("highscoreGet02.ogg", 1.0f, 0.0f, 1.0f);

	CCCircleWave* wave = CCCircleWave::create(10.0f, 90.0f, 0.4f, false);
	wave->setColor(ccc3(255, 255, 0));
	wave->setPosition(pos);
	m_internalLayer->addChild(wave, 9);
}

void EndLevelLayer::onMenu(CCObject*)
{
	PLAY_LAYER->onQuit();
	this->exitLayer(nullptr);
	GameSoundManager::sharedManager()->playEffect("quitSound_01.ogg", 1.0f, 0.0f, 0.7f);
}

void EndLevelLayer::onReplay(CCObject*)
{
	SimpleAudioEngine::sharedEngine()->stopBackgroundMusic(false);
	GameSoundManager::sharedManager()->playEffect("playSound_01.ogg", 1.0f, 0.0f, 0.3f);
	this->exitLayer(nullptr);

	CCCallFunc* reset = CCCallFunc::create(PLAY_LAYER, callfunc_selector(PlayLayer::fullReset));
	CCSequence* seq = CCSequence::create(CCDelayTime::create(0.5f), reset, nullptr);
	PLAY_LAYER->runAction(seq);
}

void EndLevelLayer::onEveryplay(CCObject*)
{
}

void EndLevelLayer::onMoreGames(CCObject*)
{
	if (GameManager::sharedState()->showInterstitialForced())
		return;

	if (!AdToolbox::hasCachedMoreApps())
		AdToolbox::cacheMoreApps();
	else
		AdToolbox::showMoreApps();
}

void EndLevelLayer::keyBackClicked()
{
	this->onMenu(nullptr);
}
