#include "LevelSearchLayer.h"
#include "PlatformToolbox.h"
#include "AppDelegate.h"
#include "GameManager.h"
#include "GameLevelManager.h"
#include "GameToolbox.h"
#include "GJGameLevel.h"
#include "CreatorLayer.h"
#include "LevelBrowserLayer.h"
#include "MoreSearchLayer.h"
#include "SearchButton.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary
LevelSearchLayer::LevelSearchLayer()
{
	m_searchInput = nullptr;
	m_starSprite = nullptr;
	m_difficultySprites = nullptr;
	m_lengthLabels = nullptr;
	m_filterDict = nullptr;
}

LevelSearchLayer::~LevelSearchLayer()
{
	CC_SAFE_RELEASE(m_filterDict);
	CC_SAFE_RELEASE(m_difficultySprites);
	CC_SAFE_RELEASE(m_lengthLabels);
}

CCScene* LevelSearchLayer::scene()
{
	CCScene* scene = CCScene::create();

	AppDelegate* pApp = AppDelegate::get();
	pApp->setScenePointer(scene);

	LevelSearchLayer* layer = LevelSearchLayer::create();
	scene->addChild(layer);

	return scene;
}

bool LevelSearchLayer::init()
{
	if (!CCLayer::init())
		return false;

	GameManager::sharedState()->setLastLevelID(-1);
	GameManager::sharedState()->setLastScene(LastGameScene::unk4);
	setKeypadEnabled(true);
	setKeyboardEnabled(true);

	m_filterDict = CCDictionary::create();
	m_filterDict->retain();

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCSprite* bg = CCSprite::create("GJ_gradientBG.png");
	bg->setAnchorPoint(CCPoint(0.0f, 0.0f));
	addChild(bg, -3);
	bg->setScaleX((winSize.width + 10.0f) / bg->getTextureRect().size.width);
	bg->setScaleY((winSize.height + 10.0f) / bg->getTextureRect().size.height);
	bg->setPosition(CCPoint(-5.0f, -5.0f));
	bg->setColor(ccc3(0, 102, 255));

	CCSprite* sideArtLeft = CCSprite::createWithSpriteFrameName("GJ_sideArt_001.png");
	sideArtLeft->setAnchorPoint(CCPoint(0.0f, 0.0f));
	sideArtLeft->setPosition(CCPoint(CCDirector::sharedDirector()->getScreenLeft() - 1.0f, CCDirector::sharedDirector()->getScreenBottom() - 1.0f));
	addChild(sideArtLeft, 1);

	CCSprite* sideArtRight = CCSprite::createWithSpriteFrameName("GJ_sideArt_001.png");
	sideArtRight->setAnchorPoint(CCPoint(1.0f, 0.0f));
	sideArtRight->setPosition(CCPoint(CCDirector::sharedDirector()->getScreenRight() + 1.0f, CCDirector::sharedDirector()->getScreenBottom() - 1.0f));
	sideArtRight->setFlipX(true);
	addChild(sideArtRight, 1);

	CCRect rect = CCRect(0, 0, 80, 80);

	CCMenu* menu = CCMenu::create();
	addChild(menu, 2);

	CCPoint clearPos = CCPoint(CCDirector::sharedDirector()->getScreenRight() - 25.0f, CCDirector::sharedDirector()->getScreenTop() - 25.0f);
	CCSprite* clearSpr = CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png");
	clearSpr->setScale(0.8f);
	CCMenuItemSpriteExtra* clearBtn = CCMenuItemSpriteExtra::create(clearSpr, nullptr, this, menu_selector(LevelSearchLayer::confirmClearFilters));
	menu->addChild(clearBtn);
	clearBtn->setPosition(menu->convertToNodeSpace(clearPos));

	CCSprite* plusSpr = CCSprite::createWithSpriteFrameName("GJ_plusBtn_001.png");
	plusSpr->setScale(0.8f);
	CCMenuItemSpriteExtra* plusBtn = CCMenuItemSpriteExtra::create(plusSpr, nullptr, this, menu_selector(LevelSearchLayer::onMoreOptions));
	menu->addChild(plusBtn);
	plusBtn->setSizeMult(1.5f);
	plusBtn->setPosition(clearBtn->getPosition() + CCPoint(0.0f, -50.0f));

	// search bar
	CCPoint searchPos = CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 130.0f);

	CCScale9Sprite* searchBg = CCScale9Sprite::create("square02b_001.png", rect);
	searchBg->setOpacity(255);
	CCSize bgSize = CCSize(365, 40);
	searchBg->setContentSize(bgSize);
	addChild(searchBg, -2);
	searchBg->setPosition(searchPos);
	searchBg->setColor(ccc3(0, 56, 141));

	CCScale9Sprite* inputBg = CCScale9Sprite::create("square02b_small.png", CCRect(0, 0, 40, 40));
	inputBg->setOpacity(255);
	inputBg->setContentSize(CCSize(210, 30));
	addChild(inputBg, -1);
	inputBg->setPosition(searchPos + CCPoint(-73.0f, 0.0f));
	inputBg->setColor(ccc3(0, 39, 98));

	m_searchInput = CCTextInputNode::create(194.0f, 50.0f, "Enter a level, user or id", "Thonburi", 24, "bigFont.fnt");
	addChild(m_searchInput, 20);
	m_searchInput->setDelegate(this);
	m_searchInput->setPosition(searchPos + CCPoint(-174.0f, 0.0f));
	m_searchInput->getTextField()->setAnchorPoint(CCPoint(0.0f, 0.5f));
	m_searchInput->getLabel()->setAnchorPoint(CCPoint(0.0f, 0.5f));
	m_searchInput->setMaxLabelScale(0.7f);
	m_searchInput->setMaxLabelWidth(194.0f);
	m_searchInput->getTextField()->setVisible(false);
	m_searchInput->setCharLimit(20);
	m_searchInput->setAllowedChars(" abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789");
	updateSearchLabel("Enter a level, user or id");

	CCMenu* searchMenu = CCMenu::create();
	addChild(searchMenu);
	CCMenuItemSpriteExtra* searchBtn = CCMenuItemSpriteExtra::create(SearchButton::create("GJ_longBtn02_001.png", "Search", 0.6f, nullptr), nullptr, this, menu_selector(LevelSearchLayer::onSearch));
	searchMenu->addChild(searchBtn);
	searchBtn->setPosition(searchMenu->convertToNodeSpace(searchPos + CCPoint(84.0f, 0.0f)));

	CCMenuItemSpriteExtra* userBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_longBtn05_001.png"), nullptr, this, menu_selector(LevelSearchLayer::onSearchUser));
	searchMenu->addChild(userBtn);
	userBtn->setPosition(searchMenu->convertToNodeSpace(searchPos + CCPoint(156.0f, 0.0f)));

	// quick search
	CCPoint quickPos = CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 28.0f);

	CCLabelBMFont* quickLabel = CCLabelBMFont::create("Quick Search", "bigFont.fnt");
	quickLabel->setPosition(quickPos + CCPoint(0.0f, 69.5f));
	addChild(quickLabel);
	quickLabel->setScale(0.5f);

	CCScale9Sprite* quickBg = CCScale9Sprite::create("square02b_001.png", rect);
	quickBg->setOpacity(255);
	bgSize = CCSize(365, 115);
	quickBg->setContentSize(bgSize);
	addChild(quickBg, -1);
	quickBg->setPosition(quickPos);
	quickBg->setColor(ccc3(0, 46, 117));

	CCMenu* quickMenu = CCMenu::create();
	addChild(quickMenu);
	CCPoint quickMenuPos = quickMenu->convertToNodeSpace(quickPos);

	CCMenuItemSpriteExtra* downloadsBtn = CCMenuItemSpriteExtra::create(SearchButton::create("GJ_longBtn03_001.png", "Most Downloaded", 0.45f, "GJ_sDownloadIcon_001.png"), nullptr, this, menu_selector(LevelSearchLayer::onMostDownloaded));
	quickMenu->addChild(downloadsBtn);
	CCMenuItemSpriteExtra* likesBtn = CCMenuItemSpriteExtra::create(SearchButton::create("GJ_longBtn03_001.png", "Most Liked", 0.6f, "GJ_sLikeIcon_001.png"), nullptr, this, menu_selector(LevelSearchLayer::onMostLikes));
	quickMenu->addChild(likesBtn);
	CCMenuItemSpriteExtra* trendingBtn = CCMenuItemSpriteExtra::create(SearchButton::create("GJ_longBtn04_001.png", "Trending", 0.5f, "GJ_sTrendingIcon_001.png"), nullptr, this, menu_selector(LevelSearchLayer::onTrending));
	quickMenu->addChild(trendingBtn);
	CCMenuItemSpriteExtra* recentBtn = CCMenuItemSpriteExtra::create(SearchButton::create("GJ_longBtn04_001.png", "Recent", 0.5f, "GJ_sRecentIcon_001.png"), nullptr, this, menu_selector(LevelSearchLayer::onMostRecent));
	quickMenu->addChild(recentBtn);
	CCMenuItemSpriteExtra* magicBtn = CCMenuItemSpriteExtra::create(SearchButton::create("GJ_longBtn04_001.png", "Magic", 0.5f, "GJ_sMagicIcon_001.png"), nullptr, this, menu_selector(LevelSearchLayer::onMagic));
	quickMenu->addChild(magicBtn);
	CCMenuItemSpriteExtra* awardedBtn = CCMenuItemSpriteExtra::create(SearchButton::create("GJ_longBtn04_001.png", "Awarded", 0.5f, "GJ_sStarsIcon_001.png"), nullptr, this, menu_selector(LevelSearchLayer::onLatestStars));
	quickMenu->addChild(awardedBtn);
	CCMenuItemSpriteExtra* followedBtn = CCMenuItemSpriteExtra::create(SearchButton::create("GJ_longBtn04_001.png", "Followed", 0.5f, "GJ_sFollowedIcon_001.png"), nullptr, this, menu_selector(LevelSearchLayer::onFollowed));
	quickMenu->addChild(followedBtn);
	CCMenuItemSpriteExtra* friendsBtn = CCMenuItemSpriteExtra::create(SearchButton::create("GJ_longBtn04_001.png", "Friends", 0.5f, "GJ_sFriendsIcon_001.png"), nullptr, this, menu_selector(LevelSearchLayer::onFriends));
	quickMenu->addChild(friendsBtn);

	downloadsBtn->setPosition(quickMenuPos + CCPoint(-90.5f, 36.0f));
	likesBtn->setPosition(quickMenuPos + CCPoint(90.5f, 36.0f));
	trendingBtn->setPosition(quickMenuPos + CCPoint(-119.0f, 0.0f));
	recentBtn->setPosition(quickMenuPos + CCPoint(0.0f, 0.0f));
	magicBtn->setPosition(quickMenuPos + CCPoint(119.0f, 0.0f));
	awardedBtn->setPosition(quickMenuPos + CCPoint(-119.0f, -36.0f));
	followedBtn->setPosition(quickMenuPos + CCPoint(0.0f, -36.0f));
	friendsBtn->setPosition(quickMenuPos + CCPoint(119.0f, -36.0f));

	// filters
	CCPoint filterPos = CCPoint(winSize.width * 0.5f, winSize.height * 0.5f - 77.0f);

	CCLabelBMFont* filtersLabel = CCLabelBMFont::create("Filters", "bigFont.fnt");
	filtersLabel->setPosition(filterPos + CCPoint(0.0f, 37.0f));
	addChild(filtersLabel);
	filtersLabel->setScale(0.5f);

	CCScale9Sprite* filterBg = CCScale9Sprite::create("square02b_001.png", rect);
	filterBg->setOpacity(255);
	bgSize = CCSize(365, 50);
	filterBg->setContentSize(bgSize);
	addChild(filterBg, -1);
	filterBg->setPosition(filterPos);
	filterBg->setColor(ccc3(0, 36, 91));

	m_difficultySprites = CCArray::create();
	m_difficultySprites->retain();
	CCArray* items = CCArray::create();

	CCMenu* diffMenu = CCMenu::create();
	addChild(diffMenu, 10);

	for (int i = 0; i < 8; i++)
	{
		const char* frame = CCString::createWithFormat("difficulty_%02d_btn_001.png", i)->getCString();
		if (i == 7)
			frame = "difficulty_auto_btn_001.png";

		CCSprite* diffSpr = CCSprite::createWithSpriteFrameName(frame);
		diffSpr->setColor(ccc3(125, 125, 125));
		m_difficultySprites->addObject(diffSpr);
		diffSpr->setScale(0.8f);

		CCMenuItemSpriteExtra* diffBtn = CCMenuItemSpriteExtra::create(diffSpr, nullptr, this, menu_selector(LevelSearchLayer::toggleDifficulty));
		diffBtn->setTag(i);
		diffMenu->addChild(diffBtn);
		items->addObject(diffBtn);
	}

	GameToolbox::alignItemsHorisontally(items, 18.0f, diffMenu->convertToNodeSpace(filterPos));

	for (unsigned int i = 0; i < diffMenu->getChildrenCount(); i++)
		static_cast<CCMenuItemSpriteExtra*>(diffMenu->getChildren()->objectAtIndex(i))->setSizeMult(1.5f);

	// length filters
	CCPoint timePos = CCPoint(winSize.width * 0.5f, winSize.height * 0.5f - 128.0f);

	CCScale9Sprite* timeBg = CCScale9Sprite::create("square02b_001.png", rect);
	timeBg->setOpacity(255);
	bgSize = CCSize(365, 35);
	timeBg->setContentSize(bgSize);
	addChild(timeBg, -1);
	timeBg->setPosition(timePos);
	timeBg->setColor(ccc3(0, 31, 79));

	m_lengthLabels = CCArray::create();
	m_lengthLabels->retain();
	items->removeAllObjects();

	CCMenu* timeMenu = CCMenu::create();
	addChild(timeMenu, 10);

	CCMenuItemSpriteExtra* timeIcon = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_timeIcon_001.png"), nullptr, nullptr, nullptr);
	timeMenu->addChild(timeIcon);
	timeIcon->setEnabled(false);
	items->addObject(timeIcon);

	for (int i = 0; i < 5; i++)
	{
		CCLabelBMFont* timeLabel = CCLabelBMFont::create(GJGameLevel::lengthKeyToString(i).c_str(), "bigFont.fnt");
		timeLabel->setColor(ccc3(125, 125, 125));
		m_lengthLabels->addObject(timeLabel);
		timeLabel->setScale(0.5f);

		CCMenuItemSpriteExtra* timeBtn = CCMenuItemSpriteExtra::create(timeLabel, nullptr, this, menu_selector(LevelSearchLayer::toggleTime));
		timeBtn->setTag(i);
		timeMenu->addChild(timeBtn);
		items->addObject(timeBtn);
	}

	m_starSprite = CCSprite::createWithSpriteFrameName("GJ_starsIcon_001.png");
	CCMenuItemSpriteExtra* starBtn = CCMenuItemSpriteExtra::create(m_starSprite, nullptr, this, menu_selector(LevelSearchLayer::toggleStar));
	timeMenu->addChild(starBtn);
	items->addObject(starBtn);

	GameToolbox::alignItemsHorisontally(items, 15.0f, timeMenu->convertToNodeSpace(timePos));

	for (unsigned int i = 0; i < timeMenu->getChildrenCount(); i++)
		static_cast<CCMenuItemSpriteExtra*>(timeMenu->getChildren()->objectAtIndex(i))->setSizeMult(1.5f);

	CCMenuItemSpriteExtra* backBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png"), nullptr, this, menu_selector(LevelSearchLayer::onBack));
	backBtn->setSizeMult(1.5f);
	CCMenu* backMenu = CCMenu::create(backBtn, nullptr);
	addChild(backMenu, 1);
	backMenu->setPosition(CCPoint(CCDirector::sharedDirector()->getScreenLeft() + 24.0f, CCDirector::sharedDirector()->getScreenTop() - 23.0f));

	if (PlatformToolbox::isControllerConnected())
		GameToolbox::addBackButton(this, backBtn);

	for (int i = 0; i < 8; i++)
		toggleDifficultyNum(i, GameLevelManager::sharedState()->getDiffVal(i));

	for (int i = 0; i < 5; i++)
		toggleTimeNum(i, GameLevelManager::sharedState()->getLenVal(i));

	if (GameLevelManager::sharedState()->getBoolForKey("star_filter"))
		m_starSprite->setColor(ccc3(255, 255, 255));
	else
		m_starSprite->setColor(ccc3(125, 125, 125));

	return true;
}

