#include "LevelBrowserLayer.h"
#include "AppDelegate.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "GameLevelManager.h"
#include "GameManager.h"
#include "LocalLevelManager.h"
#include "PlatformToolbox.h"
#include "GameToolbox.h"
#include "GJAccountManager.h"
#include "TextArea.h"
#include "LoadingCircle.h"
#include "CustomListView.h"
#include "GJListLayer.h"
#include "GJMapPack.h"
#include "CreatorLayer.h"
#include "EditLevelLayer.h"
#include "LevelSearchLayer.h"
#include "LeaderboardsLayer.h"
#include "MusicDownloadManager.h"
USING_NS_CC;

// inlined into create in the binary (0x1fb9d0)
LevelBrowserLayer::LevelBrowserLayer()
{
	m_hasEntered = false;
	m_noInternet = nullptr;
	m_refreshBtn = nullptr;
	m_list = nullptr;
	m_nextBtn = nullptr;
	m_prevBtn = nullptr;
	m_levels = nullptr;
	m_searchObject = nullptr;
	m_countText = nullptr;
	m_itemCount = 0;
	m_offset = 0;
	m_perPage = 0;
	m_circle = nullptr;
}

LevelBrowserLayer::~LevelBrowserLayer()
{
	CC_SAFE_RELEASE(m_levels);
	CC_SAFE_RELEASE(m_circle);
	CC_SAFE_RELEASE(m_searchObject);
	GameManager::sharedState()->setLastScene((LastGameScene)7);
	if (GameLevelManager::sharedState()->getDelegate() == this)
		GameLevelManager::sharedState()->setDelegate(nullptr);
}

CCScene* LevelBrowserLayer::scene(GJSearchObject* searchObject)
{
	CCScene* scene = CCScene::create();
	AppDelegate::get()->setScenePointer(scene);
	scene->addChild(LevelBrowserLayer::create(searchObject));
	return scene;
}

