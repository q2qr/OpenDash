#include "LevelInfoLayer.h"
#include "AppDelegate.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "PlayLayer.h"
#include "GameManager.h"
#include "GameSoundManager.h"
#include "GameStatsManager.h"
#include "GameToolbox.h"
#include "LoadingCircle.h"
#include "LevelFeatureLayer.h"
#include "InfoLayer.h"
#include "LikeItemLayer.h"
#include "RateLevelLayer.h"
#include "RateStarsLayer.h"
#include "EditLevelLayer.h"
#include "CustomSongWidget.h"
#include "SongInfoObject.h"
#include "LevelTools.h"
#include "PlatformToolbox.h"
#include "MusicDownloadManager.h"
#include "GJAccountManager.h"
#include "support/zip_support/ZipUtils.h"
#include "ProfilePage.h"
USING_NS_CC;

// inlined into create in the binary
LevelInfoLayer::LevelInfoLayer()
{
	m_isBusy = false;
	m_playMenu = nullptr;
	m_level = nullptr;
	m_coinSprites = nullptr;
	m_rateBtn = nullptr;
	m_likeBtn = nullptr;
	m_starRateBtn = nullptr;
	unk_0x150 = nullptr;
	m_lengthLabel = nullptr;
	m_downloadsLabel = nullptr;
	m_likesLabel = nullptr;
	m_cloneBtn = nullptr;
	unk_0x164 = nullptr;
	m_likesIcon = nullptr;
	m_levelType = 0;
	m_isUpdating = false;
	m_loadingCircle = nullptr;
	m_difficultySprite = nullptr;
	m_starsIcon = nullptr;
	m_starsLabel = nullptr;
	m_featuredSprite = nullptr;
}

LevelInfoLayer::~LevelInfoLayer()
{
	CC_SAFE_RELEASE(m_level);
	CC_SAFE_RELEASE(m_loadingCircle);
	CC_SAFE_RELEASE(m_coinSprites);

	GameLevelManager* glm = GameLevelManager::sharedState();
	if (glm->getDlDelegate() && glm->getDlDelegate() == this)
		GameLevelManager::sharedState()->setDlDelegate(nullptr);
	if (GameLevelManager::sharedState()->getUpdateDelegate() && GameLevelManager::sharedState()->getUpdateDelegate() == this)
		GameLevelManager::sharedState()->setUpdateDelegate(nullptr);
}