void LevelSearchLayer::toggleStar(CCObject* sender)
{
	bool on = !GameLevelManager::sharedState()->getBoolForKey("star_filter");
	m_starSprite->setColor(on ? ccc3(255, 255, 255) : ccc3(125, 125, 125));
	GameLevelManager::sharedState()->setBoolForKey(on, "star_filter");
}

void LevelSearchLayer::confirmClearFilters(CCObject* sender)
{
	FLAlertLayer* alert = FLAlertLayer::create(this, "Clear Filters", "Do you want to <cr>reset</c> all search <cy>filters</c>?", "NO", "YES", 300.0f);
	alert->setTag(0);
	alert->show();
}

void LevelSearchLayer::FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked)
{
	if (layer->getTag() == 0 && button2Clicked)
		clearFilters();
}

void LevelSearchLayer::clearFilters()
{
	if (GameLevelManager::sharedState()->getBoolForKey("star_filter"))
		toggleStar(nullptr);

	for (int i = 0; i < 8; i++)
		toggleDifficultyNum(i, false);
	for (int i = 0; i < 5; i++)
		toggleTimeNum(i, false);

	GameLevelManager::sharedState()->setBoolForKey(false, "uncompleted_filter");
	GameLevelManager::sharedState()->setBoolForKey(false, "featured_filter");
	GameLevelManager::sharedState()->setIntForKey(0, "song_filter");
	GameLevelManager::sharedState()->setBoolForKey(false, "original_filter");
	GameLevelManager::sharedState()->setBoolForKey(false, "twoP_filter");
	GameLevelManager::sharedState()->setBoolForKey(false, "enable_songFilter");
	GameLevelManager::sharedState()->setBoolForKey(false, "customsong_filter");
	GameLevelManager::sharedState()->setBoolForKey(false, "nostar_filter");
	GameLevelManager::sharedState()->setBoolForKey(false, "coin_filter");
	GameLevelManager::sharedState()->setBoolForKey(false, "follow_filter");
	GameLevelManager::sharedState()->setBoolForKey(false, "friend_filter");
}

