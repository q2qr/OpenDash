#include "CustomSongCell.h"
#include "CustomSongWidget.h"
#include "SongInfoObject.h"
#include "MusicDownloadManager.h"
#include "FMODAudioEngine.h"
#include "GameSoundManager.h"
#include "TableView.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;

// 0x202d20
CustomSongCell::CustomSongCell(const char* identifier, float width, float height) : TableViewCell(identifier, width, height)
{
	init();
}

// 0x1fa7f0
CustomSongCell::~CustomSongCell()
{
}

// 0x1fa5f0
bool CustomSongCell::init()
{
	m_songObject = nullptr;
	return true;
}

// 0x1fad20
void CustomSongCell::draw()
{
	CCSize size = CCSize(m_width, m_height);
	ccDrawColor4B(0, 0, 0, 75);
	glLineWidth(2.0f);
	ccDrawLine(CCPoint(1.0f, size.height), CCPoint(size.width - 1.0f, size.height));
	ccDrawLine(CCPoint(1.0f, 0.0f), CCPoint(size.width - 1.0f, 0.0f));
}

// 0x202dd0
void CustomSongCell::loadFromObject(SongInfoObject* song)
{
	m_mainLayer->removeAllChildrenWithCleanup(true);
	m_songObject = song;

	CustomSongWidget* widget = CustomSongWidget::create(m_songObject, song->getLevelSettings(), true, true, false, false, false);
	m_mainLayer->addChild(widget, 2);
	widget->setPosition(CCPoint(m_width * 0.5f, m_height * 0.5f));
	widget->setReportSongSelect(true);

	CCSprite* deleteSprite = CCSprite::createWithSpriteFrameName("GJ_deleteSongBtn_001.png");
	deleteSprite->setScale(0.8f);
	CCMenuItemSpriteExtra* deleteBtn = CCMenuItemSpriteExtra::create(deleteSprite, nullptr, this, menu_selector(CustomSongCell::onDelete));
	deleteBtn->setSizeMult(1.5f);
	CCMenu* menu = CCMenu::create(deleteBtn, nullptr);
	m_mainLayer->addChild(menu, 3);
	menu->setPosition(CCPoint(m_width * 0.5f - 130, m_height * 0.5f - 24));
}

// 0x1fc430
void CustomSongCell::onDelete(CCObject* sender)
{
	if (m_songObject) {
		std::string path = MusicDownloadManager::sharedState()->pathForSong(m_songObject->getSongID());
		if (FMODAudioEngine::sharedEngine()->isBackgroundMusicPlaying(path))
			GameSoundManager::sharedManager()->stopBackgroundMusic();
		MusicDownloadManager::sharedState()->deleteSong(m_songObject->getSongID());
	}
	m_tableView->deleteTableViewCell(this);
}

// 0x202fc0
void CustomSongCell::updateBGColor(int index)
{
	if (index & 1)
		m_backgroundLayer->setColor(ccc3(50, 50, 50));
	else
		m_backgroundLayer->setColor(ccc3(75, 75, 75));
	m_backgroundLayer->setOpacity(255);
}
