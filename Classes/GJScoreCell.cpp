#include "GJScoreCell.h"
#include "GJUserScore.h"
#include "GJSearchObject.h"
#include "LevelBrowserLayer.h"
#include "GameManager.h"
#include "SimplePlayer.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "GameLevelManager.h"
#include "ProfilePage.h"
USING_NS_CC;

GJScoreCell::GJScoreCell(const char* identifier, float width, float height) : TableViewCell(identifier, width, height)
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
	int levels = score->getLevels();

	float playerScale = m_score->getIconType() == 1 ? 0.9f : 1.0f;
	SimplePlayer* player = SimplePlayer::create(1);
	m_mainLayer->addChild(player, 1);
	player->setScale(playerScale);
	player->setPosition(ccp(30.0f, m_height * 0.5f + 7.0f));
	player->setColor(GameManager::sharedState()->colorForIdx(m_score->getColor1()));
	player->setSecondColor(GameManager::sharedState()->colorForIdx(m_score->getColor2()));
	player->setUseGlow(m_score->getSpecial() == 2);
	player->updatePlayerFrame(m_score->getIcon(), (IconType)m_score->getIconType());
	player->updateColors();

	CCMenu* menu = CCMenu::create(NULL);
	m_mainLayer->addChild(menu);

	// TODO: score type 2 has no name yet (no rank label, player moved down)
	if ((int)m_score->getScoreType() != 2) {
		CCLabelBMFont* rankLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", m_score->getRank())->getCString(), "goldFont.fnt");
		m_mainLayer->addChild(rankLabel);
		rankLabel->setPosition(ccp(30.0f, m_height * 0.5f - 18.0f));
		rankLabel->limitLabelWidth(40.0f, 0.65f, 0.0f);
	}

	CCLabelBMFont* nameLabel = CCLabelBMFont::create(m_score->getUserName().c_str(), "goldFont.fnt");
	CCMenuItemSpriteExtra* nameBtn = CCMenuItemSpriteExtra::create(nameLabel, NULL, this, menu_selector(GJScoreCell::onViewProfile));
	menu->addChild(nameBtn);
	nameLabel->limitLabelWidth(200.0f, 0.9f, 0.0f);
	nameBtn->setPosition(menu->convertToNodeSpace(player->getPosition() + ccp(30.0f, 7.0f) + ccp(nameLabel->getContentSize().width * 0.5f * nameLabel->getScale(), 0.0f)));

	if ((int)m_score->getScoreType() == 2)
		player->setPosition(player->getPosition() + ccp(0.0f, -7.0f));

	if (m_score->isCurrentUser())
		m_backgroundLayer->setColor(ccc3(230, 150, 10));

	// users without an account (and not on the creator list) can't be viewed
	if (score->getAccountID() <= 0 && m_score->getScoreType() != GJScoreType::Creator) {
		nameLabel->setColor(ccc3(90, 255, 255));
		nameBtn->setEnabled(false);
	}

	bool hasLevels = levels > 0;
	float y = m_height * 0.5f - 13.0f;
	float maxScale = hasLevels ? 0.45f : 0.5f;
	float gap = hasLevels ? 19.0f : 24.0f;
	float maxWidth = hasLevels ? 35.0f : 50.0f;

	CCLabelBMFont* starsLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", m_score->getStars())->getCString(), "bigFont.fnt");
	m_mainLayer->addChild(starsLabel, 2);
	starsLabel->setAnchorPoint(ccp(0.0f, 0.5f));
	starsLabel->setPosition(ccp(62.0f, y));
	starsLabel->limitLabelWidth(maxWidth, maxScale, 0.0f);
	CCSprite* starsIcon = CCSprite::createWithSpriteFrameName("GJ_starsIcon_001.png");
	m_mainLayer->addChild(starsIcon, 2);
	starsIcon->setPosition(starsLabel->getPosition() + ccp(starsLabel->getScale() * starsLabel->getContentSize().width + 10.0f, 0.0f));
	starsIcon->setScale(0.7f);

	CCLabelBMFont* coinsLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", m_score->getCoins())->getCString(), "bigFont.fnt");
	m_mainLayer->addChild(coinsLabel, 2);
	coinsLabel->setAnchorPoint(ccp(0.0f, 0.5f));
	coinsLabel->setPosition(starsIcon->getPosition() + ccp(gap, 0.0f));
	coinsLabel->limitLabelWidth(maxWidth, maxScale, 0.0f);
	CCSprite* coinsIcon = CCSprite::createWithSpriteFrameName("GJ_coinsIcon_001.png");
	m_mainLayer->addChild(coinsIcon, 2);
	coinsIcon->setPosition(coinsLabel->getPosition() + ccp(coinsLabel->getScale() * coinsLabel->getContentSize().width + 10.0f, 0.0f));
	coinsIcon->setScale(0.7f);

	CCLabelBMFont* userCoinsLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", m_score->getUserCoins())->getCString(), "bigFont.fnt");
	m_mainLayer->addChild(userCoinsLabel, 2);
	userCoinsLabel->setAnchorPoint(ccp(0.0f, 0.5f));
	userCoinsLabel->setPosition(coinsIcon->getPosition() + ccp(gap, 0.0f));
	userCoinsLabel->limitLabelWidth(maxWidth, maxScale, 0.0f);
	CCSprite* userCoinsIcon = CCSprite::createWithSpriteFrameName("GJ_coinsIcon2_001.png");
	m_mainLayer->addChild(userCoinsIcon, 2);
	userCoinsIcon->setPosition(userCoinsLabel->getPosition() + ccp(userCoinsLabel->getScale() * userCoinsLabel->getContentSize().width + 10.0f, 0.0f));
	userCoinsIcon->setScale(0.7f);

	CCLabelBMFont* demonsLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", m_score->getDemons())->getCString(), "bigFont.fnt");
	m_mainLayer->addChild(demonsLabel, 2);
	demonsLabel->setAnchorPoint(ccp(0.0f, 0.5f));
	demonsLabel->setPosition(userCoinsIcon->getPosition() + ccp(gap, 0.0f));
	demonsLabel->limitLabelWidth(maxWidth, maxScale, 0.0f);
	CCSprite* demonsIcon = CCSprite::createWithSpriteFrameName("GJ_demonIcon_001.png");
	m_mainLayer->addChild(demonsIcon, 2);
	demonsIcon->setPosition(demonsLabel->getPosition() + ccp(demonsLabel->getScale() * demonsLabel->getContentSize().width + 10.0f, 0.0f));
	demonsIcon->setScale(0.7f);

	if (!hasLevels)
		return;

	CCLabelBMFont* levelsLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", m_score->getLevels())->getCString(), "bigFont.fnt");
	m_mainLayer->addChild(levelsLabel, 2);
	levelsLabel->setAnchorPoint(ccp(0.0f, 0.5f));
	levelsLabel->setPosition(demonsIcon->getPosition() + ccp(gap, 0.0f));
	levelsLabel->limitLabelWidth(maxWidth, maxScale, 0.0f);
	CCSprite* levelsIcon = CCSprite::createWithSpriteFrameName("GJ_hammerIcon_001.png");
	m_mainLayer->addChild(levelsIcon, 2);
	levelsIcon->setPosition(levelsLabel->getPosition() + ccp(levelsLabel->getScale() * levelsLabel->getContentSize().width + 10.0f, 0.0f));
	levelsIcon->setScale(0.7f);
}

