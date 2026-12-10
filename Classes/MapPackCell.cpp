#include "MapPackCell.h"
#include "GJMapPack.h"
#include "GJSearchObject.h"
#include "LevelBrowserLayer.h"
#include "GameLevelManager.h"
#include "GameManager.h"
#include "GameStatsManager.h"
#include "GameSoundManager.h"
#include "CCCircleWave.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;

MapPackCell::MapPackCell(const char* identifier, float width, float height) : TableViewCell(identifier, width, height)
{
	init();
}

MapPackCell::~MapPackCell()
{
	CC_SAFE_RELEASE(m_rewardLabels);
	CC_SAFE_RELEASE(m_rewardIcons);
}

bool MapPackCell::init()
{
	m_rewardIcons = CCArray::create();
	m_rewardIcons->retain();
	m_rewardLabels = CCArray::create();
	m_rewardLabels->retain();
	m_mapPack = NULL;
	m_viewButton = NULL;
	m_rewardButton = NULL;
	return true;
}

void MapPackCell::draw()
{
	CCSize size(m_width, m_height);
	ccDrawColor4B(0, 0, 0, 75);
	glLineWidth(2.0f);
	ccDrawLine(ccp(1.0f, size.height), ccp(size.width - 1.0f, size.height));
	ccDrawLine(ccp(1.0f, 0.0f), ccp(size.width - 1.0f, 0.0f));
}

void MapPackCell::loadFromMapPack(GJMapPack* pack)
{
	m_mainLayer->removeAllChildrenWithCleanup(true);
	m_rewardIcons->removeAllObjects();
	m_rewardLabels->removeAllObjects();
	m_mapPack = pack;

	int difficulty = pack->getPackDifficulty();
	const char* diffFrame = CCString::createWithFormat("difficulty_%02d_btn_001.png", difficulty)->getCString();
	if (difficulty == 0)
		diffFrame = "difficulty_auto_btn_001.png";
	CCSprite* diffSprite = CCSprite::createWithSpriteFrameName(diffFrame);
	diffSprite->setPosition(ccp(31.0f, m_height * 0.5f));
	diffSprite->setScale(1.1f);
	addChild(diffSprite, 2);

	CCLabelBMFont* nameLabel = CCLabelBMFont::create(m_mapPack->getPackName().c_str(), "bigFont.fnt");
	m_mainLayer->addChild(nameLabel);
	nameLabel->setColor(m_mapPack->getColor2());
	nameLabel->setPosition(ccp(m_width * 0.5f - 14.0f - 2.0f, m_height * 0.5f + 30.0f));
	if (nameLabel->getContentSize().width > 205.0f)
		nameLabel->setScale(205.0f / nameLabel->getContentSize().width);
	nameLabel->setScale(nameLabel->getScale() > 0.9f ? 0.9f : nameLabel->getScale());

	ButtonSprite* viewSprite = ButtonSprite::create("View", 50, 0, 0.6f, false, "bigFont.fnt", "GJ_button_01.png", 50.0f);
	m_viewButton = CCMenuItemSpriteExtra::create(viewSprite, NULL, this, menu_selector(MapPackCell::onClick));
	m_viewButton->setSizeMult(1.5f);
	CCMenu* menu = CCMenu::create(m_viewButton, NULL);
	m_mainLayer->addChild(menu);
	menu->setPosition(ccp(m_width - viewSprite->getContentSize().width * 0.5f - 9.0f, m_height * 0.5f));

	bool completed = GameStatsManager::sharedState()->hasCompletedMapPack(m_mapPack->getPackID());

	if (!completed && m_mapPack->completedMaps() >= m_mapPack->totalMaps())
	{
		m_viewButton->setVisible(false);
		m_viewButton->setEnabled(false);
		m_rewardButton = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_rewardBtn_001.png"), NULL, this, menu_selector(MapPackCell::onClaimReward));
		m_rewardButton->setSizeMult(1.5f);
		menu->addChild(m_rewardButton);
		m_rewardButton->setPosition(m_viewButton->getPosition());
	}

	CCSprite* progressBG = CCSprite::create("GJ_progressBar_001.png");
	progressBG->setColor(ccc3(0, 0, 0));
	progressBG->setOpacity(125);
	progressBG->setScaleY(0.8f);
	progressBG->setScaleX(0.6f);
	m_mainLayer->addChild(progressBG, 3);
	progressBG->setPosition(ccp(m_width * 0.5f - 14.0f, m_height * 0.5f - 2.0f));

	CCSprite* progressBar = CCSprite::create("GJ_progressBar_001.png");
	progressBar->setScaleX(0.985f);
	progressBar->setScaleY(0.83f);
	progressBar->setColor(m_mapPack->getColor1());
	float barWidth = progressBar->getTextureRect().size.width;
	float inset = barWidth - barWidth * 0.985f;
	progressBG->addChild(progressBar, 1);
	progressBar->setAnchorPoint(ccp(0.0f, 0.5f));
	progressBar->setPosition(ccp(inset * 0.5f, progressBG->getContentSize().height * 0.5f));
	float progress = (float)m_mapPack->completedMaps() / (float)m_mapPack->totalMaps();
	float textureWidth = progressBar->getTextureRect().size.width;
	progressBar->setTextureRect(CCRect(0.0f, 0.0f, MIN(progress * textureWidth, textureWidth), progressBar->getTextureRect().size.height));

	int total = m_mapPack->totalMaps();
	CCLabelBMFont* progressLabel = CCLabelBMFont::create(CCString::createWithFormat("%i/%i", m_mapPack->completedMaps(), total)->getCString(), "bigFont.fnt");
	m_mainLayer->addChild(progressLabel, 4);
	progressLabel->setPosition(progressBG->getPosition());
	progressLabel->setScale(0.5f);

	float rewardY = m_height * 0.5f - 30.0f;
	int stars = m_mapPack->getPackStars();
	int coins = m_mapPack->getPackCoins();
	int rewardCount = (stars > 0) + (coins > 0);

	if (m_mapPack->getPackStars() > 0)
	{
		CCSprite* starIcon = CCSprite::createWithSpriteFrameName("GJ_starsIcon_001.png");
		m_mainLayer->addChild(starIcon, 2);
		float x = m_width * 0.5f - 4.0f;
		if (rewardCount == 2)
			x -= 40.0f;
		starIcon->setPosition(ccp(x, rewardY));

		CCLabelBMFont* starLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", m_mapPack->getPackStars())->getCString(), "bigFont.fnt");
		m_mainLayer->addChild(starLabel, 1);
		starLabel->setAnchorPoint(ccp(1.0f, 0.5f));
		starLabel->setPosition(starIcon->getPosition() + ccp(-17.0f, 0.0f));
		starLabel->setScale(0.7f);
		m_rewardIcons->addObject(starIcon);
		m_rewardLabels->addObject(starLabel);
		if (completed)
			starLabel->setColor(ccc3(255, 255, 50));
	}

	if (m_mapPack->getPackCoins() > 0)
	{
		CCSprite* coinIcon = CCSprite::createWithSpriteFrameName("GJ_coinsIcon_001.png");
		m_mainLayer->addChild(coinIcon, 2);
		float x = m_width * 0.5f - 4.0f;
		if (rewardCount == 2)
			x += 40.0f;
		coinIcon->setPosition(ccp(x, rewardY));

		CCLabelBMFont* coinLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", m_mapPack->getPackCoins())->getCString(), "bigFont.fnt");
		m_mainLayer->addChild(coinLabel, 1);
		coinLabel->setAnchorPoint(ccp(1.0f, 0.5f));
		coinLabel->setPosition(coinIcon->getPosition() + ccp(-19.0f, 0.0f));
		coinLabel->setScale(0.7f);
		m_rewardIcons->addObject(coinIcon);
		m_rewardLabels->addObject(coinLabel);
		if (!completed)
			return;
		coinLabel->setColor(ccc3(255, 255, 50));
	}
	else if (!completed)
	{
		return;
	}

	CCSprite* completeIcon = CCSprite::createWithSpriteFrameName("GJ_completesIcon_001.png");
	m_mainLayer->addChild(completeIcon, 5);
	completeIcon->setScale(1.0f);
	completeIcon->setPosition(progressBG->getPosition() + ccp(86.0f, 1.0f));
}

