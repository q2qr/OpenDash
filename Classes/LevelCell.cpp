#include "LevelCell.h"
#include "GJGameLevel.h"
#include "GameLevelManager.h"
#include "GameStatsManager.h"
#include "LevelTools.h"
#include "ButtonSprite.h"
#include "FLAlertLayer.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "ProfilePage.h"
USING_NS_CC;

LevelCell::LevelCell(const char* identifier, float width, float height) : TableViewCell(identifier, width, height)
{
	init();
}

bool LevelCell::init()
{
	m_level = nullptr;
	return true;
}

void LevelCell::draw()
{
	CCSize size = CCSize(m_width, m_height);
	ccDrawColor4B(0, 0, 0, 75);
	glLineWidth(2.0f);
	ccDrawLine(CCPoint(1.0f, size.height), CCPoint(size.width - 1.0f, size.height));
	ccDrawLine(CCPoint(1.0f, 0.0f), CCPoint(size.width - 1.0f, 0.0f));
}

void LevelCell::loadFromLevel(GJGameLevel* level)
{
	m_mainLayer->removeAllChildrenWithCleanup(true);
	m_level = level;
	if (level->getLevelType() == GJLevelType::LocalLevel)
		loadLocalLevelCell();
	else
		loadCustomLevelCell();
}

