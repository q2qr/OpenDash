#include "LevelPage.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "GameManager.h"
#include "GameStatsManager.h"
#include "GameSoundManager.h"
#include "LocalLevelManager.h"
#include "PlatformToolbox.h"
#include "GameObject.h"
#include "CCCircleWave.h"
#include "FLAlertLayer.h"
#include "PlayLayer.h"
USING_NS_CC;
USING_NS_CC_EXT;

bool s_didClick = false;

// inlined into create in the binary
LevelPage::LevelPage()
{
	m_isBusy = false;
	m_level = nullptr;
	m_levelMenu = nullptr;
	m_secretCoin = nullptr;
}

LevelPage::~LevelPage()
{
	CC_SAFE_RELEASE(m_level);
	CC_SAFE_RELEASE(m_tempObjects);
	CC_SAFE_RELEASE(m_dynamicObjects);
	CC_SAFE_RELEASE(m_coins);
	CC_SAFE_RELEASE(m_levelObjects);
}

LevelPage* LevelPage::create(GJGameLevel* level)
{
	LevelPage* pRet = new LevelPage();
	if (pRet && pRet->init(level)) {
		pRet->autorelease();
		return pRet;
	}

	CC_SAFE_DELETE(pRet);
	return nullptr;
}

// 1.93: the level argument is unused, updateDynamicPage fills the page in
bool LevelPage::init(GJGameLevel* level)
{
	if (!CCLayer::init())
		return false;

	setTouchEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	m_displaySize = CCSize(340.0f, 95.0f);

	m_dynamicObjects = CCArray::create();
	m_dynamicObjects->retain();
	m_levelObjects = CCArray::create();
	m_levelObjects->retain();

	m_levelMenu = CCMenu::create();
	this->addChild(m_levelMenu, -1);
	m_levelMenu->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 60.0f));

	m_levelDisplay = CCScale9Sprite::create("square02_001.png", CCRect(0.0f, 0.0f, 80.0f, 80.0f));
	m_levelDisplay->setOpacity(125);
	m_levelDisplay->setContentSize(m_displaySize);
	m_levelDisplay->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 50.0f));

	CCSprite* buttonSpr = CCSprite::create();
	buttonSpr->addChild(m_levelDisplay);
	buttonSpr->setContentSize(m_levelDisplay->getContentSize());
	m_levelDisplay->setPosition(ccp(m_levelDisplay->getContentSize().width * 0.5f, m_levelDisplay->getContentSize().height * 0.5f));

	CCMenuItemSpriteExtra* playExtra = CCMenuItemSpriteExtra::create(buttonSpr, nullptr, this, menu_selector(LevelPage::onPlay));
	playExtra->setScaleVar(1.1f);
	m_levelMenu->addChild(playExtra);
	m_dynamicObjects->addObject(m_levelMenu);

	// normal mode bar
	CCSprite* normalBar = CCSprite::create("GJ_progressBar_001.png");
	normalBar->setColor(ccc3(0, 0, 0));
	normalBar->setOpacity(125);
	normalBar->setScale(1.0f);
	this->addChild(normalBar, 3);
	normalBar->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 30.0f));
	m_dynamicObjects->addObject(normalBar);

	m_normalProgressBar = CCSprite::create("GJ_progressBar_001.png");
	m_normalProgressBar->setScaleX(0.992f);
	m_normalProgressBar->setScaleY(0.86f);
	m_normalProgressBar->setColor(ccc3(0, 255, 0));
	m_progressWidth = m_normalProgressBar->getTextureRect().size.width;
	float fillOffset = m_progressWidth - m_progressWidth * 0.992f;
	normalBar->addChild(m_normalProgressBar, 1);
	m_normalProgressBar->setAnchorPoint(ccp(0.0f, 0.5f));
	m_normalProgressBar->setPosition(ccp(fillOffset * 0.5f, normalBar->getContentSize().height * 0.5f));

	// practice mode bar
	CCSprite* practiceBar = CCSprite::create("GJ_progressBar_001.png");
	practiceBar->setColor(ccc3(0, 0, 0));
	practiceBar->setOpacity(125);
	practiceBar->setScale(1.0f);
	this->addChild(practiceBar, 3);
	practiceBar->setPosition(normalBar->getPosition() + ccp(0.0f, -50.0f));
	m_dynamicObjects->addObject(practiceBar);

	m_practiceProgressBar = CCSprite::create("GJ_progressBar_001.png");
	m_practiceProgressBar->setScaleX(0.992f);
	m_practiceProgressBar->setScaleY(0.86f);
	m_practiceProgressBar->setColor(ccc3(0, 255, 255));
	practiceBar->addChild(m_practiceProgressBar, 1);
	m_practiceProgressBar->setAnchorPoint(ccp(0.0f, 0.5f));
	m_practiceProgressBar->setPosition(m_normalProgressBar->getPosition());

	m_normalProgressLabel = CCLabelBMFont::create(" ", "bigFont.fnt");
	this->addChild(m_normalProgressLabel, 4);
	m_normalProgressLabel->setPosition(normalBar->getPosition());
	m_normalProgressLabel->setScale(0.5f);
	m_dynamicObjects->addObject(m_normalProgressLabel);

	m_practiceProgressLabel = CCLabelBMFont::create(" ", "bigFont.fnt");
	this->addChild(m_practiceProgressLabel, 4);
	m_practiceProgressLabel->setPosition(practiceBar->getPosition());
	m_practiceProgressLabel->setScale(0.5f);
	m_dynamicObjects->addObject(m_practiceProgressLabel);

	CCLabelBMFont* normalLabel = CCLabelBMFont::create("Normal Mode", "bigFont.fnt");
	this->addChild(normalLabel, 4);
	normalLabel->setPosition(normalBar->getPosition() + ccp(0.0f, 20.0f));
	normalLabel->setScale(0.5f);
	m_dynamicObjects->addObject(normalLabel);

	CCLabelBMFont* practiceLabel = CCLabelBMFont::create("Practice Mode", "bigFont.fnt");
	this->addChild(practiceLabel, 4);
	practiceLabel->setPosition(practiceBar->getPosition() + ccp(0.0f, 20.0f));
	practiceLabel->setScale(0.5f);
	m_dynamicObjects->addObject(practiceLabel);

	m_nameLabel = CCLabelBMFont::create(" ", "bigFont.fnt");
	m_nameLabel->setAnchorPoint(ccp(0.0f, 0.5f));
	m_levelDisplay->addChild(m_nameLabel);
	m_levelObjects->addObject(m_nameLabel);

	m_difficultySprite = CCSprite::createWithSpriteFrameName("diffIcon_01_btn_001.png");
	m_levelDisplay->addChild(m_difficultySprite);
	m_difficultySprite->setScale(1.1f);
	m_levelObjects->addObject(m_difficultySprite);

	m_starsIcon = CCSprite::createWithSpriteFrameName("GJ_starsIcon_001.png");
	m_levelDisplay->addChild(m_starsIcon);
	m_starsIcon->setScale(0.7f);
	m_starsIcon->setPosition(ccp(m_displaySize.width - 15.0f, m_displaySize.height - 13.0f));
	m_levelObjects->addObject(m_starsIcon);

	m_starsLabel = CCLabelBMFont::create(" ", "bigFont.fnt");
	m_levelDisplay->addChild(m_starsLabel);
	m_starsLabel->setAnchorPoint(ccp(1.0f, 0.5f));
	m_starsLabel->setPosition(m_starsIcon->getPosition() + ccp(-12.0f, 0.5f));
	m_starsLabel->setScale(0.5f);
	m_levelObjects->addObject(m_starsLabel);

	m_coins = CCArray::create();
	m_coins->retain();
	CCPoint coinPos = ccp(m_displaySize.width - 16.0f, 16.0f);
	for (int i = 2; i >= 0; i--) {
		CCSprite* coin = CCSprite::createWithSpriteFrameName("GJ_coinsIcon_001.png");
		m_levelDisplay->addChild(coin);
		coin->setScale(1.0f);
		coin->setPosition(coinPos + ccp((float)i * -26.0f, 0.0f));
		m_coins->addObject(coin);
		m_levelObjects->addObject(coin);
	}

	m_tempObjects = CCArray::create();
	m_tempObjects->retain();

	if (PlatformToolbox::isControllerConnected()) {
		CCSprite* startSpr = CCSprite::createWithSpriteFrameName("controllerBtn_Start_001.png");
		buttonSpr->addChild(startSpr, 10);
		startSpr->setPosition(m_levelDisplay->getPosition() + ccp(0.0f, -35.0f));
		m_levelObjects->addObject(startSpr);
	}

	return true;
}

