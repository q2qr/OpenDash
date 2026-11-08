#include "GJScoreCell.h"
#include "GJUserScore.h"
#include "GJSearchObject.h"
#include "LevelBrowserLayer.h"
#include "GameManager.h"
#include "SimplePlayer.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;

GJScoreCell::GJScoreCell(const char* identifier, float width, float height) : CCTableViewCell(identifier, width, height)
{
	init();
}

bool GJScoreCell::init()
{
	m_score = NULL;
	return true;
}

void GJScoreCell::draw()
{
	CCSize size(m_width, m_height);
	ccDrawColor4B(0, 0, 0, 75);
	glLineWidth(2.0f);
	ccDrawLine(ccp(1.0f, size.height), ccp(size.width - 1.0f, size.height));
	ccDrawLine(ccp(1.0f, 0.0f), ccp(size.width - 1.0f, 0.0f));
}

void GJScoreCell::loadFromScore(GJUserScore* score)
{
	m_mainLayer->removeAllChildrenWithCleanup(true);
	m_score = score;

	CCLabelBMFont* rankLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", score->getRank())->getCString(), "goldFont.fnt");
	m_mainLayer->addChild(rankLabel);
	rankLabel->setPosition(ccp(20.0f, m_height * 0.5f));
	if (rankLabel->getContentSize().width > 30.0f)
		rankLabel->setScale(30.0f / rankLabel->getContentSize().width);
	rankLabel->setScale(rankLabel->getScale() > 0.8f ? 0.8f : rankLabel->getScale());

	float playerScale = m_score->getIconType() == 1 ? 0.9f : 1.0f;
	SimplePlayer* player = SimplePlayer::create(1);
	m_mainLayer->addChild(player, 1);
	player->setScale(playerScale);
	player->setPosition(ccp(56.0f, m_height * 0.5f));
	player->setColor(GameManager::sharedState()->colorForIdx(m_score->getColor1()));
	player->setSecondColor(GameManager::sharedState()->colorForIdx(m_score->getColor2()));
	player->setSpecial(m_score->getSpecial());
	player->updatePlayerFrame(m_score->getIcon(), (IconType)m_score->getIconType());
	player->updateColors();

	CCLabelBMFont* nameLabel = CCLabelBMFont::create(m_score->getUserName().c_str(), "bigFont.fnt");
	m_mainLayer->addChild(nameLabel);
	nameLabel->setAnchorPoint(ccp(0.0f, 0.5f));
	nameLabel->setScale(1.0f);
	nameLabel->setPosition(player->getPosition() + ccp(26.0f, 0.0f));
	if (nameLabel->getContentSize().width > 120.0f)
		nameLabel->setScale(120.0f / nameLabel->getContentSize().width);
	nameLabel->setScale(nameLabel->getScale() > 0.8f ? 0.8f : nameLabel->getScale());

	if (GameManager::sharedState()->getPlayerUDID() == m_score->getUserUDID())
		m_backgroundLayer->setColor(ccc3(230, 150, 10));

	if ((int)score->getScoreType() == 0)
	{
		float width = m_width;
		CCPoint starPos = ccp(m_width - 82.0f, m_height * 0.5f);
		if (m_score->getDemons() == -1)
			starPos = ccp(m_width - 30.0f, m_height * 0.5f);

		CCSprite* starIcon = CCSprite::createWithSpriteFrameName("GJ_starsIcon_001.png");
		m_mainLayer->addChild(starIcon);
		starIcon->setPosition(starPos);

		CCLabelBMFont* starLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", m_score->getStars())->getCString(), "bigFont.fnt");
		m_mainLayer->addChild(starLabel);
		starLabel->setAnchorPoint(ccp(1.0f, 0.5f));
		starLabel->setPosition(starIcon->getPosition() + ccp(-18.0f, 0.0f));
		starLabel->setScale(0.5f);

		if (m_score->getDemons() != -1)
		{
			float x = width - 23.0f;

			CCSprite* demonIcon = CCSprite::createWithSpriteFrameName("GJ_demonIcon_001.png");
			m_mainLayer->addChild(demonIcon);
			demonIcon->setScale(0.7f);
			demonIcon->setPosition(ccp(x, m_height * 0.5f + 9.0f));

			CCLabelBMFont* demonLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", m_score->getDemons())->getCString(), "bigFont.fnt");
			m_mainLayer->addChild(demonLabel);
			demonLabel->setAnchorPoint(ccp(1.0f, 0.5f));
			demonLabel->setPosition(demonIcon->getPosition() + ccp(-15.0f, 0.0f));
			demonLabel->setScale(0.5f);

			CCSprite* coinIcon = CCSprite::createWithSpriteFrameName("GJ_coinsIcon_001.png");
			m_mainLayer->addChild(coinIcon);
			coinIcon->setScale(0.7f);
			coinIcon->setPosition(ccp(x, m_height * 0.5f - 9.0f));

			CCLabelBMFont* coinLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", m_score->getCoins())->getCString(), "bigFont.fnt");
			m_mainLayer->addChild(coinLabel);
			coinLabel->setAnchorPoint(ccp(1.0f, 0.5f));
			coinLabel->setPosition(coinIcon->getPosition() + ccp(-15.0f, 0.0f));
			coinLabel->setScale(0.5f);
		}
	}
	else if (m_score->getScoreType() == GJScoreType::Creator)
	{
		CCSprite* hammerIcon = CCSprite::createWithSpriteFrameName("GJ_hammerIcon_001.png");
		m_mainLayer->addChild(hammerIcon);
		hammerIcon->setPosition(ccp(m_width - 90.0f, m_height * 0.5f));

		CCLabelBMFont* levelsLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", m_score->getLevels())->getCString(), "bigFont.fnt");
		m_mainLayer->addChild(levelsLabel);
		levelsLabel->setAnchorPoint(ccp(1.0f, 0.5f));
		levelsLabel->setPosition(hammerIcon->getPosition() + ccp(-18.0f, 0.0f));
		levelsLabel->setScale(0.5f);

		ButtonSprite* viewSprite = ButtonSprite::create("View", 50, 0, 0.6f, false, "bigFont.fnt", "GJ_button_01.png", 30.0f);
		CCMenuItemSpriteExtra* viewBtn = CCMenuItemSpriteExtra::create(viewSprite, NULL, this, menu_selector(GJScoreCell::onMoreLevels));
		viewBtn->setSizeMult(1.5f);
		CCMenu* menu = CCMenu::create(viewBtn, NULL);
		m_mainLayer->addChild(menu);
		menu->setPosition(ccp(m_width - viewSprite->getContentSize().width * 0.5f - 9.0f, m_height * 0.5f));
	}
}

void GJScoreCell::onMoreLevels(CCObject* sender)
{
	GameManager::sharedState()->setLastScene2(LastGameScene::CreatorsScores);
	// SearchType 5 has no name in GJSearchObject.h yet (geode: UsersLevels)
	GJSearchObject* search = GJSearchObject::create((SearchType)5, CCString::createWithFormat("%i", m_score->getUserID())->getCString());
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, LevelBrowserLayer::scene(search)));
}

void GJScoreCell::updateBGColor(int index)
{
	if (index & 1)
		m_backgroundLayer->setColor(ccc3(194, 114, 62));
	else
		m_backgroundLayer->setColor(ccc3(161, 88, 44));
	m_backgroundLayer->setOpacity(255);
}