void LevelCell::loadCustomLevelCell()
{
	int difficulty = m_level->getAverageDifficulty();
	if (m_level->getDemon())
		difficulty = 6;
	const char* frame = CCString::createWithFormat("difficulty_%02d_btn_001.png", difficulty)->getCString();
	if (m_level->getAutoLevel())
		frame = "difficulty_auto_btn_001.png";

	CCSprite* diffIcon = CCSprite::createWithSpriteFrameName(frame);
	diffIcon->setPosition(ccp(26.0f, m_height * 0.5f));
	m_mainLayer->addChild(diffIcon, 2);

	if (m_level->getStars() > 0 && m_level->getCoins() > 0)
		diffIcon->setPosition(diffIcon->getPosition() + ccp(0.0f, 14.0f));
	else if (m_level->getStars() > 0 || m_level->getCoins() > 0)
		diffIcon->setPosition(diffIcon->getPosition() + ccp(0.0f, 5.0f));

	if (m_level->getStars() > 0)
	{
		CCSprite* star = CCSprite::createWithSpriteFrameName("star_small01_001.png");
		m_mainLayer->addChild(star);
		star->setPosition(diffIcon->getPosition() + ccp(8.0f, -30.0f));

		CCLabelBMFont* starLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", m_level->getStars())->getCString(), "bigFont.fnt");
		m_mainLayer->addChild(starLabel);
		starLabel->setAnchorPoint(ccp(1.0f, 0.5f));
		starLabel->setPosition(star->getPosition() + ccp(-8.0f, 0.0f));
		starLabel->setScale(0.4f);

		if (GameStatsManager::sharedState()->hasCompletedStarLevel(m_level))
			starLabel->setColor(ccc3(255, 255, 50));
	}

	if (m_level->getCoins() > 0)
	{
		float coinY = -31.5f;
		if (m_level->getStars() > 0)
			coinY = -45.5f;
		int coinsVerified = m_level->getCoinsVerified();

		for (int i = 0; i < m_level->getCoins(); i++)
		{
			if (i == 3)
				break;

			float coinX;
			if (i == 1)
			{
				if (m_level->getCoins() == 2)
					coinX = -5.0f;
				else if (m_level->getCoins() > 2)
					coinX = -10.0f;
				else
					coinX = 0.0f;
			}
			else if (i == 2)
				coinX = 10.0f;
			else if (i == 0)
				coinX = m_level->getCoins() == 2 ? 5.0f : 0.0f;
			else
				coinX = 0.0f;

			std::string coinKey = m_level->getCoinKey(i + 1);
			bool collected = GameStatsManager::sharedState()->hasUserCoin(coinKey.c_str()) || GameStatsManager::sharedState()->hasPendingUserCoin(coinKey.c_str());

			CCSprite* coin = CCSprite::createWithSpriteFrameName("usercoin_small01_001.png");
			m_mainLayer->addChild(coin);
			coin->setPosition(diffIcon->getPosition() + ccp(coinX, coinY));

			if (!coinsVerified)
				coin->setColor(collected ? ccc3(255, 175, 75) : ccc3(165, 113, 48));
			else if (!collected)
				coin->setColor(ccc3(165, 165, 165));
		}
	}

	if (m_level->getFeatured() > 0)
	{
		CCSprite* featured = CCSprite::createWithSpriteFrameName("GJ_featuredCoin_001.png");
		m_mainLayer->addChild(featured, 1);
		featured->setPosition(diffIcon->getPosition());
	}

	CCLabelBMFont* nameLabel = CCLabelBMFont::create(m_level->getLevelName().c_str(), "bigFont.fnt");
	m_mainLayer->addChild(nameLabel);
	nameLabel->setAnchorPoint(ccp(0.0f, 0.5f));
	nameLabel->setScale(1.0f);
	nameLabel->setPosition(ccp(50.0f, m_height * 0.5f + 30.0f));
	nameLabel->limitLabelWidth(190.0f, 0.8f, 0.0f);

	GJGameLevel* savedLevel = GameLevelManager::sharedState()->getSavedLevel(m_level->getLevelID());

	const char* btnText;
	const char* btnTexture;
	bool downloaded = true;
	if (m_level->getLevelType() != GJLevelType::LocalLevel)
	{
		if (m_level->getLevelString() == std::string(""))
		{
			if (!savedLevel || savedLevel->getIsHidden())
				downloaded = false;
			else
				downloaded = savedLevel->getLevelVersion() == m_level->getLevelVersion();
		}
	}
	if (downloaded)
	{
		btnTexture = "GJ_button_01.png";
		btnText = "View";
	}
	else if (m_level->getGameVersion() > 20)
	{
		btnTexture = "GJ_button_04.png";
		btnText = "NA";
	}
	else if (savedLevel && !savedLevel->getIsHidden() && savedLevel->getLevelVersion() < m_level->getLevelVersion())
	{
		btnTexture = "GJ_button_03.png";
		btnText = "Update";
	}
	else
	{
		btnTexture = "GJ_button_02.png";
		btnText = "Get It";
	}

	ButtonSprite* btnSprite = ButtonSprite::create(btnText, 50, 0, 0.6f, false, "bigFont.fnt", btnTexture, 30.0f);
	CCMenuItemSpriteExtra* viewBtn = CCMenuItemSpriteExtra::create(btnSprite, nullptr, this, menu_selector(LevelCell::onClick));
	viewBtn->setSizeMult(1.5f);
	CCMenu* menu = CCMenu::create(viewBtn, nullptr);
	m_mainLayer->addChild(menu, 3);
	menu->setPosition(ccp(m_width - btnSprite->getContentSize().width * 0.5f - 9.0f, m_height * 0.5f));

	int accountID = m_level->getAccountID();
	if (accountID <= 0)
		accountID = GameLevelManager::sharedState()->accountIDForUserID(m_level->getUserID());

	CCLabelBMFont* authorLabel = CCLabelBMFont::create(CCString::createWithFormat("By %s", m_level->getUserName().c_str())->getCString(), "goldFont.fnt");
	authorLabel->limitLabelWidth(140.0f, 0.7f, 0.0f);
	CCPoint authorPos = nameLabel->getPosition() + ccp(authorLabel->getContentSize().width * 0.5f * authorLabel->getScale() + 2.0f, -22.0f);
	CCMenuItemSpriteExtra* authorBtn = CCMenuItemSpriteExtra::create(authorLabel, nullptr, this, menu_selector(LevelCell::onViewProfile));
	menu->addChild(authorBtn);
	authorBtn->setPosition(menu->convertToNodeSpace(authorPos));
	if (!accountID)
	{
		authorLabel->setColor(ccc3(90, 255, 255));
		authorBtn->setEnabled(false);
	}

	CCLabelBMFont* songLabel = CCLabelBMFont::create(m_level->getSongName().c_str(), "bigFont.fnt");
	m_mainLayer->addChild(songLabel);
	songLabel->setAnchorPoint(ccp(0.0f, 0.5f));
	songLabel->setPosition(ccp(nameLabel->getPosition().x + 2.0f, m_height * 0.5f - 12.0f));
	songLabel->limitLabelWidth(200.0f, 0.45f, 0.0f);
	if (m_level->getSongID() > 0)
		songLabel->setColor(ccc3(255, 130, 255));
	else
		songLabel->setColor(ccc3(40, 210, 255));

	float iconX = nameLabel->getPosition().x + 9.0f;

	CCSprite* timeIcon = CCSprite::createWithSpriteFrameName("GJ_timeIcon_001.png");
	m_mainLayer->addChild(timeIcon);
	timeIcon->setPosition(ccp(iconX, 14.0f));
	timeIcon->setScale(0.6f);

	CCSprite* downloadsIcon = CCSprite::createWithSpriteFrameName("GJ_downloadsIcon_001.png");
	m_mainLayer->addChild(downloadsIcon);
	downloadsIcon->setPosition(timeIcon->getPosition() + ccp(80.0f, 0.0f));
	downloadsIcon->setScale(0.6f);

	CCSprite* likesIcon = CCSprite::createWithSpriteFrameName("GJ_likesIcon_001.png");
	m_mainLayer->addChild(likesIcon);
	likesIcon->setPosition(downloadsIcon->getPosition() + ccp(80.0f, 0.0f));
	likesIcon->setScale(0.6f);

	CCLabelBMFont* lengthLabel = CCLabelBMFont::create(GJGameLevel::lengthKeyToString(m_level->getLevelLength()).c_str(), "bigFont.fnt");
	m_mainLayer->addChild(lengthLabel);
	lengthLabel->setAnchorPoint(ccp(0.0f, 0.5f));
	lengthLabel->setPosition(timeIcon->getPosition() + ccp(9.0f, 0.0f));
	lengthLabel->setScale(0.4f);
	lengthLabel->limitLabelWidth(60.0f, 0.4f, 0.0f);

	CCLabelBMFont* downloadsLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", m_level->getDownloads())->getCString(), "bigFont.fnt");
	m_mainLayer->addChild(downloadsLabel);
	downloadsLabel->setAnchorPoint(ccp(0.0f, 0.5f));
	downloadsLabel->setPosition(downloadsIcon->getPosition() + ccp(8.0f, 0.0f));
	downloadsLabel->setScale(0.4f);

	int likes = m_level->getLikes() - m_level->getDislikes();
	if (likes < 0)
		likesIcon->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("GJ_dislikesIcon_001.png"));
	else
		likesIcon->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("GJ_likesIcon_001.png"));

	CCLabelBMFont* likesLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", likes)->getCString(), "bigFont.fnt");
	m_mainLayer->addChild(likesLabel);
	likesLabel->setAnchorPoint(ccp(0.0f, 0.5f));
	likesLabel->setPosition(likesIcon->getPosition() + ccp(9.0f, 0.0f));
	likesLabel->setScale(0.4f);
	likesIcon->setPosition(likesIcon->getPosition() + ccp(0.0f, 1.0f));

	if (GameStatsManager::sharedState()->hasCompletedLevel(m_level))
	{
		CCSprite* completed = CCSprite::createWithSpriteFrameName("GJ_completesIcon_001.png");
		completed->setAnchorPoint(ccp(0.0f, 0.5f));
		m_mainLayer->addChild(completed);
		completed->setScale(0.8f);
		completed->setPosition(ccp(nameLabel->getPosition().x + nameLabel->getContentSize().width * nameLabel->getScale() + 10.0f, nameLabel->getPosition().y - 1.0f));
	}
	else if (savedLevel && savedLevel->getNormalPercent())
	{
		CCLabelBMFont* percentLabel = CCLabelBMFont::create(CCString::createWithFormat("%i%%", savedLevel->getNormalPercent())->getCString(), "goldFont.fnt");
		m_mainLayer->addChild(percentLabel, 10);
		percentLabel->setScale(0.6f);
		percentLabel->setAnchorPoint(ccp(0.0f, 0.5f));
		percentLabel->setPosition(ccp(nameLabel->getPosition().x + nameLabel->getContentSize().width * nameLabel->getScale() + 10.0f, nameLabel->getPosition().y - 1.0f));
	}

	if (m_level->getOriginalLevel() != 0)
	{
		CCSprite* collabIcon = CCSprite::createWithSpriteFrameName("collaborationIcon_001.png");
		collabIcon->setAnchorPoint(ccp(0.0f, 0.5f));
		m_mainLayer->addChild(collabIcon);
		collabIcon->setPosition(ccp(authorPos.x + authorLabel->getContentSize().width * 0.5f * authorLabel->getScale() + 6.0f, authorPos.y - 1.0f));
	}
}