LevelBrowserLayer* LevelBrowserLayer::create(GJSearchObject* searchObject)
{
	LevelBrowserLayer* pRet = new LevelBrowserLayer();
	if (pRet->init(searchObject))
	{
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

bool LevelBrowserLayer::init(GJSearchObject* searchObject)
{
	if (!CCLayer::init())
		return false;

	setSearchObject(searchObject);
	GameLevelManager::sharedState()->setLastSearchType(searchObject->getType());
	setKeypadEnabled(true);
	setKeyboardEnabled(true);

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
	sideArtR->setAnchorPoint(ccp(1.0f, 0));
	sideArtR->setPosition(ccp(CCDirector::sharedDirector()->getScreenRight() + 1.0f, CCDirector::sharedDirector()->getScreenBottom() - 1.0f));
	sideArtR->setFlipX(true);
	addChild(sideArtR, 1);

	CCMenuItemSpriteExtra* backBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png"), nullptr, this, menu_selector(LevelBrowserLayer::onBack));
	backBtn->setSizeMult(2.0f);
	CCMenu* backMenu = CCMenu::create(backBtn, nullptr);
	addChild(backMenu, 1);
	backMenu->setPosition(ccp(CCDirector::sharedDirector()->getScreenLeft() + 24.0f, CCDirector::sharedDirector()->getScreenTop() - 23.0f));

	bool controller = PlatformToolbox::isControllerConnected();
	CCMenu* pageMenu = CCMenu::create();
	addChild(pageMenu, 10);
	float pageY = winSize.height * 0.5f;

	m_prevBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName(controller ? "controllerBtn_DPad_Left_001.png" : "GJ_arrow_03_001.png"), nullptr, this, menu_selector(LevelBrowserLayer::onPrevPage));
	pageMenu->addChild(m_prevBtn);
	m_prevBtn->setPosition(pageMenu->convertToNodeSpace(ccp(CCDirector::sharedDirector()->getScreenLeft() + 24.0f, pageY)));

	CCSprite* nextSpr;
	if (controller) {
		nextSpr = CCSprite::createWithSpriteFrameName("controllerBtn_DPad_Right_001.png");
	}
	else {
		nextSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
		nextSpr->setFlipX(true);
	}
	m_nextBtn = CCMenuItemSpriteExtra::create(nextSpr, nullptr, this, menu_selector(LevelBrowserLayer::onNextPage));
	pageMenu->addChild(m_nextBtn);
	m_nextBtn->setPosition(pageMenu->convertToNodeSpace(ccp(CCDirector::sharedDirector()->getScreenRight() - 24.0f, pageY)));

	m_prevBtn->setVisible(false);
	m_nextBtn->setVisible(false);

	m_circle = LoadingCircle::create();
	m_circle->setTargetScene(this);
	m_circle->setDarkOverlay(false);
	m_circle->retain();
	m_circle->show();
	m_circle->setVisible(false);

	m_countText = CCLabelBMFont::create(" ", "goldFont.fnt");
	addChild(m_countText);
	m_countText->setPosition(ccp(CCDirector::sharedDirector()->getScreenRight() - 7.0f, CCDirector::sharedDirector()->getScreenTop() - 4.0f));
	m_countText->setAnchorPoint(ccp(1.0f, 1.0f));
	m_countText->setScale(0.6f);

	m_noInternet = TextArea::create("No <cg>Internet</c> connection!", "bigFont.fnt", 1.0f, 600.0f, ccp(0.5f, 1.0f), 20.0f, false);
	m_noInternet->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 10.0f));
	m_noInternet->setScale(0.6f);
	addChild(m_noInternet, 2);
	m_noInternet->setVisible(false);

	bool addInfo = true;
	if (m_searchObject && m_searchObject->getType() == SearchType::MyLevels)
	{
		addInfo = false;
		CCMenu* newMenu = CCMenu::create();
		addChild(newMenu, 2);

		CCSprite* newSpr = CCSprite::createWithSpriteFrameName("GJ_newBtn_001.png");
		newMenu->addChild(CCMenuItemSpriteExtra::create(newSpr, nullptr, this, menu_selector(LevelBrowserLayer::onNew)));
		// the binary positions the menu twice; the second position wins
		newMenu->setPosition(ccp(winSize.width * 0.5f, (winSize.height - 220.0f) * 0.5f - 4.0f));
		float offset = newSpr->getTextureRect().size.width * 0.5f + 4.0f;
		newMenu->setPosition(ccp(CCDirector::sharedDirector()->getScreenRight() - offset, CCDirector::sharedDirector()->getScreenBottom() + offset));

		if (GameManager::sharedState()->getPlayerUserID() || GJAccountManager::sharedState()->getAccountID())
		{
			CCMenuItemSpriteExtra* myServerBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_myServerBtn_001.png"), nullptr, this, menu_selector(LevelBrowserLayer::onMyOnlineLevels));
			newMenu->addChild(myServerBtn);
			myServerBtn->setPosition(newMenu->convertToNodeSpace(ccp(CCDirector::sharedDirector()->getScreenLeft() + offset, CCDirector::sharedDirector()->getScreenBottom() + offset)));
		}
	}
	else if (m_searchObject && m_searchObject->getType() == SearchType::SavedLevels)
	{
		CCMenu* deleteMenu = CCMenu::create();
		addChild(deleteMenu, 2);

		CCSprite* deleteSpr = CCSprite::createWithSpriteFrameName("GJ_deleteBtn_001.png");
		deleteMenu->addChild(CCMenuItemSpriteExtra::create(deleteSpr, nullptr, this, menu_selector(LevelBrowserLayer::onDeleteAll)));
		// positioned twice like the new button above
		deleteMenu->setPosition(ccp(winSize.width * 0.5f, (winSize.height - 220.0f) * 0.5f - 4.0f));
		float offset = deleteSpr->getTextureRect().size.width * 0.5f + 4.0f;
		deleteMenu->setPosition(ccp(CCDirector::sharedDirector()->getScreenRight() - offset, CCDirector::sharedDirector()->getScreenBottom() + offset));
	}
	else if (m_searchObject && m_searchObject->getType() != SearchType::MapPack
		&& m_searchObject->getType() != (SearchType)10 && m_searchObject->getType() != (SearchType)14)
	{
		CCMenu* refreshMenu = CCMenu::create();
		addChild(refreshMenu, 2);

		CCSprite* refreshSpr = CCSprite::createWithSpriteFrameName("GJ_updateBtn_001.png");
		m_refreshBtn = CCMenuItemSpriteExtra::create(refreshSpr, nullptr, this, menu_selector(LevelBrowserLayer::onRefresh));
		refreshMenu->addChild(m_refreshBtn);
		m_refreshBtn->setVisible(false);
		float offset = refreshSpr->getTextureRect().size.width * 0.5f + 4.0f;
		refreshMenu->setPosition(ccp(CCDirector::sharedDirector()->getScreenRight() - offset, CCDirector::sharedDirector()->getScreenBottom() + offset));
	}

	if (addInfo)
	{
		CCMenu* infoMenu = CCMenu::create();
		addChild(infoMenu, 2);
		CCMenuItemSpriteExtra* infoBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png"), nullptr, this, menu_selector(LevelBrowserLayer::onInfo));
		infoBtn->setSizeMult(2.0f);
		infoMenu->addChild(infoBtn);
		infoMenu->setPosition(ccp(CCDirector::sharedDirector()->getScreenLeft() + 30.0f, CCDirector::sharedDirector()->getScreenBottom() + 30.0f));
	}

	if (controller)
	{
		GameToolbox::addBackButton(this, backBtn);
		GameToolbox::addRThumbScrollButton(this);
	}

	loadPage(searchObject);

	return true;
}

