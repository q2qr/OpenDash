#include "EndLevelLayer.h"
#include "GameManager.h"
#include "GameSoundManager.h"
#include "GameStatsManager.h"
#include "GameToolbox.h"
#include "LevelEditorLayer.h"
#include "TextArea.h"
#include "CCCircleWave.h"
#include "AdToolbox.h"
#include "PlatformToolbox.h"
#include "EveryplayToolbox.h"
USING_NS_CC;

EndLevelLayer::EndLevelLayer()
{
	m_exiting = false;
	m_coinCollected = false;
	m_buttonMenu = nullptr;
	m_coinsToAnimate = nullptr;
}

EndLevelLayer::~EndLevelLayer()
{
	CC_SAFE_RELEASE(m_coinsToAnimate);
}

EndLevelLayer* EndLevelLayer::create()
{
	EndLevelLayer* pRet = new EndLevelLayer();
	pRet->setHideBackButton(true);
	if (pRet->init(" ", 230.0f)) {
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

void EndLevelLayer::customSetup()
{
	m_coinsToAnimate = nullptr;
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCSprite* title = CCSprite::createWithSpriteFrameName(
		PLAY_LAYER->getPracticeMode() ? "GJ_practiceComplete_001.png" : "GJ_levelComplete_001.png");
	title->setScale(0.8f);
	m_internalLayer->addChild(title, 15);
	title->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 70.0f));

	m_uiMenu->setVisible(false);
	m_endPosition = m_endPosition + ccp(0.0f, 5.0f);

	CCPoint attemptsPos = title->getPosition() + ccp(0.0f, -37.0f);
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
		TextArea* text = TextArea::create(" ", "bigFont.fnt", 1.0f, 620.0f, ccp(0.5f, 1.0f), 20.0f, false);
		m_internalLayer->addChild(text);
		text->setScale(0.55f);
		text->setLineSpace(34.0f);
		text->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 51.0f));
		if (PLAY_LAYER->getTestMode())
			text->setString("You cannot verify a level if it has a start pos.");
		else if (PLAY_LAYER->getPracticeMode() && !PLAY_LAYER->getLevel()->getIsVerified())
			text->setString("Complete the level in normal mode to verify it!");
		else if (!PLAY_LAYER->getLevel()->areCoinsVerified())
			text->setString(getCoinString().c_str());
		else if (PLAY_LAYER->getLevel()->getCoins() > 0)
			text->setString("Level and Coins Verified!");
		else
			text->setString("Level Verified!");
	}
	else if (PLAY_LAYER->getPracticeMode()) {
		TextArea* text = TextArea::create(" ", "bigFont.fnt", 1.0f, 620.0f, ccp(0.5f, 1.0f), 20.0f, false);
		m_internalLayer->addChild(text);
		text->setScale(0.55f);
		text->setLineSpace(34.0f);
		text->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 51.0f));
		text->setString("Well done... Now try to complete it without any checkpoints!");
	}
	else if (PLAY_LAYER->getLevel()->getCoins() <= 0) {
		CCLabelBMFont* endText = CCLabelBMFont::create(this->getEndText(), "bigFont.fnt");
		endText->limitLabelWidth(260.0f, 0.9f, 0.0f);
		m_internalLayer->addChild(endText, 3);
		endText->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 60.0f));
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

	if (GameManager::sharedState()->getRecordGameplay() && !PLAY_LAYER->getPracticeMode()
		&& !PLAY_LAYER->getTestMode() && EveryplayToolbox::isRecordingSupported()) {
		CCSprite* replaySpr = CCSprite::createWithSpriteFrameName("GJ_watchReplay_001.png");
		replaySpr->setRotation(-10.0f);
		CCMenuItemSpriteExtra* everyplayBtn = CCMenuItemSpriteExtra::create(replaySpr, nullptr, this, menu_selector(EndLevelLayer::onEveryplay));
		m_buttonMenu->addChild(everyplayBtn);
		CCPoint everyplayPos = ccp(winSize.width * 0.5f - 150.0f, winSize.height * 0.5f - 12.0f);
		everyplayPos = m_buttonMenu->convertToNodeSpace(m_internalLayer->convertToWorldSpace(everyplayPos));
		everyplayBtn->setPosition(everyplayPos);
		CCActionInterval* grow = CCEaseInOut::create(CCScaleTo::create(0.7f, 1.025f), 2.0f);
		CCActionInterval* shrink = CCEaseInOut::create(CCScaleTo::create(0.7f, 0.975f), 2.0f);
		replaySpr->runAction(CCRepeatForever::create(CCSequence::create(grow, shrink, nullptr)));
	}

	if (PLAY_LAYER->getLevel()->getLevelType() == GJLevelType::LocalLevel) {
		CCSprite* editSpr = CCSprite::createWithSpriteFrameName("GJ_editBtn_001.png");
		editSpr->setScale(menuSpr->getContentSize().width / editSpr->getContentSize().width);
		CCMenuItemSpriteExtra* editBtn = CCMenuItemSpriteExtra::create(editSpr, nullptr, this, menu_selector(EndLevelLayer::onEdit));
		m_buttonMenu->addChild(editBtn);
		CCPoint editPos = ccp(winSize.width * 0.5f, buttonY);
		editPos = m_buttonMenu->convertToNodeSpace(m_internalLayer->convertToWorldSpace(editPos));
		editBtn->setPosition(editPos);
	}

	GJGameLevel* level = PLAY_LAYER->getLevel();
	m_userCoins = level->getLevelType() != GJLevelType::MainLevel;
	m_coinsVerified = level->getCoinsVerified() != 0;
	int coins = level->getCoins();
	// 2.0: an editor level shows no coin slots (its text says which coins still need verifying)
	if (coins > 0 && !PLAY_LAYER->getPracticeMode() && level->getLevelType() != GJLevelType::LocalLevel) {
		m_coinsToAnimate = CCArray::create();
		m_coinsToAnimate->retain();

		CCPoint coinPos = ccp(winSize.width * 0.5f, winSize.height * 0.5f + 126.0f);
		coinPos = ccp(winSize.width * 0.5f, winSize.height * 0.5f - 64.0f);

		float coinSpacing = 13.0f;
		if (coins <= 4) {
			coinSpacing = 15.0f;
			if (coins != 4)
				coinSpacing = 20.0f;
		}

		CCArray* coinSlots = CCArray::create();
		for (int i = 1; i <= coins; i++) {
			CCSprite* slot = CCSprite::createWithSpriteFrameName(m_userCoins ? "secretCoin_2_b_01_001.png" : "secretCoin_b_01_001.png");
			m_internalLayer->addChild(slot, 8);
			coinSlots->addObject(slot);
			if (m_userCoins && !m_coinsVerified)
				slot->setColor(ccc3(255, 175, 75));
		}
		GameToolbox::alignItemsHorisontally(coinSlots, coinSpacing, coinPos);

		for (int i = 1; i <= coins; i++) {
			CCNode* slot = (CCNode*)coinSlots->objectAtIndex(i - 1);
			bool hasCoin;
			if (!m_userCoins)
				hasCoin = GameStatsManager::sharedState()->hasUniqueItem(level->getCoinKey(i));
			else if (m_coinsVerified)
				hasCoin = GameStatsManager::sharedState()->hasUserCoin(level->getCoinKey(i));
			else
				hasCoin = GameStatsManager::sharedState()->hasPendingUserCoin(level->getCoinKey(i));
			bool pickedUp = PLAY_LAYER->hasItem(i);
			if (hasCoin && !pickedUp) {
				CCSprite* coin = CCSprite::createWithSpriteFrameName(m_userCoins ? "secretCoinUI2_001.png" : "secretCoinUI_001.png");
				coin->setPosition(slot->getPosition());
				m_internalLayer->addChild(coin, 9);
				if (m_userCoins && !m_coinsVerified)
					coin->setColor(ccc3(255, 175, 75));
			}
			else if (pickedUp) {
				CCSprite* coin = CCSprite::createWithSpriteFrameName(m_userCoins ? "secretCoinUI2_001.png" : "secretCoinUI_001.png");
				coin->setPosition(slot->getPosition());
				m_coinsToAnimate->addObject(coin);
				m_coinCollected = true;
				if (m_userCoins && !m_coinsVerified)
					coin->setColor(ccc3(255, 175, 75));
			}
		}
	}

	PlatformToolbox::tryShowRateDialog("Geometry Dash");

	if (PlatformToolbox::isControllerConnected()) {
		CCSprite* startIcon = CCSprite::createWithSpriteFrameName("controllerBtn_Start_001.png");
		m_internalLayer->addChild(startIcon, 10);
		CCPoint iconPos = m_internalLayer->convertToNodeSpace(replayBtn->getParent()->convertToWorldSpace(replayBtn->getPosition()));
		startIcon->setPosition(iconPos + ccp(0.0f, -25.0f));

		CCSprite* bIcon = CCSprite::createWithSpriteFrameName("controllerBtn_B_001.png");
		m_internalLayer->addChild(bIcon, 10);
		iconPos = m_internalLayer->convertToNodeSpace(menuBtn->getParent()->convertToWorldSpace(menuBtn->getPosition()));
		bIcon->setPosition(iconPos + ccp(0.0f, -25.0f));
		bIcon->setScale(0.8f);
	}
}