void LevelCell::loadLocalLevelCell()
{
	CCLabelBMFont* nameLabel = CCLabelBMFont::create(m_level->getLevelName().c_str(), "bigFont.fnt");
	m_mainLayer->addChild(nameLabel);
	nameLabel->setAnchorPoint(ccp(0.0f, 0.5f));
	nameLabel->setScale(1.0f);
	nameLabel->setPosition(ccp(12.0f, m_height * 0.5f + 14.0f));
	if (nameLabel->getContentSize().width > 200.0f)
		nameLabel->setScale(200.0f / nameLabel->getContentSize().width);
	nameLabel->setScale(nameLabel->getScale() > 0.8f ? 0.8f : nameLabel->getScale());

	if (m_level->getLevelRev() > 0)
	{
		CCLabelBMFont* revLabel = CCLabelBMFont::create(CCString::createWithFormat("Rev. %i", m_level->getLevelRev())->getCString(), "goldFont.fnt");
		m_mainLayer->addChild(revLabel);
		revLabel->setAnchorPoint(ccp(0.0f, 0.0f));
		revLabel->setScale(0.4f);
		float nameScale = nameLabel->getScale();
		CCSize nameSize = CCSize(nameLabel->getContentSize());
		revLabel->setPosition(nameLabel->getPosition() + ccp(nameSize.width * nameScale + 10.0f, -(nameSize.height * 0.5f) * nameScale));
	}

	ButtonSprite* viewSprite = ButtonSprite::create("View", 50, 0, 0.6f, false, "bigFont.fnt", "GJ_button_01.png", 30.0f);
	CCMenuItemSpriteExtra* viewBtn = CCMenuItemSpriteExtra::create(viewSprite, nullptr, this, menu_selector(LevelCell::onClick));
	viewBtn->setSizeMult(1.5f);
	CCMenu* menu = CCMenu::create(viewBtn, nullptr);
	m_mainLayer->addChild(menu);
	menu->setPosition(ccp(m_width - viewSprite->getContentSize().width * 0.5f - 9.0f, m_height * 0.5f));

	float iconX = nameLabel->getPosition().x + 9.0f;

	CCSprite* timeIcon = CCSprite::createWithSpriteFrameName("GJ_timeIcon_001.png");
	m_mainLayer->addChild(timeIcon);
	timeIcon->setPosition(ccp(iconX, 20.0f));
	timeIcon->setScale(0.7f);

	CCLabelBMFont* lengthLabel = CCLabelBMFont::create(GJGameLevel::lengthKeyToString(m_level->getLevelLength()).c_str(), "bigFont.fnt");
	m_mainLayer->addChild(lengthLabel);
	lengthLabel->setAnchorPoint(ccp(0.0f, 0.5f));
	lengthLabel->setPosition(timeIcon->getPosition() + ccp(9.0f, 0.0f));
	lengthLabel->setScale(100.0f / lengthLabel->getContentSize().width > 0.4f ? 0.4f : 100.0f / lengthLabel->getContentSize().width);

	CCSprite* noteIcon = CCSprite::createWithSpriteFrameName("GJ_noteIcon_001.png");
	m_mainLayer->addChild(noteIcon);
	noteIcon->setPosition(lengthLabel->getPosition() + ccp(lengthLabel->getScale() * lengthLabel->getContentSize().width + 17.0f, 0.0f));
	noteIcon->setScale(0.7f);

	CCLabelBMFont* songLabel = CCLabelBMFont::create(m_level->getSongName().c_str(), "bigFont.fnt");
	m_mainLayer->addChild(songLabel);
	songLabel->setAnchorPoint(ccp(0.0f, 0.5f));
	songLabel->setPosition(noteIcon->getPosition() + ccp(9.0f, 0.0f));
	songLabel->setScale(100.0f / songLabel->getContentSize().width > 0.4f ? 0.4f : 100.0f / songLabel->getContentSize().width);

	CCSprite* infoIcon = CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png");
	m_mainLayer->addChild(infoIcon);
	infoIcon->setPosition(songLabel->getPosition() + ccp(songLabel->getScale() * songLabel->getContentSize().width + 17.0f, 0.0f));
	infoIcon->setScale(0.7f);

	const char* status;
	if (m_level->getIsUploaded())
		status = "Uploaded";
	else
		status = m_level->getIsVerified() ? "Verified" : "Unverified";
	CCLabelBMFont* statusLabel = CCLabelBMFont::create(status, "bigFont.fnt");
	m_mainLayer->addChild(statusLabel);
	statusLabel->setAnchorPoint(ccp(0.0f, 0.5f));
	statusLabel->setPosition(infoIcon->getPosition() + ccp(9.0f, 0.0f));
	statusLabel->setScale(60.0f / statusLabel->getContentSize().width > 0.4f ? 0.4f : 60.0f / statusLabel->getContentSize().width);
}

void LevelCell::onClick(CCObject* sender)
{
	if (m_level->getGameVersion() > 20)
	{
		FLAlertLayer::create(nullptr, "Unavailable", "Please update your application to download this level.", "Close", nullptr)->show();
		return;
	}
	GameLevelManager::sharedState()->gotoLevelPage(m_level);
}

// 2.011
void LevelCell::onViewProfile(CCObject* sender)
{
	if (m_level->getAccountID() > 0)
		ProfilePage::create(m_level->getAccountID(), false)->show();
}


void LevelCell::updateBGColor(int index)
{
	if (index & 1)
		m_backgroundLayer->setColor(ccc3(194, 114, 62));
	else
		m_backgroundLayer->setColor(ccc3(161, 88, 44));
	m_backgroundLayer->setOpacity(255);
}