void LevelSearchLayer::onMoreOptions(CCObject* sender)
{
	MoreSearchLayer::create()->show();
}

void LevelSearchLayer::textInputOpened(CCTextInputNode* input)
{
	if (input->getString() == "")
		m_searchInput->updateLabel(" ");
}

void LevelSearchLayer::textInputClosed(CCTextInputNode* input)
{
	updateSearchLabel(input->getString().c_str());
}

void LevelSearchLayer::textChanged(CCTextInputNode* input)
{
	updateSearchLabel(input->getString().c_str());
}

void LevelSearchLayer::updateSearchLabel(const char* text)
{
	CCLabelBMFont* label = m_searchInput->getLabel();
	if (std::string("") == text || std::string("Enter a level, user or id") == text)
	{
		m_searchInput->updateLabel("Enter a level, user or id");
		label->setColor(ccc3(108, 153, 216));
	}
	else
	{
		label->setColor(ccc3(255, 255, 255));
	}
}

void LevelSearchLayer::onClose(CCObject* sender)
{
	m_searchInput->onClickTrackNode(false);
}

void LevelSearchLayer::onBack(CCObject* sender)
{
	onClose(nullptr);
	GameManager::sharedState()->safePopScene();
	setKeypadEnabled(false);
}

void LevelSearchLayer::keyBackClicked()
{
	onBack(nullptr);
}