void LevelPage::updateDynamicPage(GJGameLevel* level)
{
	if (m_isBusy)
		return;

	if (m_level) {
		if (level->getLevelID() == m_level->getLevelID())
			return;
		CC_SAFE_RELEASE(m_level);
		m_level = nullptr;
	}

	for (unsigned int i = 0; i < m_tempObjects->count(); i++)
		((CCNode*)m_tempObjects->objectAtIndex(i))->removeFromParent();
	m_tempObjects->removeAllObjects();

	m_level = level;
	level->retain();

	if (m_level->getLevelID() == -1) {
		CCSize winSize = CCDirector::sharedDirector()->getWinSize();
		for (unsigned int i = 0; i < m_dynamicObjects->count(); i++)
			((CCNode*)m_dynamicObjects->objectAtIndex(i))->setVisible(false);

		CCLabelBMFont* soonLabel = CCLabelBMFont::create("Coming Soon!", "bigFont.fnt");
		this->addChild(soonLabel);
		soonLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 50.0f));
		m_tempObjects->addObject(soonLabel);
	}
	else {
		for (unsigned int i = 0; i < m_dynamicObjects->count(); i++)
			((CCNode*)m_dynamicObjects->objectAtIndex(i))->setVisible(true);
		for (unsigned int i = 0; i < m_levelObjects->count(); i++)
			((CCNode*)m_levelObjects->objectAtIndex(i))->setVisible(true);

		m_normalProgressBar->setTextureRect(CCRect(0.0f, 0.0f,
			MIN(m_progressWidth, m_level->getNormalPercent() / 100.0f * m_progressWidth),
			m_normalProgressBar->getTextureRect().size.height));
		m_practiceProgressBar->setTextureRect(CCRect(0.0f, 0.0f,
			MIN(m_progressWidth, m_level->getPracticePercent() / 100.0f * m_progressWidth),
			m_practiceProgressBar->getTextureRect().size.height));

		m_normalProgressLabel->setString(CCString::createWithFormat("%i%%", m_level->getNormalPercent())->getCString());
		m_practiceProgressLabel->setString(CCString::createWithFormat("%i%%", m_level->getPracticePercent())->getCString());

		int userCoins = GameStatsManager::sharedState()->getStat("8");
		int reqCoins = m_level->getRequiredCoins();

		m_nameLabel->setScale(1.0f);
		m_nameLabel->setString(m_level->getLevelName().c_str());
		if (m_nameLabel->getContentSize().width > 250.0f)
			m_nameLabel->setScale(250.0f / m_nameLabel->getContentSize().width);
		m_nameLabel->setScale(MIN(m_nameLabel->getScale(), 1.0f));

		int diff = m_level->getDifficulty();
		if (diff <= 0)
			diff = 1;
		else if (diff > 6)
			diff = 6;
		m_difficultySprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(
			CCString::createWithFormat("diffIcon_%02d_btn_001.png", diff)->getCString()));

		float diffWidth = m_difficultySprite->getTextureRect().size.width * m_difficultySprite->getScale();
		float nameWidth = m_nameLabel->getContentSize().width * m_nameLabel->getScale();
		float halfDiff = diffWidth * 0.5f;
		m_difficultySprite->setPosition(ccp(m_displaySize.width * 0.5f - (nameWidth + 5.0f + halfDiff + 30.0f) * 0.5f + halfDiff, m_displaySize.height * 0.5f + 3.0f));
		m_nameLabel->setPosition(ccp(m_difficultySprite->getPosition().x + 30.0f, m_displaySize.height * 0.5f + 3.0f));

		m_starsLabel->setString(CCString::createWithFormat("%i", m_level->getStars())->getCString());
		if (GameStatsManager::sharedState()->hasCompletedStarLevel(m_level))
			m_starsLabel->setColor(ccc3(255, 255, 50));
		else
			m_starsLabel->setColor(ccc3(255, 255, 255));

		for (int i = 0; i < 3; i++) {
			bool hasCoin = GameStatsManager::sharedState()->hasUniqueItem(m_level->getCoinKey(i + 1));
			CCSprite* coin = (CCSprite*)m_coins->objectAtIndex(i);
			if (hasCoin) {
				coin->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("GJ_coinsIcon_001.png"));
				coin->setColor(ccc3(255, 255, 255));
			}
			else {
				coin->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("GJ_coinsIcon_gray_001.png"));
				coin->setColor(ccc3(225, 225, 225));
			}
		}

		if (userCoins < reqCoins) {
			for (unsigned int i = 0; i < m_levelObjects->count(); i++)
				((CCNode*)m_levelObjects->objectAtIndex(i))->setVisible(false);

			CCSprite* lockSpr = CCSprite::createWithSpriteFrameName("GJLargeLock_001.png");
			m_levelDisplay->addChild(lockSpr);
			lockSpr->setPosition(ccp(m_displaySize.width * 0.5f, m_displaySize.height * 0.5f));

			CCSprite* coinIcon = CCSprite::createWithSpriteFrameName("GJ_coinsIcon_001.png");
			m_levelDisplay->addChild(coinIcon);
			coinIcon->setScale(1.0f);
			coinIcon->setPosition(ccp(m_displaySize.width - 15.0f, 15.0f));

			CCLabelBMFont* coinLabel = CCLabelBMFont::create(CCString::createWithFormat("%i/%i", userCoins, reqCoins)->getCString(), "bigFont.fnt");
			m_levelDisplay->addChild(coinLabel);
			coinLabel->setAnchorPoint(ccp(1.0f, 0.5f));
			coinLabel->setPosition(coinIcon->getPosition() + ccp(-15.0f, 0.5f));
			coinLabel->setScale(0.7f);

			m_tempObjects->addObject(lockSpr);
			m_tempObjects->addObject(coinIcon);
			m_tempObjects->addObject(coinLabel);
		}
	}

	if (m_secretCoin)
		m_secretCoin->setVisible(m_level->getLevelID() == -1);

	m_isBusy = false;
}