void LevelBrowserLayer::onEnter()
{
	CCLayer::onEnter();
	if (m_hasEntered && m_searchObject)
	{
		SearchType type = m_searchObject->getType();
		if (type == SearchType::MapPack)
		{
			// TODO: 2.011 calls CustomListView::reloadAll() (0x258cb0) on m_list->getListView() when it is set;
			// reloadAll is not ported yet.
		}
		else if (type != SearchType::MyLevels)
		{
			loadPage(m_searchObject);
		}
	}
	m_hasEntered = true;
}

void LevelBrowserLayer::onEnterTransitionDidFinish()
{
	CCLayer::onEnterTransitionDidFinish();
}

void LevelBrowserLayer::onRefresh(CCObject* sender)
{
	if (!m_searchObject)
		return;
	GameLevelManager::sharedState()->resetTimerForKey(m_searchObject->getKey());
	loadPage(m_searchObject);
	if (m_refreshBtn)
		m_refreshBtn->setVisible(false);
}

void LevelBrowserLayer::setSearchObject(GJSearchObject* searchObject)
{
	if (m_searchObject == searchObject)
		return;
	CC_SAFE_RETAIN(searchObject);
	CC_SAFE_RELEASE(m_searchObject);
	m_searchObject = searchObject;
}

bool LevelBrowserLayer::isCorrect(char const* key)
{
	if (!m_searchObject)
		return false;
	return std::string(key) == std::string(m_searchObject->getKey());
}

void LevelBrowserLayer::loadPage(GJSearchObject* searchObject)
{
	setSearchObject(searchObject);
	std::string key = m_searchObject->getKey();
	m_circle->setVisible(true);
	if (m_refreshBtn)
		m_refreshBtn->setVisible(false);
	m_prevBtn->setVisible(m_searchObject->getPage() > 0);

	SearchType type = m_searchObject->getType();
	if (type == SearchType::MyLevels || type == SearchType::SavedLevels)
	{
		CCArray* levels;
		if (type == SearchType::MyLevels)
			levels = LocalLevelManager::sharedState()->getLocalLevels();
		else
			levels = GameLevelManager::sharedState()->getSavedLevels();

		CCArray* pageLevels = CCArray::create();
		int page = m_searchObject->getPage();
		int total = levels->count();
		unsigned int offset = page * 10;
		if (levels && levels->count())
		{
			unsigned int i = offset;
			for (int n = 10; n && i <= levels->count() - 1; n--, i++)
				pageLevels->addObject(levels->objectAtIndex(i));
		}
		m_nextBtn->setVisible(pageLevels->count() + offset < levels->count());

		setupPageInfo(GameLevelManager::sharedState()->createPageInfo(total, offset, 10), key.c_str());
		loadLevelsFinished(pageLevels, key.c_str());

		if (m_itemCount == 0)
		{
			m_countText->setVisible(false);
			CCSize winSize = CCDirector::sharedDirector()->getWinSize();
			TextArea* text;
			if (type == SearchType::SavedLevels)
			{
				text = TextArea::create(" ", "bigFont.fnt", 1.0f, 600.0f, ccp(0.5f, 1.0f), 20.0f, false);
				text->setLineSpace(40.0f);
				text->setString("You have not <cg>downloaded</c> any <cl>levels</c> yet!");
			}
			else
			{
				text = TextArea::create("Tap <cg>New</c> to create a <cl>level</c>!", "bigFont.fnt", 1.0f, 600.0f, ccp(0.5f, 1.0f), 20.0f, false);
			}
			text->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 10.0f));
			text->setScale(0.6f);
			addChild(text);
		}
		else
		{
			m_countText->setVisible(true);
		}
	}
	else
	{
		m_nextBtn->setVisible(GameLevelManager::sharedState()->getStoredOnlineLevels(m_searchObject->getNextPageKey()) != nullptr);

		CCArray* stored = GameLevelManager::sharedState()->getStoredOnlineLevels(key.c_str());
		if (stored)
		{
			setupPageInfo(GameLevelManager::sharedState()->getPageInfo(key.c_str()), key.c_str());
			loadLevelsFinished(stored, key.c_str());
		}
		else
		{
			setupLevelBrowser(nullptr);
			GameLevelManager::sharedState()->setDelegate(this);
			if (type == (SearchType)14)
				GameLevelManager::sharedState()->getUsers(searchObject);
			else if (type == SearchType::MapPack)
				GameLevelManager::sharedState()->getMapPacks(searchObject);
			else
				GameLevelManager::sharedState()->getOnlineLevels(searchObject);
			m_countText->setString(" ");
		}
	}

	GameLevelManager::sharedState()->setLastSearchKey(key);
	if (m_searchObject->getType() == SearchType::MapPack)
		GameLevelManager::sharedState()->setLastSearchKey2(key);
}