LevelInfoLayer* LevelInfoLayer::create(GJGameLevel* level)
{
	LevelInfoLayer* pRet = new LevelInfoLayer();
	if (pRet && pRet->init(level))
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

CCScene* LevelInfoLayer::scene(GJGameLevel* level)
{
	CCScene* scene = CCScene::create();
	AppDelegate::get()->setScenePointer(scene);
	scene->addChild(LevelInfoLayer::create(level));
	return scene;
}

bool LevelInfoLayer::init(GJGameLevel* level)
{
	if (!CCLayer::init())
		return false;

	m_level = level;
	m_level->retain();
	m_coinSprites = CCArray::create(); // user coin sprites, rebuilt in updateLabelValues

	m_coinSprites->retain();
	m_level->setIsHidden(false);
	m_levelType = (int)level->getLevelType();
	GameManager::sharedState()->setLastLevelID(m_level->getLevelID());

	m_loadingCircle = LoadingCircle::create();
	m_loadingCircle->setTargetScene(this);
	m_loadingCircle->setDarkOverlay(false);
	m_loadingCircle->retain();
	m_loadingCircle->show();
	m_loadingCircle->setVisible(false);

	setKeypadEnabled(true);
	setKeyboardEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_playMenu = CCMenu::create();
	addChild(m_playMenu, 3);

	CCMenu* sideMenu = CCMenu::create();
	addChild(sideMenu, 2);

	CCSprite* bg = CCSprite::create("GJ_gradientBG.png");
	bg->setAnchorPoint(ccp(0, 0));
	addChild(bg, -2);
	bg->setScaleX((winSize.width + 10.0f) / bg->getTextureRect().size.width);
	bg->setScaleY((winSize.height + 10.0f) / bg->getTextureRect().size.height);
	bg->setPosition(ccp(-5, -5));
	bg->setColor(ccc3(0, 102, 255));

	CCSprite* sideArtL = CCSprite::createWithSpriteFrameName("GJ_sideArt_001.png");
	sideArtL->setAnchorPoint(ccp(0, 0));
	sideArtL->setPosition(ccp(CCDirector::sharedDirector()->getScreenLeft() - 1.0f, CCDirector::sharedDirector()->getScreenBottom() - 1.0f));
	addChild(sideArtL, 1);

	CCSprite* sideArtR = CCSprite::createWithSpriteFrameName("GJ_sideArt_001.png");
	sideArtR->setAnchorPoint(ccp(1, 0));
	sideArtR->setPosition(ccp(CCDirector::sharedDirector()->getScreenRight() + 1.0f, CCDirector::sharedDirector()->getScreenBottom() - 1.0f));
	sideArtR->setFlipX(true);
	addChild(sideArtR, 1);

	CCLabelBMFont* nameLabel = CCLabelBMFont::create(m_level->getLevelName().c_str(), "bigFont.fnt");
	addChild(nameLabel, 20);
	nameLabel->setPosition(ccp(winSize.width * 0.5f, CCDirector::sharedDirector()->getScreenTop() - 17.0f));
	nameLabel->limitLabelWidth(300.0f, 0.8f, 0.0f);

	int accountID = m_level->getAccountID();
	if (accountID == 0)
		accountID = GameLevelManager::sharedState()->accountIDForUserID(m_level->getUserID());
	CCLabelBMFont* creatorLabel = CCLabelBMFont::create(CCString::createWithFormat("By %s", m_level->getUserName().c_str())->getCString(), "goldFont.fnt");
	CCPoint creatorPos = ccp(winSize.width * 0.5f, nameLabel->getPosition().y - 26.0f);
	creatorLabel->limitLabelWidth(300.0f, 0.8f, 0.0f);
	CCMenuItemSpriteExtra* creatorBtn = CCMenuItemSpriteExtra::create(creatorLabel, nullptr, this, menu_selector(LevelInfoLayer::onViewProfile));
	sideMenu->addChild(creatorBtn);
	creatorBtn->setPosition(sideMenu->convertToNodeSpace(creatorPos));
	if (accountID == 0)
	{
		creatorLabel->setColor(ccc3(90, 255, 255));
		creatorBtn->setEnabled(false);
	}

	if (level->getOriginalLevel() != 0)
	{
		CCSprite* collabIcon = CCSprite::createWithSpriteFrameName("collaborationIcon_001.png");
		collabIcon->setAnchorPoint(ccp(0.0f, 0.5f));
		addChild(collabIcon);
		collabIcon->setPosition(ccp(creatorPos.x + creatorLabel->getContentSize().width * creatorLabel->getScale() * 0.5f + 6.0f, creatorPos.y - 1.0f));
	}
	else if (accountID > 0 && !GameManager::sharedState()->getGameVariable("0047"))
	{
		CCSprite* viewProfileTxt = CCSprite::createWithSpriteFrameName("GJ_viewProfileTxt_001.png");
		addChild(viewProfileTxt, 2);
		viewProfileTxt->setPosition(creatorPos + ccp(creatorLabel->getContentSize().width * 0.5f * creatorLabel->getScale() + 48.0f, -1.0f));
	}

	CCSprite* playSprite = CCSprite::createWithSpriteFrameName("GJ_playBtn2_001.png");
	CCMenuItemSpriteExtra* playBtn = CCMenuItemSpriteExtra::create(playSprite, nullptr, this, menu_selector(LevelInfoLayer::onPlay));
	m_playMenu->addChild(playBtn);
	CCPoint playPos = ccp(winSize.width * 0.5f, winSize.height * 0.5f + 51.0f);
	playBtn->setPosition(m_playMenu->convertToNodeSpace(playPos));
	m_loadingCircle->getCircle()->setPosition(playPos);

	if (m_level->getLevelType() == GJLevelType::SearchResult)
	{
		downloadLevel();
	}
	else if (m_level->getLevelString() == "" && GameLevelManager::sharedState()->getLastSearchType() != SearchType::SavedLevels)
	{
		downloadLevel();
	}
	else if (m_level->getLevelString().compare("") == 0)
	{
		m_isUpdating = true;
		m_playMenu->setVisible(false);
		m_loadingCircle->setVisible(true);
		GameLevelManager::sharedState()->setUpdateDelegate(this);
		int version = m_level->getLevelVersion();
		m_level->setLevelVersion(-1);
		GameLevelManager::sharedState()->updateLevel(m_level);
		level->setLevelVersion(version);
	}

	setupLevelInfo();
	setupProgressBars();

	CCMenuItemSpriteExtra* deleteBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_deleteBtn_001.png"), nullptr, this, menu_selector(LevelInfoLayer::confirmDelete));
	sideMenu->addChild(deleteBtn);
	deleteBtn->setPosition(sideMenu->convertToNodeSpace(ccp(CCDirector::sharedDirector()->getScreenRight() - 30.0f, CCDirector::sharedDirector()->getScreenTop() - 30.0f)));

	CCMenuItemSpriteExtra* updateBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_updateBtn_001.png"), nullptr, this, menu_selector(LevelInfoLayer::onUpdate));
	sideMenu->addChild(updateBtn);
	updateBtn->setPosition(deleteBtn->getPosition() + ccp(0, -50));

	CCMenuItemSpriteExtra* infoBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_infoBtn_001.png"), nullptr, this, menu_selector(LevelInfoLayer::onInfo));
	sideMenu->addChild(infoBtn);
	infoBtn->setPosition(updateBtn->getPosition() + ccp(0, -50));
	CCPoint lastPos = infoBtn->getPosition();

	m_likeBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_like2Btn_001.png"), nullptr, this, menu_selector(LevelInfoLayer::onLike));
	sideMenu->addChild(m_likeBtn);
	m_likeBtn->setPosition(lastPos + ccp(0, -50));
	lastPos = m_likeBtn->getPosition();

	if (m_level->getStars() == 0)
	{
		m_starRateBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_starBtn_001.png"), nullptr, this, menu_selector(LevelInfoLayer::onRateStars));
		sideMenu->addChild(m_starRateBtn);
		m_starRateBtn->setPosition(lastPos + ccp(0, -50));
		lastPos = m_starRateBtn->getPosition();
	}

	if (GameManager::sharedState()->getHasRatingPower())
	{
		CCSprite* modStarSprite = CCSprite::createWithSpriteFrameName("GJ_starBtn_001.png");
		modStarSprite->setColor(ccc3(255, 255, 0));
		CCMenuItemSpriteExtra* modStarBtn = CCMenuItemSpriteExtra::create(modStarSprite, nullptr, this, menu_selector(LevelInfoLayer::onRateStarsMod));
		sideMenu->addChild(modStarBtn);
		modStarBtn->setPosition(lastPos + ccp(0, -50));
	}

	updateSideButtons();

	lastPos = sideMenu->convertToNodeSpace(ccp(CCDirector::sharedDirector()->getScreenLeft() + 30.0f, winSize.height * 0.5f + 50.0f + 25.0f));
	bool isOwner = GameManager::sharedState()->getPlayerUserID() == m_level->getUserID();
	if (!isOwner && GJAccountManager::sharedState()->getAccountID() != 0)
		isOwner = GJAccountManager::sharedState()->getAccountID() == m_level->getAccountID();
	if (isOwner)
	{
		CCMenuItemSpriteExtra* ownerDeleteBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_deleteServerBtn_001.png"), nullptr, this, menu_selector(LevelInfoLayer::confirmOwnerDelete));
		sideMenu->addChild(ownerDeleteBtn);
		ownerDeleteBtn->setPosition(lastPos + ccp(0, -50));
		lastPos = ownerDeleteBtn->getPosition();

		CCMenuItemSpriteExtra* cloneBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_duplicateBtn_001.png"), nullptr, this, menu_selector(LevelInfoLayer::confirmClone));
		sideMenu->addChild(cloneBtn);
		cloneBtn->setPosition(lastPos + ccp(0, -50));
		lastPos = cloneBtn->getPosition();
	}
	else
	{
		const char* frame = level->getPassword() == 1 ? "GJ_duplicateBtn_001.png" : "GJ_duplicateLockedBtn_001.png";
		m_cloneBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName(frame), nullptr, this, menu_selector(LevelInfoLayer::tryCloneLevel));
		sideMenu->addChild(m_cloneBtn);
		m_cloneBtn->setPosition(lastPos + ccp(0, -50));
		lastPos = m_cloneBtn->getPosition();
		m_cloneBtn->setVisible(m_level->getPassword() != 0);
	}

	CCMenuItemSpriteExtra* backBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png"), nullptr, this, menu_selector(LevelInfoLayer::onBack));
	backBtn->setSizeMult(2.0f);
	CCMenu* backMenu = CCMenu::create(backBtn, NULL);
	addChild(backMenu, 1);
	backMenu->setPosition(ccp(CCDirector::sharedDirector()->getScreenLeft() + 24.0f, CCDirector::sharedDirector()->getScreenTop() - 23.0f));

	if (GameStatsManager::sharedState()->hasCompletedLevel(m_level))
	{
		if (m_level->getDemon())
			GameStatsManager::sharedState()->completedDemonLevel(m_level);
		if (m_level->getStars() > 0)
			GameStatsManager::sharedState()->completedStarLevel(m_level);
	}

	CCMenu* infoMenu = CCMenu::create();
	addChild(infoMenu, 2);
	CCMenuItemSpriteExtra* levelInfoBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png"), nullptr, this, menu_selector(LevelInfoLayer::onLevelInfo));
	levelInfoBtn->setSizeMult(2.0f);
	infoMenu->addChild(levelInfoBtn);
	infoMenu->setPosition(ccp(CCDirector::sharedDirector()->getScreenLeft() + 30.0f, CCDirector::sharedDirector()->getScreenBottom() + 30.0f));

	SongInfoObject* song;
	bool isRobtopSong;
	if (m_level->getSongID() != 0)
	{
		song = SongInfoObject::create(m_level->getSongID());
		isRobtopSong = false;
	}
	else
	{
		song = LevelTools::getSongObject(m_level->getAudioTrack());
		isRobtopSong = true;
	}
	CustomSongWidget* songWidget = CustomSongWidget::create(song, nullptr, false, false, true, isRobtopSong, false);
	addChild(songWidget);
	songWidget->setPosition(ccp(winSize.width * 0.5f, CCDirector::sharedDirector()->getScreenBottom() + 45.0f));
	if (song->getIsUnloaded())
		songWidget->onGetSongInfo(nullptr);

	if (PlatformToolbox::isControllerConnected())
	{
		GameToolbox::addBackButton(this, backBtn);
		CCSprite* startSprite = CCSprite::createWithSpriteFrameName("controllerBtn_Start_001.png");
		playSprite->addChild(startSprite);
		startSprite->setPosition(ccp(playSprite->getContentSize().width * 0.5f, playSprite->getContentSize().height * 0.5f - 40.0f));
	}

	return true;
}