const char* LevelSearchLayer::getDiffKey(int diff)
{
	return CCString::createWithFormat("D%i", diff)->getCString();
}

bool LevelSearchLayer::checkDiff(int diff)
{
	return m_filterDict->valueForKey(getDiffKey(diff))->boolValue();
}

std::string LevelSearchLayer::getSearchDiffKey()
{
	return GameLevelManager::sharedState()->getDifficultyStr(checkDiff(0), checkDiff(1), checkDiff(2), checkDiff(3), checkDiff(4), checkDiff(5), checkDiff(6), checkDiff(7));
}

void LevelSearchLayer::toggleDifficultyNum(int diff, bool on)
{
	m_filterDict->setObject(CCString::createWithFormat("%i", on), getDiffKey(diff));
	static_cast<CCSprite*>(m_difficultySprites->objectAtIndex(diff))->setColor(on ? ccc3(255, 255, 255) : ccc3(125, 125, 125));
	GameLevelManager::sharedState()->setDiffVal(diff, on);
}

void LevelSearchLayer::toggleDifficulty(CCObject* sender)
{
	int tag = static_cast<CCNode*>(sender)->getTag();
	bool on = !checkDiff(tag);
	m_filterDict->setObject(CCString::createWithFormat("%i", on), getDiffKey(tag));
	static_cast<CCSprite*>(m_difficultySprites->objectAtIndex(tag))->setColor(on ? ccc3(255, 255, 255) : ccc3(125, 125, 125));

	if (tag == 0 && on)
	{
		for (int i = 1; i < 8; i++)
			toggleDifficultyNum(i, false);
	}
	else if (tag == 6 && on)
	{
		for (int i = 0; i < 6; i++)
			toggleDifficultyNum(i, false);
		toggleDifficultyNum(7, false);
	}
	else if (tag == 7 && on)
	{
		for (int i = 0; i < 7; i++)
			toggleDifficultyNum(i, false);
	}
	else
	{
		toggleDifficultyNum(0, false);
		toggleDifficultyNum(6, false);
		toggleDifficultyNum(7, false);
	}

	GameLevelManager::sharedState()->setDiffVal(tag, on);
}