void LevelBrowserLayer::setupLevelBrowser(CCArray* levels)
{
	if (m_list)
	{
		m_list->removeMeAndCleanup();
		m_list = nullptr;
	}

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	BoomListType listType = m_searchObject->getType() == SearchType::MapPack ? kBoomListTypeMapPack
		: (m_searchObject->getType() == SearchType::MyLevels ? kBoomListTypeLocalLevel
		: (m_searchObject->getType() == (SearchType)14 ? kBoomListTypeScore : kBoomListTypeLevel));
	CustomListView* listView = nullptr;
	if (levels)
		listView = CustomListView::create(levels, 220.0f, 356.0f, 0, listType);

	// the binary keeps the pack name's c_str() after its temporary string dies (COW keeps it alive)
	std::string title;
	if (!m_searchObject)
		title = "Online Levels";
	else if (m_searchObject->getType() == SearchType::SavedLevels)
		title = "Saved Levels";
	else if (m_searchObject->getType() == (SearchType)14)
		title = "Find Users";
	else if (m_searchObject->getType() == SearchType::MyLevels)
		title = "My Levels";
	else if (m_searchObject->getType() == SearchType::MapPack)
		title = "Map Packs";
	else
	{
		bool found = false;
		// SearchType 5 (geode: UsersLevels)
		if (m_searchObject->getType() == (SearchType)5
			&& atoi(m_searchObject->getString().c_str()) == GameManager::sharedState()->getPlayerUserID())
		{
			title = "My Online Levels";
			found = true;
		}
		if (!found && m_searchObject->getType() == (SearchType)5
			&& std::string("-") != GameLevelManager::sharedState()->userNameForUserID(atoi(m_searchObject->getString().c_str())))
		{
			title = CCString::createWithFormat("%ss Levels", GameLevelManager::sharedState()->userNameForUserID(atoi(m_searchObject->getString().c_str())).c_str())->getCString();
			found = true;
		}
		if (!found)
		{
			if (m_searchObject->getType() == SearchType::Featured)
				title = "Featured Levels";
			else
			{
				title = "Online Levels";
				// SearchType 10 (geode: MapPackOnClick)
				if (m_searchObject->getType() == (SearchType)10)
				{
					GJMapPack* pack = GameLevelManager::sharedState()->getSavedMapPack(GameLevelManager::sharedState()->getLastMapPackID());
					if (pack)
						title = pack->getPackName();
				}
			}
		}
	}

	m_list = GJListLayer::create(listView, title.c_str(), ccc4(191, 114, 62, 255), 356.0f, 220.0f);
	addChild(m_list);
	m_list->setPosition(ccp((winSize.width - 356.0f) * 0.5f, (winSize.height - 220.0f) * 0.5f - 10.0f + 5.0f));
}

void LevelBrowserLayer::loadLevelsFinished(CCArray* levels, char const* key)
{
	if (!isCorrect(key))
		return;
	CC_SAFE_RELEASE(m_levels);
	m_levels = levels;
	levels->retain();
	setupLevelBrowser(m_levels);
	m_circle->setVisible(false);
	m_noInternet->setVisible(false);
	if (m_refreshBtn)
		m_refreshBtn->setVisible(true);
}

