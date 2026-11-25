#include "LevelPage.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "cocos-ext.h"
#include "GameManager.h"
#include "GameStatsManager.h"
#include "GameLevelManager.h"
#include "GameSoundManager.h"
#include "FLAlertLayer.h"
#include "PlayLayer.h"
#include "SimpleAudioEngine.h"
using namespace CocosDenshion;
USING_NS_CC;
USING_NS_CC_EXT;

LevelPage::LevelPage()
{
	m_isBusy = false;
	m_level = nullptr;
	m_levelMenu = nullptr;
}

LevelPage::~LevelPage()
{
	CC_SAFE_RELEASE(m_level);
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

bool LevelPage::init(GJGameLevel* level)
{
	if (!CCLayer::init())
		return false;

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_level = level;
	m_level->retain();

	m_levelMenu = CCMenu::create();
	this->addChild(m_levelMenu, -1);
	m_levelMenu->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 60.0f));

	CCScale9Sprite* button = CCScale9Sprite::create("square02_001.png", CCRect(0.0f, 0.0f, 80.0f, 80.0f));
	button->setOpacity(125);
	button->setContentSize(CCSize(340.0f, 95.0f));
	button->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 50.0f));

	CCSprite* buttonSpr = CCSprite::create();
	buttonSpr->addChild(button);
	buttonSpr->setContentSize(button->getContentSize());
	button->setPosition(ccp(button->getContentSize().width * 0.5f, button->getContentSize().height * 0.5f));

	CCMenuItemSpriteExtra* playExtra = CCMenuItemSpriteExtra::create(buttonSpr, nullptr, this, menu_selector(LevelPage::onPlay));
	playExtra->setScaleVar(1.1f);
	m_levelMenu->addChild(playExtra);

	float barOffset = 30.0f;

	{
		CCLabelBMFont* nameLabel = CCLabelBMFont::create(m_level->getLevelName().c_str(), "bigFont.fnt");
		nameLabel->setAnchorPoint(ccp(0.0f, 0.5f));
		button->addChild(nameLabel);
		nameLabel->setPosition(ccp(170.0f, 47.5f));

		if (nameLabel->getContentSize().width > 250.0f)
			nameLabel->setScale(250.0f / nameLabel->getContentSize().width);
		nameLabel->setScale(MIN(nameLabel->getScale(), 1.0f));

		int diff = m_level->getDifficulty() > 0 && m_level->getDifficulty() > 5 ? 5 : m_level->getDifficulty();
		if (diff <= 0)
			diff = 1;

		CCSprite* diffSpr = CCSprite::createWithSpriteFrameName(CCString::createWithFormat("diffIcon_%02d_btn_001.png", diff)->getCString());
		diffSpr->setPosition(ccp(33.0f, 47.5f));
		button->addChild(diffSpr);
		diffSpr->setScale(1.1f);

		float diffWidth = diffSpr->getTextureRect().size.width * diffSpr->getScale();
		float nameWidth = nameLabel->getContentSize().width * nameLabel->getScale();
		float halfDiff = diffWidth * 0.5f;
		diffSpr->setPosition(ccp(170.0f - (nameWidth + 5.0f + halfDiff + 30.0f) * 0.5f + halfDiff, 47.5f));
		nameLabel->setPosition(ccp(diffSpr->getPosition().x + 30.0f, 47.5f));

		if (m_level->getStars() > 0) {
			int stars = m_level->getStars();

			CCSprite* starIcon = CCSprite::createWithSpriteFrameName("GJ_starsIcon_001.png");
			button->addChild(starIcon);
			starIcon->setScale(0.7f);
			starIcon->setPosition(ccp(325.0f, 82.0f));

			CCLabelBMFont* starLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", stars)->getCString(), "bigFont.fnt");
			button->addChild(starLabel);
			starLabel->setAnchorPoint(ccp(1.0f, 0.5f));
			starLabel->setPosition(starIcon->getPosition() + ccp(-12.0f, 0.5f));
			starLabel->setScale(0.5f);

			if (GameStatsManager::sharedState()->hasCompletedStarLevel(m_level))
				starLabel->setColor(ccc3(255, 255, 50));
		}
	}
	// normal mode bar
	CCSprite* normalBar = CCSprite::create("GJ_progressBar_001.png");
	normalBar->setColor(ccc3(0, 0, 0));
	normalBar->setOpacity(125);
	normalBar->setScale(1.0f);
	this->addChild(normalBar, 3);
	normalBar->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - barOffset));

	CCSprite* normalFill = CCSprite::create("GJ_progressBar_001.png");
	normalFill->setScaleX(0.992f);
	normalFill->setScaleY(0.86f);
	normalFill->setColor(ccc3(0, 255, 0));
	float fillWidth = normalFill->getTextureRect().size.width;
	float fillOffset = fillWidth - fillWidth * 0.992f;
	normalBar->addChild(normalFill, 1);
	normalFill->setAnchorPoint(ccp(0.0f, 0.5f));
	normalFill->setPosition(ccp(fillOffset * 0.5f, normalBar->getContentSize().height * 0.5f));

	float normalWidth = normalFill->getTextureRect().size.width;
	normalFill->setTextureRect(CCRect(0.0f, 0.0f,
		MIN(normalWidth, level->getNormalPercent() / 100.0f * normalWidth),
		normalFill->getTextureRect().size.height));

	// practice mode bar
	CCSprite* practiceBar = CCSprite::create("GJ_progressBar_001.png");
	practiceBar->setColor(ccc3(0, 0, 0));
	practiceBar->setOpacity(125);
	practiceBar->setScale(1.0f);
	this->addChild(practiceBar, 3);
	practiceBar->setPosition(normalBar->getPosition() + ccp(0.0f, -50.0f));

	CCSprite* practiceFill = CCSprite::create("GJ_progressBar_001.png");
	practiceFill->setScaleX(0.992f);
	practiceFill->setScaleY(0.86f);
	practiceFill->setColor(ccc3(0, 255, 255));
	practiceBar->addChild(practiceFill, 1);
	practiceFill->setAnchorPoint(ccp(0.0f, 0.5f));
	practiceFill->setPosition(normalFill->getPosition());

	float practiceWidth = practiceFill->getTextureRect().size.width;
	practiceFill->setTextureRect(CCRect(0.0f, 0.0f,
		MIN(practiceWidth, level->getPracticePercent() / 100.0f * practiceWidth),
		practiceFill->getTextureRect().size.height));

	CCLabelBMFont* normalPct = CCLabelBMFont::create(CCString::createWithFormat("%i%%", level->getNormalPercent())->getCString(), "bigFont.fnt");
	this->addChild(normalPct, 4);
	normalPct->setPosition(normalBar->getPosition());
	normalPct->setScale(0.5f);

	CCLabelBMFont* practicePct = CCLabelBMFont::create(CCString::createWithFormat("%i%%", level->getPracticePercent())->getCString(), "bigFont.fnt");
	this->addChild(practicePct, 4);
	practicePct->setPosition(practiceBar->getPosition());
	practicePct->setScale(0.5f);

	CCLabelBMFont* normalLabel = CCLabelBMFont::create("Normal Mode", "bigFont.fnt");
	this->addChild(normalLabel, 4);
	normalLabel->setPosition(ccp(0.0f, 20.0f) + normalBar->getPosition());
	normalLabel->setScale(0.5f);

	CCLabelBMFont* practiceLabel = CCLabelBMFont::create("Practice Mode", "bigFont.fnt");
	this->addChild(practiceLabel, 4);
	practiceLabel->setPosition(ccp(0.0f, 20.0f) + practiceBar->getPosition());
	practiceLabel->setScale(0.5f);

	m_isBusy = false;

	return true;
}

void LevelPage::onPlay(cocos2d::CCObject* sender)
{
	if (m_isBusy)
		return;
	m_isBusy = true;

	SimpleAudioEngine::sharedEngine()->stopBackgroundMusic(false);
	GameSoundManager::sharedManager()->playEffect("playSound_01.ogg", 1.0f, 0.0f, 0.3f);
	GameManager::sharedState()->setLastScene(LastGameScene::LevelSelect);

	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, PlayLayer::scene(m_level)));
}