void LevelInfoLayer::setupLevelInfo()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCSprite* timeIcon = CCSprite::createWithSpriteFrameName("GJ_timeIcon_001.png");
	CCSprite* downloadsIcon = CCSprite::createWithSpriteFrameName("GJ_downloadsIcon_001.png");
	m_likesIcon = CCSprite::createWithSpriteFrameName("GJ_likesIcon_001.png");

	m_lengthLabel = CCLabelBMFont::create(" ", "bigFont.fnt");
	m_lengthLabel->setScale(0.5f);
	m_lengthLabel->setAnchorPoint(ccp(0, 0.5f));

	m_downloadsLabel = CCLabelBMFont::create(" ", "bigFont.fnt");
	m_downloadsLabel->setScale(0.5f);
	m_downloadsLabel->setAnchorPoint(ccp(0, 0.5f));

	m_likesLabel = CCLabelBMFont::create(" ", "bigFont.fnt");
	m_likesLabel->setScale(0.5f);
	m_likesLabel->setAnchorPoint(ccp(0, 0.5f));

	addChild(timeIcon);
	addChild(downloadsIcon);
	addChild(m_likesIcon);
	addChild(m_downloadsLabel);
	addChild(m_lengthLabel);
	addChild(m_likesLabel);

	float iconX = winSize.width * 0.5f + 80.0f;
	float labelX = iconX + 33.0f;
	float y = winSize.height * 0.5f + 51.0f;

	downloadsIcon->setAnchorPoint(ccp(0, 0.5f));
	downloadsIcon->setPosition(ccp(iconX, y + 30.0f));
	m_downloadsLabel->setPosition(ccp(labelX, downloadsIcon->getPosition().y));

	m_likesIcon->setAnchorPoint(ccp(0, 0.5f));
	m_likesIcon->setPosition(ccp(iconX, y + 1.0f));
	m_likesLabel->setPosition(ccp(labelX, m_likesIcon->getPosition().y));

	timeIcon->setAnchorPoint(ccp(0, 0.5f));
	timeIcon->setPosition(ccp(iconX, y - 30.0f));
	m_lengthLabel->setPosition(ccp(labelX, timeIcon->getPosition().y));

	m_difficultySprite = CCSprite::createWithSpriteFrameName("difficulty_01_btn_001.png");
	m_difficultySprite->setPosition(ccp(winSize.width * 0.5f - 100.0f, y + 5.0f));
	addChild(m_difficultySprite, 2);

	m_featuredSprite = CCSprite::createWithSpriteFrameName("GJ_featuredCoin_001.png");
	addChild(m_featuredSprite, 1);
	m_featuredSprite->setPosition(m_difficultySprite->getPosition());

	m_starsIcon = CCSprite::createWithSpriteFrameName("star_small01_001.png");
	addChild(m_starsIcon);
	m_starsIcon->setPosition(m_difficultySprite->getPosition() + ccp(8, -30));

	m_starsLabel = CCLabelBMFont::create("0", "bigFont.fnt");
	addChild(m_starsLabel);
	m_starsLabel->setAnchorPoint(ccp(1.0f, 0.5f));
	m_starsLabel->setPosition(m_starsIcon->getPosition() + ccp(-8, 0));
	m_starsLabel->setScale(0.4f);

	updateLabelValues();
}

