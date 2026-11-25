#include "LevelInfoLayer.h"
#include "AppDelegate.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "PlayLayer.h"
#include "GameManager.h"
#include "GameSoundManager.h"
#include "GameStatsManager.h"
#include "GameToolbox.h"
#include "LoadingCircle.h"
#include "InfoLayer.h"
#include "LikeItemLayer.h"
#include "RateLevelLayer.h"
#include "LevelConfigLayer.h"
#include "EditLevelLayer.h"
#include "SimpleAudioEngine.h"
using namespace CocosDenshion;
USING_NS_CC;

// inlined into create in the binary
LevelInfoLayer::LevelInfoLayer()
{
	m_playMenu = nullptr;
	m_level = nullptr;
	m_rateBtn = nullptr;
	m_likeBtn = nullptr;
	m_lengthLabel = nullptr;
	m_downloadsLabel = nullptr;
	m_likesLabel = nullptr;
	m_likesIcon = nullptr;
	m_levelType = 0;
	m_loadingCircle = nullptr;
	m_difficultySprite = nullptr;
	m_starsIcon = nullptr;
	m_starsLabel = nullptr;
}

LevelInfoLayer::~LevelInfoLayer()
{
	// 1.3 binary releases only m_level here (the retained loading circle is not released)
	CC_SAFE_RELEASE(m_level);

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
	m_levelType = (int)level->getLevelType();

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
		m_playMenu->setVisible(false);
		m_loadingCircle->setVisible(true);
		GameLevelManager::sharedState()->downloadLevel(m_level->getLevelID());
		GameLevelManager::sharedState()->setDlDelegate(this);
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

	updateSideButtons();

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
	CCLog("Download failed!");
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

	showUpdateAlert(response);
	levelDownloadFinished(level);
	updateLabelValues();
}

void LevelInfoLayer::levelUpdateFailed(int levelID)
{
	CCLog("Update failed!");
	FLAlertLayer::create(nullptr, "Error", "Level update failed, please try again later.", "OK", nullptr, 300.0f)->show();
}

void LevelInfoLayer::onPlay(CCObject*)
{
	SimpleAudioEngine::sharedEngine()->stopBackgroundMusic(false);
	GameSoundManager::sharedManager()->playEffect("playSound_01.ogg", 1.0f, 0.0f, 0.3f);
	GameManager::sharedState()->setLastScene(LastGameScene::unk3);
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, PlayLayer::scene(m_level)));
}

void LevelInfoLayer::onBack(CCObject*)
{
	setKeypadEnabled(false);
	GameManager* gm = GameManager::sharedState();
	if (gm->getLastScene() != LastGameScene::unk7)
		gm->setLastScene(gm->getReturnToSearch() ? LastGameScene::unk7 : LastGameScene::unk0);
	GameManager::sharedState()->returnToLastScene(m_level);
}

void LevelInfoLayer::keyBackClicked()
{
	onBack();
}

void LevelInfoLayer::onUpdate(CCObject*)
{
	if (!GameLevelManager::sharedState()->isUpdateValid(m_level->getLevelID()))
	{
		GameLevelManager::sharedState()->setUpdateDelegate(this);
		GameLevelManager::sharedState()->updateLevel(m_level);
	}
	else
	{
		CCLog("Update is still valid...");
		showUpdateAlert(UpdateResponse::UpToDate);
	}
}

void LevelInfoLayer::onInfo(CCObject*)
{
	InfoLayer::create(m_level)->show();
}

void LevelInfoLayer::onLike(CCObject*)
{
	LikeItemLayer* layer = LikeItemLayer::create(LikeItemType::Level, m_level->getLevelID());
	layer->setDelegate(this);
	layer->show();
}

void LevelInfoLayer::onRate(CCObject*)
{
	RateLevelLayer* layer = RateLevelLayer::create(m_level->getLevelID());
	layer->setDelegate(this);
	layer->show();
}

// not referenced by any button in the 1.3 binary
void LevelInfoLayer::onStars(CCObject*)
{
	LevelConfigLayer::create(m_level->getLevelID())->show();
}

void LevelInfoLayer::confirmDelete(CCObject*)
{
	FLAlertLayer::create(this, "Delete Level", "Are you sure you want to <cr>delete</c> this level?", "NO", "YES", 300.0f)->show();
}

// not referenced by any button in the 1.3 binary
void LevelInfoLayer::onClone(CCObject*)
{
	GameManager::sharedState()->setLastScene(LastGameScene::EditorLevels);

	GJGameLevel* newLevel = GameLevelManager::sharedState()->createNewLevel();
	newLevel->setLevelString(m_level->getLevelString());
	newLevel->setLevelName(m_level->getLevelName());
	newLevel->setAudioTrack(m_level->getAudioTrack());

	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, EditLevelLayer::scene(newLevel)));
}

void LevelInfoLayer::onDelete(CCObject*)
{
	m_playMenu->setEnabled(false);
	GameLevelManager::sharedState()->deleteLevel(m_level);
	onBack();
}

void LevelInfoLayer::FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked)
{
	if (button2Clicked)
		onDelete();
}