char const* EndLevelLayer::getEndText()
{
	switch (rand() % 18) {
	case 2: return "Good Job!";
	case 3: return "Well Done!";
	case 4: return "Impressive!";
	case 5: return "Amazing!";
	case 6: return "Incredible!";
	case 7: return "Skillful!";
	case 8: return "Brilliant!";
	case 9: return "You are... The One!";
	case 10: return "How is this possible!?";
	case 11: return "You beat me...";
	case 12: return "Challenge Breaker!";
	case 13: return "I am speechless...";
	case 14: return "Reflex Master!";
	case 15: return "Not bad!";
	case 16: return "Warp Speed!";
	case 17: return "Y u do dis?";
	default: return "Awesome!";
	}
}

// lists the coins of an editor level that still need collecting to verify it
std::string EndLevelLayer::getCoinString()
{
	std::string coinText = "<cy>all</c> coins";
	GJGameLevel* level = PLAY_LAYER->getLevel();
	bool coin1 = level->getCoin1Verified() != 0;
	bool coin2 = level->getCoin2Verified() != 0;
	bool coin3 = level->getCoin3Verified() != 0;
	if (level->getCoins() > 1 && (coin1 || coin2 || coin3)) {
		coinText = "coin ";
		bool first = true;
		if (!coin1) {
			coinText += "<cy>1</c>";
			first = false;
		}
		if (!coin2) {
			if (!first)
				coinText += ", ";
			coinText += "<cy>2</c>";
			first = false;
		}
		if (!coin3 && level->getCoins() > 2) {
			if (!first)
				coinText += ", ";
			coinText += "<cy>3</c>";
		}
	}
	return CCString::createWithFormat("You need to <cg>collect</c> %s to verify the level!", coinText.c_str())->getCString();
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
		this->playCoinEffect(PLAY_LAYER->getDidAwardStars() ? 1.2f : 0.8f);
	}
	else {
		m_internalLayer->setPosition(m_endPosition);
		this->setOpacity(100);
		this->enterAnimFinished();
		this->playStarEffect(0.0f);
		this->playCoinEffect(0.0f);
	}
}