void LevelInfoLayer::updateLabelValues()
{
	m_lengthLabel->setString(GJGameLevel::lengthKeyToString(m_level->getLevelLength()).c_str());
	m_downloadsLabel->setString(CCString::createWithFormat("%i", m_level->getDownloads())->getCString());

	int likes = m_level->getLikes() - m_level->getDislikes();
	m_likesLabel->setString(CCString::createWithFormat("%i", likes)->getCString());
	const char* likesFrame = likes < 0 ? "GJ_dislikesIcon_001.png" : "GJ_likesIcon_001.png";
	m_likesIcon->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(likesFrame));

	if (GameManager::sharedState()->getPlayerUserID() == m_level->getUserID()) {
		// 2.011: creator03 at 50 likes, creator02 for a rated level
		if (likes > 49) {
			GameManager::sharedState()->reportAchievementWithID("geometry.ach.creator03", 100, false);
			if (likes > 99)
				GameManager::sharedState()->reportAchievementWithID("geometry.ach.creator01", 100, false);
		}
		if (m_level->getStars() > 0)
			GameManager::sharedState()->reportAchievementWithID("geometry.ach.creator02", 100, false);
	}

	m_lengthLabel->limitLabelWidth(70.0f, 0.5f, 0.0f);
	m_downloadsLabel->limitLabelWidth(70.0f, 0.5f, 0.0f);
	m_likesLabel->limitLabelWidth(70.0f, 0.5f, 0.0f);

	int difficulty = m_level->getAverageDifficulty();
	if (m_level->getDemon())
		difficulty = 6;
	const char* diffFrame = CCString::createWithFormat("difficulty_%02d_btn_001.png", difficulty)->getCString();
	if (m_level->getAutoLevel())
		diffFrame = "difficulty_auto_btn_001.png";
	m_difficultySprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(diffFrame));

	m_starsLabel->setString(CCString::createWithFormat("%i", m_level->getStars())->getCString());
	if (GameStatsManager::sharedState()->hasCompletedStarLevel(m_level))
		m_starsLabel->setColor(ccc3(255, 255, 50));

	if (m_level->getStars() > 0)
	{
		m_starsLabel->setVisible(true);
		m_starsIcon->setVisible(true);
	}
	else
	{
		m_starsLabel->setVisible(false);
		m_starsIcon->setVisible(false);
	}

	m_featuredSprite->setVisible(m_level->getFeatured() > 0);

	// 2.011: user coins under the difficulty face
	for (unsigned int i = 0; i < m_coinSprites->count(); i++)
		((CCNode*)m_coinSprites->objectAtIndex(i))->removeFromParent();
	m_coinSprites->removeAllObjects();

	if (m_level->getCoins() <= 0)
		return;

	float y = m_level->getStars() > 0 ? -45.5f : -31.5f;
	int verified = m_level->getCoinsVerified();
	for (int i = 0; i < m_level->getCoins(); i++) {
		if (i == 3)
			return;

		float x;
		if (i == 1)
			x = m_level->getCoins() == 2 ? 5.0f : 0.0f;
		else if (i == 2)
			x = 10.0f;
		else if (i == 0)
			x = m_level->getCoins() == 2 ? -5.0f : (m_level->getCoins() > 2 ? -10.0f : 0.0f);
		else
			x = 0.0f;

		std::string key = m_level->getCoinKey(i + 1);
		bool collected = GameStatsManager::sharedState()->hasUserCoin(key.c_str())
			|| GameStatsManager::sharedState()->hasPendingUserCoin(key.c_str());

		CCSprite* coin = CCSprite::createWithSpriteFrameName("usercoin_small01_001.png");
		addChild(coin);
		coin->setPosition(m_difficultySprite->getPosition() + CCPoint(x, y));
		m_coinSprites->addObject(coin);

		if (verified) {
			if (!collected)
				coin->setColor(ccc3(165, 165, 165));
		}
		else {
			coin->setColor(collected ? ccc3(255, 175, 75) : ccc3(165, 113, 48));
		}
	}
}