void LevelPage::addSecretCoin()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_secretCoin = GameObject::createWithFrame("secretCoin_01_001.png");
	this->addChild(m_secretCoin, 1);
	m_secretCoin->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	CCArray* frames = CCArray::create();
	const char* name = "secretCoin";
	frames->addObject(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(CCString::createWithFormat("%s_01_001.png", name)->getCString()));
	frames->addObject(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(CCString::createWithFormat("%s_02_001.png", name)->getCString()));
	frames->addObject(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(CCString::createWithFormat("%s_03_001.png", name)->getCString()));
	frames->addObject(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(CCString::createWithFormat("%s_04_001.png", name)->getCString()));
	m_secretCoin->runAction(CCRepeatForever::create(CCAnimate::create(CCAnimation::createWithSpriteFrames(frames, 0.115f))));
}

void LevelPage::playCoinEffect()
{
	m_secretCoin->setVisible(false);

	CCParticleSystemQuad* particles = CCParticleSystemQuad::create("coinPickupEffect.plist");
	particles->setAutoRemoveOnFinish(true);
	this->addChild(particles, 1);
	particles->setPosition(m_secretCoin->getPosition());

	CCCircleWave* wave = CCCircleWave::create(25.0f, 5.0f, 0.3f, false, false);
	wave->setColor(ccc3(255, 200, 0));
	wave->setPosition(m_secretCoin->getPosition());
	this->addChild(wave, 0);

	CCCircleWave* outline = CCCircleWave::create(5.0f, 60.0f, 0.3f, false);
	outline->setColor(ccc3(255, 255, 0));
	outline->setPosition(m_secretCoin->getPosition());
	this->addChild(outline, 0);
	outline->setCircleMode(CircleMode::Outline);
	outline->setLineWidth(4);

	CCSprite* coin = CCSprite::createWithSpriteFrameName("secretCoin_01_001.png");
	this->addChild(coin, 2);
	coin->setPosition(m_secretCoin->getPosition());

	CCArray* frames = CCArray::create();
	const char* name = "secretCoin";
	frames->addObject(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(CCString::createWithFormat("%s_01_001.png", name)->getCString()));
	frames->addObject(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(CCString::createWithFormat("%s_02_001.png", name)->getCString()));
	frames->addObject(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(CCString::createWithFormat("%s_03_001.png", name)->getCString()));
	frames->addObject(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(CCString::createWithFormat("%s_04_001.png", name)->getCString()));
	coin->runAction(CCRepeatForever::create(CCAnimate::create(CCAnimation::createWithSpriteFrames(frames, 0.05f))));

	CCPoint startPos = m_secretCoin->getPosition();
	CCPoint endPos = ccp(m_secretCoin->getPosition().x + CCRANDOM_MINUS1_1() * 50.0f, startPos.y - 60.0f);

	ccBezierConfig bezier;
	bezier.controlPoint_1 = ccp(startPos.x, startPos.y + 90.0f);
	bezier.controlPoint_2 = ccp(endPos.x, startPos.y + 180.0f);
	bezier.endPosition = ccp(endPos.x, endPos.y - 20.0f);

	coin->runAction(CCSequence::create(CCBezierTo::create(0.75f, bezier), CCCallFunc::create(coin, callfunc_selector(CCNode::removeMeAndCleanup)), NULL));
	coin->runAction(CCSequence::create(CCDelayTime::create(0.5f), CCFadeOut::create(0.3f), NULL));
}