void EndLevelLayer::enterAnimFinished()
{
	if (GameManager::sharedState()->getRecordGameplay() && !PLAY_LAYER->getPracticeMode()
		&& !PLAY_LAYER->getTestMode())
		EveryplayToolbox::stopRecording();
}

void EndLevelLayer::tryShowBanner(float dt)
{
	if (EveryplayToolbox::isRecording())
		return;
	AdToolbox::enableBanner();
	this->unschedule(schedule_selector(EndLevelLayer::tryShowBanner));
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
	// the binary calls the virtual CCObject::setObjType with the raw value 4 on this label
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

void EndLevelLayer::playCoinEffect(float delay)
{
	if (!m_coinsToAnimate)
		return;

	for (int i = 0; i < m_coinsToAnimate->count(); i++) {
		CCSize winSize = CCDirector::sharedDirector()->getWinSize();
		CCSprite* coin = (CCSprite*)m_coinsToAnimate->objectAtIndex(i);
		m_internalLayer->addChild(coin, 10);
		coin->setScale(3.0f);
		coin->setOpacity(0);

		CCCallFuncO* finished = CCCallFuncO::create(this, callfuncO_selector(EndLevelLayer::coinEnterFinishedO), coin);
		float coinDelay = i * 0.4f + delay;
		CCEaseBounceOut* scale = CCEaseBounceOut::create(CCScaleTo::create(0.4f, 1.0f));
		CCSpawn* enter = CCSpawn::create(scale, CCFadeIn::create(0.1f), nullptr);
		coin->runAction(CCSequence::create(CCDelayTime::create(coinDelay), enter, nullptr));
		coin->runAction(CCSequence::create(CCDelayTime::create(coinDelay + 0.1f), finished, nullptr));
		(void)winSize;
	}
}

void EndLevelLayer::coinEnterFinished(CCPoint pos)
{
	CCPoint effectPos = pos + ccp(0.0f, 0.0f);

	CCParticleSystemQuad* particles = CCParticleSystemQuad::create("starEffect.plist");
	if (m_userCoins) {
		// user coins: silver when verified, bronze when not
		GLubyte g = m_coinsVerified ? 255 : 175;
		GLubyte b = m_coinsVerified ? 255 : 75;
		ccColor4F start = { 1.0f, g / 255.0f, b / 255.0f, particles->getStartColor().a };
		particles->setStartColor(start);
		ccColor4F end = { 1.0f, g / 255.0f, b / 255.0f, 0.0f };
		particles->setEndColor(end);
	}
	particles->setAutoRemoveOnFinish(true);
	m_internalLayer->addChild(particles, 9);
	particles->setPosition(effectPos);

	GameSoundManager::sharedManager()->playEffect("highscoreGet02.ogg", 1.0f, 0.0f, 1.0f);

	CCCircleWave* wave = CCCircleWave::create(10.0f, 90.0f, 0.4f, false);
	if (!m_userCoins)
		wave->setColor(ccc3(255, 255, 0));
	else if (m_coinsVerified)
		wave->setColor(ccc3(255, 255, 255));
	else
		wave->setColor(ccc3(255, 175, 75));
	wave->setPosition(effectPos);
	m_internalLayer->addChild(wave, 9);
}

void EndLevelLayer::coinEnterFinishedO(CCObject* coin)
{
	this->coinEnterFinished(((CCNode*)coin)->getPosition());
}

void EndLevelLayer::onMenu(CCObject* sender)
{
	if (m_exiting)
		return;
	m_exiting = true;

	if (PLAY_LAYER->getDidAwardStars() || m_coinCollected)
		GameManager::sharedState()->doQuickSave();

	PLAY_LAYER->onQuit();
	this->exitLayer(nullptr);
	GameSoundManager::sharedManager()->playEffect("quitSound_01.ogg", 1.0f, 0.0f, 0.7f);
}

void EndLevelLayer::onReplay(CCObject* sender)
{
	if (!GameManager::sharedState()->getGameVariable("0024"))
		PlatformToolbox::hideCursor();
	GameSoundManager::sharedManager()->stopBackgroundMusic();
	GameSoundManager::sharedManager()->playEffect("playSound_01.ogg", 1.0f, 0.0f, 0.3f);
	this->exitLayer(nullptr);

	CCCallFunc* reset = CCCallFunc::create(PLAY_LAYER, callfunc_selector(PlayLayer::fullReset));
	CCSequence* seq = CCSequence::create(CCDelayTime::create(0.5f), reset, nullptr);
	PLAY_LAYER->runAction(seq);
}

void EndLevelLayer::onEdit(CCObject* sender)
{
	if (m_exiting)
		return;
	m_exiting = true;

	PLAY_LAYER->stopAllActions();
	PLAY_LAYER->unscheduleAllSelectors();
	GameSoundManager::sharedManager()->stopBackgroundMusic();
	PLAY_LAYER->removeAllObjects();

	// 1.8: the scene change waits a frame, in goEdit
	CCCallFunc* edit = CCCallFunc::create(this, callfunc_selector(EndLevelLayer::goEdit));
	runAction(CCSequence::create(CCDelayTime::create(0.0f), edit, nullptr));
}

void EndLevelLayer::goEdit()
{
	this->exitLayer(nullptr);
	CCDirector::sharedDirector()->replaceScene(
		CCTransitionFade::create(0.5f, LevelEditorLayer::scene(PLAY_LAYER->getLevel())));
}

void EndLevelLayer::onEveryplay(CCObject* sender)
{
	EveryplayToolbox::stopRecording();
	EveryplayToolbox::playLastRecording();
}

void EndLevelLayer::keyBackClicked()
{
	this->onMenu(nullptr);
}

// 0x2a87e0
void EndLevelLayer::keyDown(enumKeyCodes key)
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

// 0x2a7fa0: empty
void EndLevelLayer::keyUp(enumKeyCodes key)
{
}