void LevelInfoLayer::setupProgressBars()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCSprite* normalBar = CCSprite::create("GJ_progressBar_001.png");
	normalBar->setColor(ccc3(0, 0, 0));
	normalBar->setOpacity(125);
	normalBar->setScale(0.7f);
	addChild(normalBar, 3);
	normalBar->setPosition(ccp(winSize.width * 0.5f, CCDirector::sharedDirector()->getScreenBottom() + 136.0f));

	CCSprite* normalFill = CCSprite::create("GJ_progressBar_001.png");
	normalFill->setScaleX(0.992f);
	normalFill->setScaleY(0.86f);
	normalFill->setColor(ccGREEN);
	float width = normalFill->getTextureRect().size.width;
	float offset = width - width * 0.992f;
	normalBar->addChild(normalFill, 1);
	normalFill->setAnchorPoint(ccp(0, 0.5f));
	normalFill->setPosition(ccp(offset * 0.5f, normalBar->getContentSize().height * 0.5f));
	width = normalFill->getTextureRect().size.width;
	normalFill->setTextureRect(CCRect(0, 0, MIN(width, m_level->getNormalPercent() / 100.0f * width), normalFill->getTextureRect().size.height));

	CCSprite* practiceBar = CCSprite::create("GJ_progressBar_001.png");
	practiceBar->setColor(ccc3(0, 0, 0));
	practiceBar->setOpacity(125);
	practiceBar->setScale(0.7f);
	addChild(practiceBar, 3);
	practiceBar->setPosition(normalBar->getPosition() + ccp(0, -32));

	CCSprite* practiceFill = CCSprite::create("GJ_progressBar_001.png");
	practiceFill->setScaleX(0.992f);
	practiceFill->setScaleY(0.86f);
	practiceFill->setColor(ccc3(0, 255, 255));
	practiceBar->addChild(practiceFill, 1);
	practiceFill->setAnchorPoint(ccp(0, 0.5f));
	practiceFill->setPosition(normalFill->getPosition());
	width = practiceFill->getTextureRect().size.width;
	practiceFill->setTextureRect(CCRect(0, 0, MIN(width, m_level->getPracticePercent() / 100.0f * width), practiceFill->getTextureRect().size.height));

	CCLabelBMFont* normalPercent = CCLabelBMFont::create(CCString::createWithFormat("%i%%", m_level->getNormalPercent())->getCString(), "bigFont.fnt");
	normalPercent->setPosition(normalBar->getPosition());
	normalPercent->setScale(0.4f);
	addChild(normalPercent, 4);

	CCLabelBMFont* practicePercent = CCLabelBMFont::create(CCString::createWithFormat("%i%%", m_level->getPracticePercent())->getCString(), "bigFont.fnt");
	practicePercent->setPosition(practiceBar->getPosition());
	practicePercent->setScale(0.4f);
	addChild(practicePercent, 4);

	CCLabelBMFont* normalTitle = CCLabelBMFont::create("Normal Mode", "bigFont.fnt");
	normalTitle->setPosition(normalBar->getPosition() + ccp(0, 15));
	normalTitle->setScale(0.4f);
	addChild(normalTitle, 4);

	CCLabelBMFont* practiceTitle = CCLabelBMFont::create("Practice Mode", "bigFont.fnt");
	practiceTitle->setPosition(practiceBar->getPosition() + ccp(0, 15));
	practiceTitle->setScale(0.4f);
	addChild(practiceTitle, 4);
}

void LevelInfoLayer::updateSideButtons()
{
	int levelID = m_level->getLevelID();
	if (GameLevelManager::sharedState()->hasLikedLevel(levelID) || GameLevelManager::sharedState()->hasLikedItemFullCheck(LikeItemType::Level, m_level->getLevelID(), 0))
	{
		m_likeBtn->setEnabled(false);
		static_cast<CCSprite*>(m_likeBtn->getNormalImage())->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("GJ_like2Btn2_001.png"));
	}
	if (m_rateBtn && GameLevelManager::sharedState()->hasRatedLevel(m_level->getLevelID()))
	{
		m_rateBtn->setEnabled(false);
		static_cast<CCSprite*>(m_rateBtn->getNormalImage())->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("GJ_rateDiffBtn2_001.png"));
	}
	if (m_starRateBtn && GameLevelManager::sharedState()->hasRatedLevelStars(m_level->getLevelID()))
	{
		m_starRateBtn->setEnabled(false);
		static_cast<CCSprite*>(m_starRateBtn->getNormalImage())->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("GJ_starBtn2_001.png"));
	}
}