void LevelPage::registerWithTouchDispatcher()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, 0, true);
}

bool LevelPage::ccTouchBegan(CCTouch* pTouch, CCEvent* pEvent)
{
	if (!m_level || !m_secretCoin || m_level->getLevelID() != -1)
		return false;

	CCPoint pos = pTouch->getLocation();
	pos = this->convertToNodeSpace(pos);
	if (ccpDistance(m_secretCoin->getPosition(), pos) <= 30.0f) {
		setTouchEnabled(false);
		playCoinEffect();
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.secret04", 100, false);
		GameStatsManager::sharedState()->storeUniqueItem("secret04");
		GameStatsManager::sharedState()->incrementStat("8");
	}
	return true;
}

void LevelPage::ccTouchMoved(CCTouch* pTouch, CCEvent* pEvent)
{
}

void LevelPage::ccTouchEnded(CCTouch* pTouch, CCEvent* pEvent)
{
}

void LevelPage::ccTouchCancelled(CCTouch* pTouch, CCEvent* pEvent)
{
	ccTouchEnded(pTouch, pEvent);
}

void LevelPage::onInfo(cocos2d::CCObject* sender)
{
	if (!m_level)
		return;

	if (m_level->getLevelID() == -1) {
		FLAlertLayer::create(nullptr, "It's a secret...",
			"You're after my <cy>hidden treasure</c>, aren't you?\nHa! You will never find it!\nJust don't scroll to far, <cr>here be dragons</c>...",
			"OK", nullptr, 360.0f)->show();
		return;
	}

	CCString* text = CCString::createWithFormat(
		"<cy>%s</c>\n"
		"<cg>Total Attempts</c>: %i\n"
		"<cl>Total Jumps</c>: %i\n"
		"<cp>Normal</c>: %i%%\n"
		"<co>Practice</c>: %i%%",
		m_level->getLevelName().c_str(),
		m_level->getAttempts(),
		m_level->getJumps(),
		m_level->getNormalPercent(),
		m_level->getPracticePercent());

	FLAlertLayer::create(nullptr, "Level Stats", text->getCString(), "OK", nullptr, 300.0f)->show();
}

