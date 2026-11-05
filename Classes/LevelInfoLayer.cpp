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
#include "EditLevelLayer.h"
#include "SimpleAudioEngine.h"
using namespace CocosDenshion;
USING_NS_CC;

// inlined into create in the binary
LevelInfoLayer::LevelInfoLayer()
{
	m_isBusy = false;
	m_playMenu = nullptr;
	m_level = nullptr;
	m_rateBtn = nullptr;
	m_likeBtn = nullptr;
	m_starRateBtn = nullptr;
	unk_0x140 = nullptr;
	m_lengthLabel = nullptr;
	m_downloadsLabel = nullptr;
	m_likesLabel = nullptr;
	unk_0x150 = nullptr;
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

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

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
	nameLabel->setPosition(ccp(winSize.width * 0.5f, CCDirector::sharedDirector()->getScreenTop() - 30.0f));
	if (nameLabel->getContentSize().width > 300.0f)
		nameLabel->setScale(300.0f / nameLabel->getContentSize().width);

	CCLabelBMFont* creatorLabel = CCLabelBMFont::create(CCString::createWithFormat("By %s", m_level->getUserName().c_str())->getCString(), "goldFont.fnt");
	addChild(creatorLabel, 20);
	creatorLabel->setPosition(ccp(winSize.width * 0.5f, nameLabel->getPosition().y - 30.0f));
	if (creatorLabel->getContentSize().width > 300.0f)
		creatorLabel->setScale(300.0f / creatorLabel->getContentSize().width);
	if (creatorLabel->getScale() > 0.8f)
		creatorLabel->setScale(0.8f);

	m_playMenu = CCMenu::create();
	addChild(m_playMenu);
	CCMenuItemSpriteExtra* playBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_playBtn2_001.png"), nullptr, this, menu_selector(LevelInfoLayer::onPlay));
	m_playMenu->addChild(playBtn);
	m_playMenu->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 35.0f));
	m_loadingCircle->getCircle()->setPosition(m_playMenu->getPosition());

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

	CCMenu* sideMenu = CCMenu::create();
	addChild(sideMenu, 2);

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

	m_rateBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_rateDiffBtn_001.png"), nullptr, this, menu_selector(LevelInfoLayer::onRate));
	sideMenu->addChild(m_rateBtn);
	m_rateBtn->setPosition(lastPos + ccp(0, -50));
	lastPos = m_rateBtn->getPosition();

	m_likeBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_like2Btn_001.png"), nullptr, this, menu_selector(LevelInfoLayer::onLike));
	sideMenu->addChild(m_likeBtn);
	m_likeBtn->setPosition(lastPos + ccp(0, -50));
	lastPos = m_likeBtn->getPosition();

	m_starRateBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_starBtn_001.png"), nullptr, this, menu_selector(LevelInfoLayer::onRateStars));
	sideMenu->addChild(m_starRateBtn);
	m_starRateBtn->setPosition(lastPos + ccp(0, -50));
	lastPos = m_starRateBtn->getPosition();

	updateSideButtons();

	lastPos = sideMenu->convertToNodeSpace(ccp(CCDirector::sharedDirector()->getScreenLeft() + 30.0f, winSize.height * 0.5f + 50.0f + 25.0f));
	if (GameManager::sharedState()->getPlayerUserID() == m_level->getUserID())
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
	else if (level->getPassword() != 0)
	{
		const char* frame = level->getPassword() == 1 ? "GJ_duplicateBtn_001.png" : "GJ_duplicateLockedBtn_001.png";
		CCMenuItemSpriteExtra* cloneBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName(frame), nullptr, this, menu_selector(LevelInfoLayer::tryCloneLevel));
		sideMenu->addChild(cloneBtn);
		cloneBtn->setPosition(lastPos + ccp(0, -50));
		lastPos = cloneBtn->getPosition();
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

	return true;
}