void LevelInfoLayer::incrementLikes()
{
	m_level->setLikes(m_level->getLikes() + 1);
	updateLabelValues();
}

void LevelInfoLayer::incrementDislikes()
{
	m_level->setDislikes(m_level->getDislikes() + 1);
	updateLabelValues();
}

void LevelInfoLayer::likedItem(LikeItemType type, int itemID, bool like)
{
	if (itemID != m_level->getLevelID())
		return;
	updateSideButtons();
	if (like)
		incrementLikes();
	else
		incrementDislikes();
}

void LevelInfoLayer::rateLevelClosed()
{
	updateSideButtons();
}

bool LevelInfoLayer::shouldDownloadLevel()
{
	if (m_level->getLevelType() == GJLevelType::SearchResult)
		return true;
	// 1.93: the levelIsValid() check is gone
	return m_level->getLevelString() == "";
}

void LevelInfoLayer::downloadLevel()
{
	m_playMenu->setVisible(false);
	m_loadingCircle->setVisible(true);
	GameLevelManager::sharedState()->saveLevel(m_level);
	GameLevelManager::sharedState()->downloadLevel(m_level->getLevelID());
	GameLevelManager::sharedState()->setDlDelegate(this);
}

void LevelInfoLayer::levelDownloadFinished(GJGameLevel* level)
{
	if (m_level && m_level->getLevelID() != level->getLevelID())
		return;

	m_loadingCircle->setVisible(false);
	if (m_level)
		m_level->release();
	m_level = level;
	m_level->retain();
	m_playMenu->setVisible(true);
	updateLabelValues();
	if (m_cloneBtn)
		m_cloneBtn->setVisible(m_level->getPassword() != 0);
}

void LevelInfoLayer::levelDownloadFailed(int levelID)
{
	m_loadingCircle->setVisible(false);
	FLAlertLayer* alert = FLAlertLayer::create(nullptr, "Error", "Level download failed, please try again later.", "OK", nullptr, 300.0f);
	alert->setTargetScene(AppDelegate::get()->getScenePointer());
	alert->show();
}

void LevelInfoLayer::showUpdateAlert(UpdateResponse response)
{
	const char* text;
	switch (response)
	{
	case UpdateResponse::UpToDate:
		text = "Level is up to date.";
		break;
	case UpdateResponse::GameVersionOutOfDate:
		text = "Update your application to update this level.";
		break;
	case UpdateResponse::UpdateSuccess:
		text = "Level has been updated to the latest version.";
		break;
	default:
		return;
	}
	FLAlertLayer::create(nullptr, "Update", text, "OK", nullptr, 300.0f)->show();
}

void LevelInfoLayer::levelUpdateFinished(GJGameLevel* level, UpdateResponse response)
{
	if (m_level && m_level->getLevelID() != level->getLevelID())
		return;

	if (!m_isUpdating)
		showUpdateAlert(response);
	levelDownloadFinished(level);
	m_isUpdating = false;
}

void LevelInfoLayer::levelUpdateFailed(int levelID)
{
	FLAlertLayer* alert = FLAlertLayer::create(nullptr, "Error", "Level update failed, please try again later.", "OK", nullptr, 300.0f);
	alert->setTargetScene(AppDelegate::get()->getScenePointer());
	alert->show();
	m_loadingCircle->setVisible(false);
}

void LevelInfoLayer::levelDeleteFinished(int levelID)
{
	if (levelID != m_level->getLevelID())
		return;
	FLAlertLayer::create(nullptr, "Level Deleted", "The level has been removed from the server.", "OK", nullptr, 300.0f)->show();
	m_loadingCircle->setVisible(false);
}

void LevelInfoLayer::levelDeleteFailed(int levelID)
{
	if (levelID != m_level->getLevelID())
		return;
	FLAlertLayer::create(nullptr, "Error", "Level delete failed, please try again later.", "OK", nullptr, 300.0f)->show();
	m_loadingCircle->setVisible(false);
}

void LevelInfoLayer::onPlay(CCObject* sender)
{
	if (shouldDownloadLevel())
	{
		downloadLevel();
		return;
	}
	if (m_level->getSongID() != 0 && !m_level->getShowedSongWarning()
		&& !MusicDownloadManager::sharedState()->isSongDownloaded(m_level->getSongID()))
	{
		showSongWarning();
		return;
	}
	if (m_isBusy)
		return;

	setKeypadEnabled(false);
	m_isBusy = true;
	GameSoundManager::sharedManager()->stopBackgroundMusic();
	GameSoundManager::sharedManager()->playEffect("playSound_01.ogg", 1.0f, 0.0f, 0.3f);
	runAction(CCSequence::create(CCDelayTime::create(0.0f), CCCallFunc::create(this, callfunc_selector(LevelInfoLayer::playStep2)), NULL));
}