const char* LevelSearchLayer::getTimeKey(int time)
{
	return CCString::createWithFormat("T%i", time)->getCString();
}

bool LevelSearchLayer::checkTime(int time)
{
	return m_filterDict->valueForKey(getTimeKey(time))->boolValue();
}

std::string LevelSearchLayer::getLevelLenKey()
{
	return GameLevelManager::sharedState()->getLengthStr(checkTime(0), checkTime(1), checkTime(2), checkTime(3), checkTime(4));
}

void LevelSearchLayer::toggleTimeNum(int time, bool on)
{
	m_filterDict->setObject(CCString::createWithFormat("%i", on), getTimeKey(time));
	static_cast<CCLabelBMFont*>(m_lengthLabels->objectAtIndex(time))->setColor(on ? ccc3(255, 255, 255) : ccc3(125, 125, 125));
	GameLevelManager::sharedState()->setLenVal(time, on);
}

void LevelSearchLayer::toggleTime(CCObject* sender)
{
	int tag = static_cast<CCNode*>(sender)->getTag();
	bool on = !checkTime(tag);
	m_filterDict->setObject(CCString::createWithFormat("%i", on), getTimeKey(tag));
	static_cast<CCLabelBMFont*>(m_lengthLabels->objectAtIndex(tag))->setColor(on ? ccc3(255, 255, 255) : ccc3(125, 125, 125));
	GameLevelManager::sharedState()->setLenVal(tag, on);
}