void LevelInfoLayer::setupLevelInfo()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	CCArray* items = CCArray::create();

	CCNode* timeNode = CCNode::create();
	addChild(timeNode);
	CCNode* downloadsNode = CCNode::create();
	addChild(downloadsNode);
	CCNode* likesNode = CCNode::create();
	addChild(likesNode);
	CCNode* unusedNode = CCNode::create(); // created and added, nothing is put in it
	addChild(unusedNode);

	CCSprite* timeIcon = CCSprite::createWithSpriteFrameName("GJ_timeIcon_001.png");
	timeNode->addChild(timeIcon);
	CCSprite* downloadsIcon = CCSprite::createWithSpriteFrameName("GJ_downloadsIcon_001.png");
	downloadsNode->addChild(downloadsIcon);
	m_likesIcon = CCSprite::createWithSpriteFrameName("GJ_likesIcon_001.png");
	likesNode->addChild(m_likesIcon);

	m_lengthLabel = CCLabelBMFont::create(" ", "bigFont.fnt");
	timeNode->addChild(m_lengthLabel);
	m_lengthLabel->setScale(0.5f);
	m_lengthLabel->setAnchorPoint(ccp(0, 0.5f));

	m_downloadsLabel = CCLabelBMFont::create(" ", "bigFont.fnt");
	downloadsNode->addChild(m_downloadsLabel);
	m_downloadsLabel->setScale(0.5f);
	m_downloadsLabel->setAnchorPoint(ccp(0, 0.5f));

	m_likesLabel = CCLabelBMFont::create(" ", "bigFont.fnt");
	likesNode->addChild(m_likesLabel);
	m_likesLabel->setScale(0.5f);
	m_likesLabel->setAnchorPoint(ccp(0, 0.5f));

	m_likesIcon->setPosition(m_likesIcon->getPosition() + ccp(0, 2));

	// the offset is a file-static CCPoint in .bss (0x75fc10) with no initializer found, i.e. (0, 0)
	items->removeAllObjects();
	items->addObject(timeIcon);
	items->addObject(m_lengthLabel);
	GameToolbox::alignItemsHorisontally(items, 1.0f, CCPointZero);

	items->removeAllObjects();
	items->addObject(downloadsIcon);
	items->addObject(m_downloadsLabel);
	GameToolbox::alignItemsHorisontally(items, 1.0f, CCPointZero);

	items->removeAllObjects();
	items->addObject(m_likesIcon);
	items->addObject(m_likesLabel);
	GameToolbox::alignItemsHorisontally(items, 1.0f, CCPointZero);

	items->removeAllObjects();
	items->addObject(timeNode);
	items->addObject(downloadsNode);
	items->addObject(likesNode);
	GameToolbox::alignItemsHorisontally(items, 100.0f, ccp(winSize.width * 0.5f, winSize.height * 0.5f - 30.0f));

	m_likesIcon->setPosition(m_likesIcon->getPosition() + ccp(0, 2));

	m_difficultySprite = CCSprite::createWithSpriteFrameName("difficulty_01_btn_001.png");
	m_difficultySprite->setPosition(ccp(winSize.width * 0.5f - 120.0f, winSize.height * 0.5f + 35.0f));
	addChild(m_difficultySprite, 2);

	m_featuredSprite = CCSprite::createWithSpriteFrameName("GJ_featuredCoin_001.png");
	addChild(m_featuredSprite, 1);
	m_featuredSprite->setPosition(m_difficultySprite->getPosition());

	m_starsIcon = CCSprite::createWithSpriteFrameName("star_small01_001.png");
	addChild(m_starsIcon);
	m_starsIcon->setPosition(m_difficultySprite->getPosition() + ccp(8, -30));

	m_starsLabel = CCLabelBMFont::create("0", "bigFont.fnt");
	addChild(m_starsLabel);
	m_starsLabel->setAnchorPoint(ccp(1, 0.5f));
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
}

void LevelInfoLayer::setupProgressBars()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCSprite* normalBar = CCSprite::create("GJ_progressBar_001.png");
	normalBar->setColor(ccc3(0, 0, 0));
	normalBar->setOpacity(125);
	normalBar->setScale(1.0f);
	addChild(normalBar, 3);
	normalBar->setPosition(ccp(winSize.width * 0.5f, CCDirector::sharedDirector()->getScreenBottom() + 78.0f));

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
	practiceBar->setScale(1.0f);
	addChild(practiceBar, 3);
	practiceBar->setPosition(normalBar->getPosition() + ccp(0, -50));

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
	normalPercent->setScale(0.5f);
	addChild(normalPercent, 4);

	CCLabelBMFont* practicePercent = CCLabelBMFont::create(CCString::createWithFormat("%i%%", m_level->getPracticePercent())->getCString(), "bigFont.fnt");
	practicePercent->setPosition(practiceBar->getPosition());
	practicePercent->setScale(0.5f);
	addChild(practicePercent, 4);

	CCLabelBMFont* normalTitle = CCLabelBMFont::create("Normal Mode", "bigFont.fnt");
	normalTitle->setPosition(normalBar->getPosition() + ccp(0, 20));
	normalTitle->setScale(0.5f);
	addChild(normalTitle, 4);

	CCLabelBMFont* practiceTitle = CCLabelBMFont::create("Practice Mode", "bigFont.fnt");
	practiceTitle->setPosition(practiceBar->getPosition() + ccp(0, 20));
	practiceTitle->setScale(0.5f);
	addChild(practiceTitle, 4);
}

void LevelInfoLayer::updateSideButtons()
{
	int levelID = m_level->getLevelID();
	if (GameLevelManager::sharedState()->hasLikedLevel(levelID) || GameLevelManager::sharedState()->hasLikedItem(LikeItemType::Level, levelID))
	{
		m_likeBtn->setEnabled(false);
		static_cast<CCSprite*>(m_likeBtn->getNormalImage())->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("GJ_like2Btn2_001.png"));
	}
	if (GameLevelManager::sharedState()->hasRatedLevel(levelID))
	{
		m_rateBtn->setEnabled(false);
		static_cast<CCSprite*>(m_rateBtn->getNormalImage())->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("GJ_rateDiffBtn2_001.png"));
	}
	if (GameLevelManager::sharedState()->hasRatedLevelStars(levelID))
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
	if (m_level->getLevelString() == "")
		return true;
	return !m_level->levelIsValid();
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
	FLAlertLayer::create(nullptr, "Error", "Level update failed, please try again later.", "OK", nullptr, 300.0f)->show();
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
	if (m_isBusy)
		return;

	setKeypadEnabled(false);
	m_isBusy = true;
	SimpleAudioEngine::sharedEngine()->stopBackgroundMusic(false);
	GameSoundManager::sharedManager()->playEffect("playSound_01.ogg", 1.0f, 0.0f, 0.3f);
	GameManager::sharedState()->setLastScene(LastGameScene::unk3);
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, PlayLayer::scene(m_level)));
}