void LevelInfoLayer::playStep2()
{
	GameSoundManager::sharedManager()->playBackgroundMusic(m_level->getAudioFileName(), false, true);
	runAction(CCSequence::create(CCDelayTime::create(0.0f), CCCallFunc::create(this, callfunc_selector(LevelInfoLayer::playStep3)), NULL));
}

void LevelInfoLayer::playStep3()
{
	GameManager::sharedState()->setLastScene(LastGameScene::unk3);
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, PlayLayer::scene(m_level)));
}

void LevelInfoLayer::showSongWarning()
{
	FLAlertLayer* alert = FLAlertLayer::create(this, "No Song",
		"This level uses a <cl>custom song</c> that has not been <cg>downloaded</c> yet.\nDo you want to play without music?\n<cy>Download by using the bar below</c>",
		"Cancel", "Play", 300.0f);
	alert->setTag(9);
	alert->show();
}

void LevelInfoLayer::keyDown(enumKeyCodes key)
{
	// 0x20 = Space, 0x3ed = the controller Start button init() shows a hint for
	if ((key == 0x20 || key == 0x3ed) && m_playMenu->isVisible())
		onPlay(nullptr);
	else
		CCLayer::keyDown(key);
}

void LevelInfoLayer::onPlayReplay(CCObject* sender)
{
	if (shouldDownloadLevel())
	{
		downloadLevel();
		return;
	}

	GameSoundManager::sharedManager()->stopBackgroundMusic();
	GameSoundManager::sharedManager()->playEffect("playSound_01.ogg", 1.0f, 0.0f, 0.3f);
	GameManager::sharedState()->setLastScene(LastGameScene::unk3);
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, PlayLayer::scene(m_level)));
	GameManager::sharedState()->getPlayLayer()->setPlaybackMode(true);
	if (m_level->getGameVersion() > 19)
		GameManager::sharedState()->getPlayLayer()->setupReplay(ZipUtils::decompressString(m_level->getRecordString(), false, 11));
	else
		GameManager::sharedState()->getPlayLayer()->setupReplay(m_level->getRecordString());
}

void LevelInfoLayer::onBack(CCObject* sender)
{
	setKeypadEnabled(false);
	GameManager::sharedState()->safePopScene();
}

void LevelInfoLayer::keyBackClicked()
{
	onBack(nullptr);
}

void LevelInfoLayer::onUpdate(CCObject* sender)
{
	if (shouldDownloadLevel())
	{
		downloadLevel();
	}
	else if (GameLevelManager::sharedState()->isUpdateValid(m_level->getLevelID()))
	{
		showUpdateAlert(UpdateResponse::UpToDate);
	}
	else
	{
		GameLevelManager::sharedState()->setUpdateDelegate(this);
		GameLevelManager::sharedState()->updateLevel(m_level);
	}
}

void LevelInfoLayer::onInfo(CCObject* sender)
{
	InfoLayer::create(m_level)->show();
}

void LevelInfoLayer::onLevelInfo(CCObject* sender)
{
	const char* text = CCString::createWithFormat("<cy>%s</c>\n<cg>Total Attempts</c>: %i\n<cl>Total Jumps</c>: %i\n<cp>Normal</c>: %i%%\n<co>Practice</c>: %i%%",
		m_level->getLevelName().c_str(), m_level->getAttempts(), m_level->getJumps(), m_level->getNormalPercent(), m_level->getPracticePercent())->getCString();
	FLAlertLayer::create(nullptr, "Level Stats", text, "OK", nullptr, 300.0f)->show();
}

void LevelInfoLayer::onLike(CCObject* sender)
{
	LikeItemLayer* layer = LikeItemLayer::create(LikeItemType::Level, m_level->getLevelID(), 0);
	layer->setDelegate(this); // 0x1ef1d1
	layer->show();
}

void LevelInfoLayer::onRate(CCObject* sender)
{
	if (GameManager::sharedState()->getShowedRateDiffDialog())
	{
		RateLevelLayer* layer = RateLevelLayer::create(m_level->getLevelID()); // 0x1ef7bd
		layer->setDelegate(this); // 0x1ef7cd
		layer->show();
	}
	else
	{
		GameManager::sharedState()->setShowedRateDiffDialog(true);
		FLAlertLayer* alert = FLAlertLayer::create(this, "Rate Difficulty",
			"Please <cg>rate</c> the <cl>difficulty</c> as fairly as possible. \n<cy>(Demon and Auto levels are manually verified before accepted)</c>",
			"OK", nullptr, 300.0f);
		alert->setTag(7);
		alert->show();
	}
}

void LevelInfoLayer::onRateStars(CCObject* sender)
{
	if (GameManager::sharedState()->getShowedRateStarDialog())
	{
		RateStarsLayer* layer = RateStarsLayer::create(m_level->getLevelID(), false);
		layer->setDelegate(this);
		layer->show();
	}
	else
	{
		GameManager::sharedState()->setShowedRateStarDialog(true);
		FLAlertLayer* alert = FLAlertLayer::create(this, "Star rating guide",
			"Auto: 1 Star\n<cl>Easy</c>: 1-2 Stars\n<cg>Normal</c>: 2-3 Stars\n<cy>Hard</c>: 3-5 Stars\n<co>Harder</c>: 5-7 Stars\n<cr>Insane</c>: 7-9 Stars\n<cp>Demon</c>: 10 Stars\n<cy>(All star values are manually verified before accepted)</c>",
			"OK", nullptr, 300.0f);
		alert->setTag(8);
		alert->show();
	}
}

