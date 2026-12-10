#include "GJSongBrowser.h"
#include "MusicDownloadManager.h"
#include "SongInfoObject.h"
#include "CustomListView.h"
#include "GJListLayer.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;

// inlined in create (0x1cc2b0)
GJSongBrowser::GJSongBrowser()
{
	m_page = 0;
	m_nextBtn = nullptr;
	m_prevBtn = nullptr;
	m_pageLabel = nullptr;
	m_songs = nullptr;
	m_levelSettings = nullptr;
}

// 0x1cbbf0
GJSongBrowser::~GJSongBrowser()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
	CC_SAFE_RELEASE(m_songs);
}

// 0x1cc2b0
GJSongBrowser* GJSongBrowser::create(LevelSettingsObject* levelSettings)
{
	GJSongBrowser* ret = new GJSongBrowser();
	if (ret->init(levelSettings)) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return nullptr;
}

// 0x1cc240
bool GJSongBrowser::init(LevelSettingsObject* levelSettings)
{
	if (!GJDropDownLayer::init("Downloaded Songs"))
		return false;
	m_levelSettings = levelSettings;
	loadPage(0);
	return true;
}

// 0x1cb6f0
void GJSongBrowser::customSetup()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCMenu* menu = CCMenu::create();

	m_prevBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png"), nullptr, this, menu_selector(GJSongBrowser::onPrevPage));
	menu->addChild(m_prevBtn);
	m_prevBtn->setPosition(menu->convertToNodeSpace(CCPoint(CCDirector::sharedDirector()->getScreenLeft() + 24, winSize.height * 0.5f)));

	CCSprite* nextSprite = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
	nextSprite->setFlipX(true);
	m_nextBtn = CCMenuItemSpriteExtra::create(nextSprite, nullptr, this, menu_selector(GJSongBrowser::onNextPage));
	menu->addChild(m_nextBtn);
	m_nextBtn->setPosition(menu->convertToNodeSpace(CCPoint(CCDirector::sharedDirector()->getScreenRight() - 24, winSize.height * 0.5f)));

	CCSprite* deleteSprite = CCSprite::createWithSpriteFrameName("GJ_deleteBtn_001.png");
	CCMenuItemSpriteExtra* deleteBtn = CCMenuItemSpriteExtra::create(deleteSprite, nullptr, this, menu_selector(GJSongBrowser::onDeleteAll));
	menu->addChild(deleteBtn);
	float offset = deleteSprite->getTextureRect().size.width * 0.5f + 4;
	deleteBtn->setPosition(menu->convertToNodeSpace(CCPoint(CCDirector::sharedDirector()->getScreenRight() - offset, CCDirector::sharedDirector()->getScreenBottom() + offset)));

	m_internalLayer->addChild(menu, 10);

	m_pageLabel = CCLabelBMFont::create(" ", "goldFont.fnt");
	m_internalLayer->addChild(m_pageLabel);
	m_pageLabel->setPosition(CCPoint(CCDirector::sharedDirector()->getScreenRight() - 7, CCDirector::sharedDirector()->getScreenTop() - 4));
	m_pageLabel->setAnchorPoint(CCPoint(1, 1));
	m_pageLabel->setScale(0.6f);

	m_songs = MusicDownloadManager::sharedState()->getDownloadedSongs();
	m_songs->retain();

	m_listLayer->setOpacity(255);
	m_listLayer->setColor(ccc3(50, 50, 50));
}

// 0x1cbfb0
void GJSongBrowser::loadPage(int page)
{
	m_page = page;
	m_prevBtn->setVisible(page > 0);

	// drop songs whose file is gone
	CCArray* songs = CCArray::createWithCapacity(m_songs->count());
	songs->addObjectsFromArray(m_songs);
	for (unsigned int i = 0; i < songs->count(); i++) {
		SongInfoObject* song = static_cast<SongInfoObject*>(songs->objectAtIndex(i));
		if (!MusicDownloadManager::sharedState()->isSongDownloaded(song->getSongID()))
			m_songs->removeObject(song, true);
		song->setLevelSettings(m_levelSettings);
	}

	CCArray* pageSongs = CCArray::create();
	int start = page * 10;
	int total = m_songs->count();
	if (m_songs->count() != 0) {
		unsigned int index = start;
		for (int i = 10; i != 0; i--) {
			if (index > m_songs->count() - 1)
				break;
			pageSongs->addObject(m_songs->objectAtIndex(index++));
		}
	}

	if (start + pageSongs->count() < m_songs->count())
		m_nextBtn->setVisible(true);
	else
		m_nextBtn->setVisible(false);

	setupPageInfo(total, start, 10);
	setupSongBrowser(pageSongs);
}

// 0x1cbdf0
void GJSongBrowser::setupSongBrowser(CCArray* songs)
{
	m_listLayer->removeChildByTag(9, true);
	CustomListView* list = CustomListView::create(songs, 220, 356, 0, kBoomListTypeCustomSong);
	list->setTag(9);
	m_listLayer->addChild(list, 6);
}

// 0x1cbea0
void GJSongBrowser::setupPageInfo(int total, int start, int perPage)
{
	m_prevBtn->setVisible(start != 0);
	int end = perPage + start;
	m_nextBtn->setVisible(end < total);
	m_pageLabel->setString(CCString::createWithFormat("%i to %i of %i", start + 1, MIN(end, total), total)->getCString());
}

// 0x1cc210
void GJSongBrowser::onNextPage(CCObject* sender)
{
	loadPage(m_page + 1);
}

// 0x1cc1e0
void GJSongBrowser::onPrevPage(CCObject* sender)
{
	loadPage(m_page - 1);
}

// 0x1cb670
void GJSongBrowser::onDeleteAll(CCObject* sender)
{
	FLAlertLayer* alert = FLAlertLayer::create(this, "Delete All", "Delete all downloaded custom songs?\n", "Cancel", "Delete", 360.0f);
	alert->setTag(1);
	alert->show();
}

// 0x1cbd20
void GJSongBrowser::FLAlert_Clicked(FLAlertLayer* layer, bool button2)
{
	if (layer->getTag() != 1 || !button2)
		return;
	CCArray* songs = MusicDownloadManager::sharedState()->getDownloadedSongs();
	for (unsigned int i = 0; i < songs->count(); i++)
		MusicDownloadManager::sharedState()->deleteSong(static_cast<SongInfoObject*>(songs->objectAtIndex(i))->getSongID());
	MusicDownloadManager::sharedState()->clearUnusedSongs(); // 2.011
	exitLayer(nullptr);

}