void GJScoreCell::onMoreLevels(CCObject* sender)
{
	GameManager::sharedState()->setLastScene2(LastGameScene::CreatorsScores);
	ProfilePage::create(m_score->getAccountID(), false)->show();
}

void GJScoreCell::onViewProfile(CCObject* sender)
{
	if (m_score && m_score->getAccountID() > 0) {
		ProfilePage::create(m_score->getAccountID(), false)->show();
		return;
	}
	// creators without an account: open their levels
	if (m_score->getScoreType() != GJScoreType::Creator || CCDirector::sharedDirector()->getIsTransitioning())
		return;
	if (CCDirector::sharedDirector()->getRunningScene()->getObjType() != CCObjectType::MenuLayer) {
		if (CCDirector::sharedDirector()->getSceneReference())
			CCDirector::sharedDirector()->popToSceneInStack(CCDirector::sharedDirector()->getSceneReference());
		else
			CCDirector::sharedDirector()->setSceneReference(CCDirector::sharedDirector()->getRunningScene());
	}
	// SearchType 5 has no name in GJSearchObject.h yet (geode: UsersLevels)
	GJSearchObject* search = GJSearchObject::create((SearchType)5, CCString::createWithFormat("%i", m_score->getUserID())->getCString());
	CCDirector::sharedDirector()->pushScene(CCTransitionFade::create(0.5f, LevelBrowserLayer::scene(search)));
}

void GJScoreCell::onBan(CCObject* sender)
{
	if (!m_score || m_score->getUserID() <= 0)
		return;
	FLAlertLayer* alert = FLAlertLayer::create(this, "Ban user", CCString::createWithFormat("<cr>Ban</c> <cy>%s</c>?", m_score->getUserName().c_str())->getCString(), "Cancel", "Ban", 380.0f, false, 0.0f);
	alert->getBtn2()->updateBGImage("GJ_button_06.png");
	alert->setTag(101);
	alert->show();
}

void GJScoreCell::FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked)
{
	if (button2Clicked && layer->getTag() == 101)
		GameLevelManager::sharedState()->banUser(m_score->getUserID());
}

void GJScoreCell::updateBGColor(int index)
{
	if (index & 1)
		m_backgroundLayer->setColor(ccc3(194, 114, 62));
	else
		m_backgroundLayer->setColor(ccc3(161, 88, 44));
	m_backgroundLayer->setOpacity(255);
}