void LevelInfoLayer::onRateStarsMod(CCObject* sender)
{
	RateStarsLayer::create(m_level->getLevelID(), true)->show();
}

void LevelInfoLayer::onViewProfile(CCObject* sender)
{
	if (m_level->getAccountID() > 0)
	{
		GameManager::sharedState()->setGameVariable("0047", true);
		ProfilePage::create(m_level->getAccountID(), false)->show();
	}
}

void LevelInfoLayer::onFeatured(CCObject* sender)
{
	LevelFeatureLayer::create(m_level->getLevelID())->show();
}

void LevelInfoLayer::tryCloneLevel(CCObject* sender)
{
	if (m_level->getPassword() == 1)
	{
		confirmClone(nullptr);
	}
	else if (m_level->getFailedPasswordAttempts() > 4)
	{
		FLAlertLayer::create(nullptr, "Error", "Too many failed attempts!", "OK", nullptr, 300.0f)->show();
	}
	else
	{
		NumberInputLayer* layer = NumberInputLayer::create(); // 0x1ef8bf
		layer->setMaxNumbers(6);
		layer->setDelegate(this);
		layer->show();
	}
}

void LevelInfoLayer::numberInputClosed(NumberInputLayer* layer)
{
	std::string number = layer->getNumberString();
	// 1.8 accepts code + 1000000 or code + 10000
	if (atoi(number.c_str()) + 1000000 == m_level->getPassword() || atoi(number.c_str()) + 10000 == m_level->getPassword())
	{
		confirmClone(nullptr);
	}
	else
	{
		FLAlertLayer::create(nullptr, "Error", "Incorrect password!", "OK", nullptr, 300.0f)->show();
		m_level->setFailedPasswordAttempts(m_level->getFailedPasswordAttempts() + 1);
	}
}

void LevelInfoLayer::confirmClone(CCObject* sender)
{
	const char* text = "Create a <cl>copy</c> of this <cg>level</c>?";
	if (m_level->getUserID() == GameManager::sharedState()->getPlayerUserID())
		text = "Create a <cl>copy</c> of this <cg>level</c>?\n<cy>(Creator enabled)</c>";
	FLAlertLayer* alert = FLAlertLayer::create(this, "Clone Level", text, "NO", "YES", 300.0f);
	alert->setTag(6);
	alert->show();
}

void LevelInfoLayer::confirmDelete(CCObject* sender)
{
	FLAlertLayer* alert = FLAlertLayer::create(this, "Delete Level", "Are you sure you want to <cr>delete</c> this level?", "NO", "YES", 300.0f);
	alert->setTag(4);
	alert->show();
}

void LevelInfoLayer::confirmOwnerDelete(CCObject* sender)
{
	FLAlertLayer* alert = FLAlertLayer::create(this, "Remove Server Level",
		"Do you want to <cr>delete</c> this <cg>level</c> from the <cl>server</c>? <cy>(Your map will no longer be available online)</c>",
		"NO", "YES", 300.0f);
	alert->setTag(5);
	alert->show();
}

void LevelInfoLayer::onClone(CCObject* sender)
{
	if (shouldDownloadLevel() || m_isBusy)
		return;

	setKeypadEnabled(false);
	m_isBusy = true;
	GameManager::sharedState()->setLastScene(LastGameScene::EditorLevels);

	GJGameLevel* newLevel = GameLevelManager::sharedState()->createNewLevel();
	newLevel->setLevelString(m_level->getLevelString());

	std::string levelName = m_level->getLevelName();
	if (levelName.length() <= 18)
		levelName.append(" 2");
	newLevel->setLevelName(levelName);
	newLevel->setAudioTrack(m_level->getAudioTrack());
	newLevel->setSongID(m_level->getSongID());
	newLevel->setTwoPlayerMode(m_level->getTwoPlayerMode());
	newLevel->setOriginalLevel(m_level->getOriginalLevel() ? m_level->getOriginalLevel() : m_level->getLevelID());

	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, EditLevelLayer::scene(newLevel)));
}

void LevelInfoLayer::onDelete(CCObject* sender)
{
	if (m_isBusy)
		return;
	m_isBusy = true;
	m_playMenu->setEnabled(false);
	GameLevelManager::sharedState()->deleteLevel(m_level);
	onBack(nullptr);
}

void LevelInfoLayer::onOwnerDelete(CCObject* sender)
{
	GameLevelManager::sharedState()->setLvlDelDelegate(this);
	GameLevelManager::sharedState()->deleteServerLevel(m_level->getLevelID());
	m_loadingCircle->setVisible(true);
}

void LevelInfoLayer::FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked)
{
	switch (layer->getTag())
	{
	case 4:
		if (button2Clicked)
			onDelete(nullptr);
		break;
	case 5:
		if (button2Clicked)
			onOwnerDelete(nullptr);
		break;
	case 6:
		if (button2Clicked)
			onClone(nullptr);
		break;
	case 7:
		onRate(nullptr);
		break;
	case 8:
		onRateStars(nullptr);
		break;
	case 9:
		if (button2Clicked)
		{
			m_level->setShowedSongWarning(true);
			onPlay(nullptr);
		}
		break;
	}
}