void LevelInfoLayer::onPlayReplay(CCObject* sender)
{
	if (shouldDownloadLevel())
	{
		downloadLevel();
		return;
	}

	SimpleAudioEngine::sharedEngine()->stopBackgroundMusic(false);
	GameSoundManager::sharedManager()->playEffect("playSound_01.ogg", 1.0f, 0.0f, 0.3f);
	GameManager::sharedState()->setLastScene(LastGameScene::unk3);
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, PlayLayer::scene(m_level)));
	GameManager::sharedState()->getPlayLayer()->setPlaybackMode(true);
	// TODO(PlayLayer::setupReplay): needed here
	// GameManager::sharedState()->getPlayLayer()->setupReplay(m_level->getRecordString());
}

void LevelInfoLayer::onBack(CCObject* sender)
{
	setKeypadEnabled(false);
	GameManager* gm = GameManager::sharedState();
	if (gm->getLastScene() != LastGameScene::unk7)
		gm->setLastScene(gm->getReturnToSearch() ? LastGameScene::unk7 : LastGameScene::unk0);
	GameManager::sharedState()->returnToLastScene(m_level);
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
	// TODO(InfoLayer::create): needed here (InfoLayer is not in the repo yet)
	// InfoLayer::create(m_level)->show();
}

void LevelInfoLayer::onLevelInfo(CCObject* sender)
{
	const char* text = CCString::createWithFormat("<cy>%s</c>\n<cg>Total Attempts</c>: %i\n<cl>Total Jumps</c>: %i\n<cp>Normal</c>: %i%%\n<co>Practice</c>: %i%%",
		m_level->getLevelName().c_str(), m_level->getAttempts(), m_level->getJumps(), m_level->getNormalPercent(), m_level->getPracticePercent())->getCString();
	FLAlertLayer::create(nullptr, "Level Stats", text, "OK", nullptr, 300.0f)->show();
}

void LevelInfoLayer::onLike(CCObject* sender)
{
	// TODO(LikeItemLayer::create, LikeItemLayer::setDelegate): needed here (LikeItemLayer is not in the repo yet)
	// LikeItemLayer* layer = LikeItemLayer::create(LikeItemType::Level, m_level->getLevelID());
	// layer->setDelegate(this);
	// layer->show();
}

void LevelInfoLayer::onRate(CCObject* sender)
{
	if (GameManager::sharedState()->getShowedRateDiffDialog())
	{
		// TODO(RateLevelLayer::create, RateLevelLayer::setDelegate): needed here (RateLevelLayer is not in the repo yet)
		// RateLevelLayer* layer = RateLevelLayer::create(m_level->getLevelID());
		// layer->setDelegate(this);
		// layer->show();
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
		// TODO(RateStarsLayer::create, RateStarsLayer::setDelegate): needed here (RateStarsLayer is not in the repo yet)
		// RateStarsLayer* layer = RateStarsLayer::create(m_level->getLevelID());
		// layer->setDelegate(this);
		// layer->show();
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
		// TODO(NumberInputLayer::create, NumberInputLayer::setDelegate): needed here (NumberInputLayer is not in the repo yet)
		// NumberInputLayer* layer = NumberInputLayer::create();
		// layer->setDelegate(this);
		// layer->show();
	}
}

void LevelInfoLayer::numberInputClosed(NumberInputLayer* layer)
{
	// TODO(NumberInputLayer::getNumberString): needed here (NumberInputLayer is not in the repo yet)
	// std::string number = layer->getNumberString();
	// int password = atoi(CCString::createWithFormat("1%s", number.c_str())->getCString());
	// if (password == m_level->getPassword())
	// {
	// 	confirmClone(nullptr);
	// }
	// else
	// {
	// 	FLAlertLayer::create(nullptr, "Error", "Incorrect password!", "OK", nullptr, 300.0f)->show();
	// 	m_level->setFailedPasswordAttempts(m_level->getFailedPasswordAttempts() + 1);
	// }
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
	const char* name = levelName.c_str();
	if (strlen(name) <= 18)
		name = CCString::createWithFormat("%s 2", m_level->getLevelName().c_str())->getCString();
	newLevel->setLevelName(name);
	newLevel->setAudioTrack(m_level->getAudioTrack());

	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, EditLevelLayer::scene(newLevel)));
}

void LevelInfoLayer::onDelete(CCObject* sender)
{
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
	}
}