void LevelBrowserLayer::loadLevelsFailed(char const* key)
{
	if (!isCorrect(key))
		return;
	m_circle->setVisible(false);
	if (!PlatformToolbox::isNetworkAvailable())
		m_noInternet->setVisible(true);
	if (m_refreshBtn)
		m_refreshBtn->setVisible(true);
}

void LevelBrowserLayer::setupPageInfo(std::string pageInfo, char const* key)
{
	if (!isCorrect(key))
		return;

	CCArray* parts = splitToCCArray(pageInfo, ":");
	if (parts->count() <= 2)
		return;

	m_itemCount = static_cast<CCString*>(parts->objectAtIndex(0))->intValue();
	m_offset = static_cast<CCString*>(parts->objectAtIndex(1))->intValue();
	m_perPage = static_cast<CCString*>(parts->objectAtIndex(2))->intValue();

	m_prevBtn->setVisible(m_offset != 0);
	m_nextBtn->setVisible(m_offset + m_perPage < m_itemCount);
	updateLevelsLabel();
	if (m_searchObject)
		m_searchObject->setTotal(m_itemCount);
}

void LevelBrowserLayer::updateLevelsLabel()
{
	int last = m_offset + m_perPage;
	if (last > m_itemCount)
		last = m_itemCount;
	m_countText->setString(CCString::createWithFormat("%i to %i of %i", m_offset + 1, last, m_itemCount)->getCString());
}

void LevelBrowserLayer::onNew(CCObject* sender)
{
	GJGameLevel* level = GameLevelManager::sharedState()->createNewLevel();
	GameLevelManager::sharedState()->setCreatedNewLevel(true);
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, EditLevelLayer::scene(level)));
}

void LevelBrowserLayer::onMyOnlineLevels(CCObject* sender)
{
	GameManager::sharedState()->setLastScene2(LastGameScene::EditorLevels);
	std::string userID = CCString::createWithFormat("%i", GameManager::sharedState()->getPlayerUserID())->getCString();
	// SearchType 5 (geode: UsersLevels)
	CCScene* scene = LevelBrowserLayer::scene(GJSearchObject::create((SearchType)5, userID));
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, scene));
}

void LevelBrowserLayer::onBack(CCObject* sender)
{
	setKeypadEnabled(false);
	GameManager::sharedState()->safePopScene();
}

void LevelBrowserLayer::keyBackClicked()
{
	onBack(nullptr);
}

void LevelBrowserLayer::keyDown(enumKeyCodes key)
{
	switch (key) {
	case KEY_Right:
	case 0x3f6: // controller DPad right
		if (m_nextBtn->isVisible())
			onNextPage(nullptr);
		break;
	case KEY_Left:
	case 0x3f5: // controller DPad left
		if (m_prevBtn->isVisible())
			onPrevPage(nullptr);
		break;
	default:
		CCLayer::keyDown(key);
		break;
	}
}

void LevelBrowserLayer::onInfo(CCObject* sender)
{
	FLAlertLayer::create(nullptr, "Info",
		"<cg>Green</c> users are unregistered.\n<cy>Gold</c> users are unique registered.\n<cl>Blue</c> songs are official.\n<cp>Purple</c> songs are custom.",
		"OK", nullptr, 360.0f)->show();
}

void LevelBrowserLayer::onDeleteAll(CCObject* sender)
{
	FLAlertLayer* alert = FLAlertLayer::create(this, "Delete All",
		"Delete all saved online levels?\n<cy>Stats and progress will be saved</c>",
		"Cancel", "Delete", 360.0f);
	alert->setTag(1);
	alert->show();
}

void LevelBrowserLayer::FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked)
{
	if (layer->getTag() != 1 || !button2Clicked)
		return;

	CCArray* levels = GameLevelManager::sharedState()->getSavedLevels();
	for (unsigned int i = 0; i < levels->count(); i++)
		GameLevelManager::sharedState()->deleteLevel((GJGameLevel*)levels->objectAtIndex(i));

	MusicDownloadManager::sharedState()->clearUnusedSongs();
	setKeypadEnabled(false);
	GameManager::sharedState()->safePopScene();
}

void LevelBrowserLayer::onNextPage(CCObject* sender)
{
	GameManager::sharedState()->setLastLevelID(0);
	loadPage(m_searchObject->getNextPageObject());
}

void LevelBrowserLayer::onPrevPage(CCObject* sender)
{
	GameManager::sharedState()->setLastLevelID(0);
	loadPage(m_searchObject->getPrevPageObject());
}