void MapPackCell::onClick(CCObject* sender)
{
	GameLevelManager::sharedState()->setLastMapPackID(m_mapPack->getPackID());
	GameManager::sharedState()->setLastScene2(LastGameScene::PreviousSearch);
	// SearchType 10 has no name in GJSearchObject.h yet (geode: MapPackOnClick)
	GJSearchObject* search = GJSearchObject::create((SearchType)10, m_mapPack->getPackLevels());
	CCDirector::sharedDirector()->pushScene(CCTransitionFade::create(0.5f, LevelBrowserLayer::scene(search)));
}

void MapPackCell::reloadCell()
{
	loadFromMapPack(m_mapPack);
}

void MapPackCell::onClaimReward(CCObject* sender)
{
	GameStatsManager::sharedState()->completedMapPack(m_mapPack);
	m_rewardButton->setVisible(false);
	m_rewardButton->setEnabled(false);
	m_viewButton->setVisible(true);
	m_viewButton->setEnabled(true);
	playCompleteEffect();
}

void MapPackCell::playCompleteEffect()
{
	CCPoint pos = m_rewardButton->getParent()->getPosition();

	CCParticleSystemQuad* particles = CCParticleSystemQuad::create("starEffect.plist");
	particles->setAutoRemoveOnFinish(true);
	m_mainLayer->addChild(particles, 9);
	particles->setPosition(pos);

	GameSoundManager::sharedManager()->playEffect("highscoreGet02.ogg", 1.0f, 0.0f, 1.0f);

	CCCircleWave* wave = CCCircleWave::create(10.0f, 90.0f, 0.4f, false);
	wave->setColor(ccc3(255, 255, 0));
	wave->setPosition(pos);
	m_mainLayer->addChild(wave, 9);

	for (unsigned int i = 0; i < m_rewardIcons->count(); i++)
	{
		CCNode* icon = static_cast<CCNode*>(m_rewardIcons->objectAtIndex(i));
		CCScaleTo* scaleUp = CCScaleTo::create(0.1f, 1.8f);
		icon->runAction(CCSequence::create(scaleUp, CCEaseBounceOut::create(CCScaleTo::create(0.3f, 1.0f)), NULL));
	}

	for (unsigned int i = 0; i < m_rewardLabels->count(); i++)
		static_cast<CCLabelBMFont*>(m_rewardLabels->objectAtIndex(i))->setColor(ccc3(255, 255, 50));
}

void MapPackCell::updateBGColor(int index)
{
	if (index & 1)
		m_backgroundLayer->setColor(ccc3(194, 114, 62));
	else
		m_backgroundLayer->setColor(ccc3(161, 88, 44));
	m_backgroundLayer->setOpacity(255);
}