GJSearchObject* LevelSearchLayer::getSearchObject(SearchType type, std::string string)
{
	GameLevelManager* glm = GameLevelManager::sharedState();
	return GJSearchObject::create(type, string, getSearchDiffKey(), getLevelLenKey(), 0,
		glm->getBoolForKey("star_filter"), glm->getBoolForKey("uncompleted_filter"), glm->getBoolForKey("featured_filter"), glm->getIntForKey("song_filter"),
		glm->getIntForKey("original_filter"), glm->getBoolForKey("twoP_filter"), glm->getBoolForKey("customsong_filter"),
		glm->getBoolForKey("enable_songFilter"), glm->getBoolForKey("nostar_filter"), glm->getBoolForKey("coin_filter")); // original_filter is read as an int
}

void LevelSearchLayer::onSearch(CCObject* sender)
{
	onClose(nullptr);
	std::string str = m_searchInput->getString();
	if (str == "")
	{
		onMostLikes(nullptr);
		return;
	}

	GJSearchObject* searchObject = getSearchObject(SearchType::Search, str);
	CCDirector::sharedDirector()->pushScene(CCTransitionFade::create(0.5f, LevelBrowserLayer::scene(searchObject)));
}

void LevelSearchLayer::onSearchUser(CCObject* sender)
{
	onClose(nullptr);
	std::string str = m_searchInput->getString();
	if (str == "")
		return;
	CCDirector::sharedDirector()->pushScene(CCTransitionFade::create(0.5f, LevelBrowserLayer::scene(getSearchObject((SearchType)14, str))));
}