void LevelPage::onPlay(cocos2d::CCObject* sender)
{
	if (m_level->getLevelID() == -1)
		return;

	int userCoins = GameStatsManager::sharedState()->getStat("8");
	if (userCoins < m_level->getRequiredCoins()) {
		CCString* text = CCString::createWithFormat(
			"Collect %i more <cy>Secret Coins</c> to unlock this <cl>level</c>!",
			m_level->getRequiredCoins() - userCoins);
		FLAlertLayer::create(nullptr, "Locked", text->getCString(), "OK", nullptr, 300.0f)->show();
		return;
	}

	if (m_isBusy)
		return;
	m_isBusy = true;
	s_didClick = true;

	GameSoundManager::sharedManager()->stopBackgroundMusic();
	GameSoundManager::sharedManager()->playEffect("playSound_01.ogg", 1.0f, 0.0f, 0.3f);
	runAction(CCSequence::create(CCDelayTime::create(0.0f), CCCallFunc::create(this, callfunc_selector(LevelPage::playStep2)), NULL));
}

void LevelPage::playStep2()
{
	GameSoundManager::sharedManager()->playBackgroundMusic(m_level->getAudioFileName(), false, true);
	runAction(CCSequence::create(CCDelayTime::create(0.0f), CCCallFunc::create(this, callfunc_selector(LevelPage::playStep3)), NULL));
}

void LevelPage::playStep3()
{
	GameManager::sharedState()->setLastScene(LastGameScene::LevelSelect);
	m_level->setLevelString(LocalLevelManager::sharedState()->getMainLevelString(m_level->getLevelID()));
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, PlayLayer::scene(m_level)));
}
