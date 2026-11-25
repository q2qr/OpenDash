#include "GJScoreCell.h"
#include "GJUserScore.h"
#include "GJSearchObject.h"
#include "LevelBrowserLayer.h"
#include "GameManager.h"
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

	int iconID;
	if (m_score->getIcon() > 26)
		iconID = 26;
	else if (m_score->getIcon() <= 0)
		iconID = 1;
	else
		iconID = m_score->getIcon();
	std::string frame1 = CCString::createWithFormat("player_%02d_001.png", iconID)->getCString();
	std::string frame2 = CCString::createWithFormat("player_%02d_2_001.png", iconID)->getCString();
	CCSprite* player = CCSprite::createWithSpriteFrameName(frame1.c_str());
	m_mainLayer->addChild(player, 1);
	CCSprite* secondLayer = CCSprite::createWithSpriteFrameName(frame2.c_str());
	player->addChild(secondLayer, -1);
	// 1.3 binary: positions the second layer at player->convertToNodeSpace of a static CCPoint (the one also used as the label offset, CCPointZero)
	secondLayer->setPosition(player->convertToNodeSpace(CCPointZero));
	player->setPosition(ccp(56.0f, m_height * 0.5f));
	player->setScale(1.0f);
	player->setColor(GameManager::sharedState()->colorForIdx(m_score->getColor1()));
	secondLayer->setColor(GameManager::sharedState()->colorForIdx(m_score->getColor2()));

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
		CCSprite* starIcon = CCSprite::createWithSpriteFrameName("GJ_starsIcon_001.png");
		m_mainLayer->addChild(starIcon);
		starIcon->setPosition(ccp(m_width - 90.0f, m_height * 0.5f));

		CCLabelBMFont* starLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", m_score->getStars())->getCString(), "bigFont.fnt");
		m_mainLayer->addChild(starLabel);
		starLabel->setAnchorPoint(ccp(1.0f, 0.5f));
		starLabel->setPosition(starIcon->getPosition() + ccp(-18.0f, 0.0f));
		starLabel->setScale(0.5f);

		CCSprite* demonIcon = CCSprite::createWithSpriteFrameName("GJ_demonIcon_001.png");
		m_mainLayer->addChild(demonIcon);
		demonIcon->setPosition(ccp(m_width - 30.0f, m_height * 0.5f));

		CCLabelBMFont* demonLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", m_score->getDemons())->getCString(), "bigFont.fnt");
		m_mainLayer->addChild(demonLabel);
		demonLabel->setAnchorPoint(ccp(1.0f, 0.5f));
		demonLabel->setPosition(demonIcon->getPosition() + ccp(-20.0f, 0.0f));
		demonLabel->setScale(0.5f);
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

void GJScoreCell::onMoreLevels(CCObject*)
{
	GameManager::sharedState()->setLastScene2(LastGameScene::CreatorsScores);
	// SearchType 5 has no name in GJSearchObject.h (geode: UsersLevels)
	GJSearchObject* search = GJSearchObject::create((SearchType)5, CCString::createWithFormat("%i", m_score->getUserID())->getCString(), "-", "-", 0, false);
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