void LevelSearchLayer::onLatestStars(CCObject* sender)
{
	onClose(nullptr);
	CCDirector::sharedDirector()->pushScene(CCTransitionFade::create(0.5f, LevelBrowserLayer::scene(getSearchObject((SearchType)11, ""))));
}

void LevelSearchLayer::onFollowed(CCObject* sender)
{
	onClose(nullptr);
	CCDirector::sharedDirector()->pushScene(CCTransitionFade::create(0.5f, LevelBrowserLayer::scene(getSearchObject((SearchType)12, ""))));
}

void LevelSearchLayer::onFriends(CCObject* sender)
{
	onClose(nullptr);
	CCDirector::sharedDirector()->pushScene(CCTransitionFade::create(0.5f, LevelBrowserLayer::scene(getSearchObject((SearchType)13, ""))));
}

void LevelSearchLayer::onStarAward(CCObject* sender)
{
	onClose(nullptr);
	CCDirector::sharedDirector()->pushScene(CCTransitionFade::create(0.5f, LevelBrowserLayer::scene(getSearchObject(SearchType::StarAward, ""))));
}

void LevelSearchLayer::onMostRecent(CCObject* sender)
{
	onClose(nullptr);
	CCDirector::sharedDirector()->pushScene(CCTransitionFade::create(0.5f, LevelBrowserLayer::scene(getSearchObject(SearchType::Recent, ""))));
}

void LevelSearchLayer::onMagic(CCObject* sender)
{
	onClose(nullptr);
	CCDirector::sharedDirector()->pushScene(CCTransitionFade::create(0.5f, LevelBrowserLayer::scene(getSearchObject(SearchType::Magic, ""))));
}

void LevelSearchLayer::onTrending(CCObject* sender)
{
	onClose(nullptr);
	CCDirector::sharedDirector()->pushScene(CCTransitionFade::create(0.5f, LevelBrowserLayer::scene(getSearchObject(SearchType::Trending, ""))));
}

void LevelSearchLayer::onMostLikes(CCObject* sender)
{
	onClose(nullptr);
	CCDirector::sharedDirector()->pushScene(CCTransitionFade::create(0.5f, LevelBrowserLayer::scene(getSearchObject(SearchType::MostLiked, ""))));
}

void LevelSearchLayer::onMostDownloaded(CCObject* sender)
{
	onClose(nullptr);
	CCDirector::sharedDirector()->pushScene(CCTransitionFade::create(0.5f, LevelBrowserLayer::scene(getSearchObject(SearchType::MostDownloaded, ""))));
}
