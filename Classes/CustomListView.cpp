#include "CustomListView.h"
#include "AchievementCell.h"
#include "StatsCell.h"
#include "StatsObject.h"
#include "SongCell.h"
#include "SongObject.h"
#include "GameManager.h"
#include "GJGameLevel.h"
#include "LevelCell.h"
#include "CommentCell.h"
#include "GJComment.h"
#include "GJScoreCell.h"
#include "GJUserScore.h"
#include "MapPackCell.h"
#include "GJMapPack.h"
#include "CustomSongCell.h"
#include "SongInfoObject.h"
#include "GJMessageCell.h"
#include "GJRequestCell.h"
#include "GJUserCell.h"
#include "GJUserMessage.h"
USING_NS_CC;

CustomListView::CustomListView()
{
}

CustomListView::~CustomListView()
{
}

CustomListView* CustomListView::create(CCArray* entries, float height, float width, int page, BoomListType type)
{
	CustomListView* pRet = new CustomListView();
	if (pRet->init(entries, height, width, page, type)) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

void CustomListView::setupList()
{
	// set when the list should scroll to a remembered row (last played level / own score)
	bool scrollToRow = false;
	int prevIndex = -1;
	int row = 0;

	switch (m_type) {
	case kBoomListTypeAchievement:
		m_itemSeparation = 80.0f;
		m_tableView->reloadData();
		m_tableView->setTopPadding(2.0f);
		break;
	case kBoomListTypeLevel:
	case kBoomListTypeLocalLevel:
		m_itemSeparation = m_type == kBoomListTypeLevel ? 90.0f : 70.0f;
		m_tableView->reloadData();
		m_tableView->setTopPadding(2.0f);
		if (!GameManager::sharedState()->getLastLevelID())
			break;
		{
			int lastLevelID = GameManager::sharedState()->getLastLevelID();
			while ((unsigned int)(prevIndex + 1) < m_entries->count()) {
				GJGameLevel* level = static_cast<GJGameLevel*>(m_entries->objectAtIndex(prevIndex + 1));
				if (lastLevelID == level->getLevelID() || lastLevelID == level->getM_ID()) {
					scrollToRow = true;
					row = prevIndex + 2;
					break;
				}
				prevIndex++;
			}
		}
		break;
	case kBoomListTypeCustomSong:
	case kBoomListTypeMapPack:
		m_itemSeparation = 100.0f;
		m_tableView->reloadData();
		m_tableView->setTopPadding(2.0f);
		break;
	case kBoomListTypeUser:
	case kBoomListTypeBlockedUser:
	case kBoomListTypeFriendRequest:
	case kBoomListTypeMessage:
		// 2.011
		m_itemSeparation = m_type == kBoomListTypeMessage ? 50.0f : 45.0f;
		m_tableView->reloadData();
		m_tableView->setTopPadding(m_entries ? m_entries->count() * 0.5f : 0.0f);
		break;
	case kBoomListTypeScore:
		m_itemSeparation = 60.0f;
		m_tableView->reloadData();
		m_tableView->setTopPadding(m_entries ? m_entries->count() * 0.5f : 20.0f);
		while ((unsigned int)(prevIndex + 1) < m_entries->count()) {
			GJUserScore* score = static_cast<GJUserScore*>(m_entries->objectAtIndex(prevIndex + 1));
			if (score->isCurrentUser()) {
				scrollToRow = true;
				row = prevIndex + 2;
				break;
			}
			prevIndex++;
		}
		break;
	case kBoomListTypeStats:
		m_itemSeparation = 40.0f;
		m_tableView->reloadData();
		m_tableView->setTopPadding(0.0f);
		break;
	case kBoomListTypeGame:
		m_itemSeparation = 117.0f;
		m_tableView->reloadData();
		m_tableView->setTopPadding(0.0f);
		break;
	case kBoomListTypeSong:
		m_itemSeparation = 60.0f;
		m_tableView->reloadData();
		m_tableView->setTopPadding(0.0f);
		break;
	case kBoomListTypeComment:
	case kBoomListTypeAccountComment:
		m_itemSeparation = m_type == kBoomListTypeComment ? 80.0f : 90.0f;

		m_tableView->reloadData();
		m_tableView->setTopPadding(1.0f);
		break;
	default:
		BoomListView::setupList();
		return;
	}

	if (m_entries->count() == 1)
		m_tableView->moveToTopWithOffset(m_itemSeparation);
	else
		m_tableView->moveToTop();

	if (!scrollToRow || m_entries->count() == 1)
		return;

	if (prevIndex * m_itemSeparation > m_height * 0.5f) {
		float y = row * m_itemSeparation - m_height * 0.5f - m_itemSeparation * 0.5f
			+ m_tableView->getContentLayer()->getPosition().y;
		// only the level lists clamp the offset
		if ((m_type == kBoomListTypeLevel || m_type == kBoomListTypeLocalLevel) && y > m_tableView->getMaxY())
			y = m_tableView->getMaxY();
		m_tableView->setContentOffset(ccp(m_tableView->getContentLayer()->getPosition().x, y), false);
	}
}

TableViewCell* CustomListView::getListCell(const char* identifier)
{
	switch (m_type) {
	case kBoomListTypeAchievement:
		return new AchievementCell(identifier, m_width, 80.0f);
	case kBoomListTypeLevel:
		return new LevelCell(identifier, m_width, 90.0f);
	case kBoomListTypeLocalLevel:
		return new LevelCell(identifier, m_width, 70.0f);
	case kBoomListTypeCustomSong:
		return new CustomSongCell(identifier, m_width, 100.0f);
	case kBoomListTypeStats:
		return new StatsCell(identifier, m_width, 40.0f);
	case kBoomListTypeSong:
		return new SongCell(identifier, m_width, 60.0f);
	case kBoomListTypeComment:
		return new CommentCell(identifier, m_width, 80.0f);
	case kBoomListTypeAccountComment:
		return new CommentCell(identifier, m_width, 90.0f);
	case kBoomListTypeScore:
		return new GJScoreCell(identifier, m_width, 60.0f);
	case kBoomListTypeMapPack:
		return new MapPackCell(identifier, m_width, 100.0f);
	case kBoomListTypeUser:
	case kBoomListTypeBlockedUser:
		return new GJUserCell(identifier, m_width, 45.0f);
	case kBoomListTypeFriendRequest:
		return new GJRequestCell(identifier, m_width, 45.0f);
	case kBoomListTypeMessage:
		return new GJMessageCell(identifier, m_width, 50.0f);
	default:
		return BoomListView::getListCell(identifier);
	}
}

void CustomListView::loadCell(TableViewCell* cell, int index)
{
	switch (m_type) {
	case kBoomListTypeStats:
		static_cast<StatsCell*>(cell)->loadFromObject(static_cast<StatsObject*>(m_entries->objectAtIndex(index)));
		static_cast<StatsCell*>(cell)->updateBGColor(index);
		break;
	case kBoomListTypeAchievement:
		static_cast<AchievementCell*>(cell)->loadFromDict(static_cast<CCDictionary*>(m_entries->objectAtIndex(index)));
		static_cast<AchievementCell*>(cell)->updateBGColor(index);
		break;
	case kBoomListTypeCustomSong:
		static_cast<CustomSongCell*>(cell)->loadFromObject(static_cast<SongInfoObject*>(m_entries->objectAtIndex(index)));
		static_cast<CustomSongCell*>(cell)->updateBGColor(index);
		break;
	case kBoomListTypeLevel:
	case kBoomListTypeLocalLevel:
		static_cast<LevelCell*>(cell)->loadFromLevel(static_cast<GJGameLevel*>(m_entries->objectAtIndex(index)));
		static_cast<LevelCell*>(cell)->updateBGColor(index);
		break;
	case kBoomListTypeComment:
	case kBoomListTypeAccountComment:
		static_cast<CommentCell*>(cell)->loadFromComment(static_cast<GJComment*>(m_entries->objectAtIndex(index)));
		static_cast<CommentCell*>(cell)->updateBGColor(index);
		break;
	case kBoomListTypeSong:
		static_cast<SongCell*>(cell)->loadFromObject(static_cast<SongObject*>(m_entries->objectAtIndex(index)));
		static_cast<SongCell*>(cell)->updateBGColor(index);
		break;
	case kBoomListTypeScore:
	{
		// colour first
		GJUserScore* score = static_cast<GJUserScore*>(m_entries->objectAtIndex(index));
		static_cast<GJScoreCell*>(cell)->updateBGColor(index);
		static_cast<GJScoreCell*>(cell)->loadFromScore(score);
	}
		break;
	case kBoomListTypeMapPack:
		static_cast<MapPackCell*>(cell)->loadFromMapPack(static_cast<GJMapPack*>(m_entries->objectAtIndex(index)));
		static_cast<MapPackCell*>(cell)->updateBGColor(index);
		break;
	case kBoomListTypeUser:
	case kBoomListTypeBlockedUser:
	{
		GJUserScore* score = static_cast<GJUserScore*>(m_entries->objectAtIndex(index));
		static_cast<GJUserCell*>(cell)->updateBGColor(index);
		static_cast<GJUserCell*>(cell)->loadFromScore(score);
	}
		break;
	case kBoomListTypeFriendRequest:
	{
		GJUserScore* score = static_cast<GJUserScore*>(m_entries->objectAtIndex(index));
		static_cast<GJRequestCell*>(cell)->updateBGColor(index);
		static_cast<GJRequestCell*>(cell)->loadFromScore(score);
	}
		break;
	case kBoomListTypeMessage:
		static_cast<GJMessageCell*>(cell)->loadFromMessage(static_cast<GJUserMessage*>(m_entries->objectAtIndex(index)));
		static_cast<GJMessageCell*>(cell)->updateBGColor(index);
		break;
	default:
		BoomListView::loadCell(cell, index);

		break;
	}
}

// 2.011: refreshes the visible cells of the lists whose cells can change in place
void CustomListView::reloadAll()
{
	if (!m_tableView || !m_tableView->getCellVisibleArray())
		return;

	CCObject* obj;
	switch (m_type) {
	case kBoomListTypeMapPack:
		CCARRAY_FOREACH(m_tableView->getCellVisibleArray(), obj)
			static_cast<MapPackCell*>(obj)->reloadCell();
		break;
	case kBoomListTypeMessage:
		CCARRAY_FOREACH(m_tableView->getCellVisibleArray(), obj)
			static_cast<GJMessageCell*>(obj)->updateToggle();
		break;
	case kBoomListTypeFriendRequest:
		CCARRAY_FOREACH(m_tableView->getCellVisibleArray(), obj)
			static_cast<GJRequestCell*>(obj)->updateToggle();
		break;
	default:
		break;
	}
}
