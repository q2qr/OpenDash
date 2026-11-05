#include "CustomListView.h"
#include "AchievementCell.h"
#include "StatsCell.h"
#include "StatsObject.h"
#include "SongCell.h"
#include "SongObject.h"
#include "GameManager.h"
#include "GJGameLevel.h"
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
		m_itemSeparation = 70.0f;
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
	case kBoomListTypeMapPack:
		m_itemSeparation = 100.0f;
		m_tableView->reloadData();
		m_tableView->setTopPadding(2.0f);
		break;
	case kBoomListTypeScore:
		m_itemSeparation = 50.0f;
		m_tableView->reloadData();
		m_tableView->setTopPadding(20.0f);
		// TODO(GJUserScore::getUserUDID): needed here. The binary walks m_entries looking for the
		// GJUserScore whose getUserUDID() == GameManager::sharedState()->getPlayerUDID():
		//   while ((unsigned int)(prevIndex + 1) < m_entries->count()) {
		//       GJUserScore* score = (GJUserScore*)m_entries->objectAtIndex(prevIndex + 1);
		//       if (score->getUserUDID() == GameManager::sharedState()->getPlayerUDID()) {
		//           scrollToRow = true; row = prevIndex + 2; break;
		//       }
		//       prevIndex++;
		//   }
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
		m_itemSeparation = 78.0f;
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
		// only the level list clamps the offset
		if (m_type == kBoomListTypeLevel && y > m_tableView->getMaxY())
			y = m_tableView->getMaxY();
		m_tableView->setContentOffset(ccp(m_tableView->getContentLayer()->getPosition().x, y), false);
	}
}

CCTableViewCell* CustomListView::getListCell(const char* identifier)
{
	switch (m_type) {
	case kBoomListTypeAchievement:
		return new AchievementCell(identifier, m_width, 80.0f);
	case kBoomListTypeLevel:
		// TODO(LevelCell): class missing; binary: return new LevelCell(identifier, m_width, 70.0f);
		return NULL;
	case kBoomListTypeStats:
		return new StatsCell(identifier, m_width, 40.0f);
	case kBoomListTypeSong:
		return new SongCell(identifier, m_width, 60.0f);
	case kBoomListTypeComment:
		// TODO(CommentCell): class missing; binary: return new CommentCell(identifier, m_width, 78.0f);
		return NULL;
	case kBoomListTypeScore:
		// TODO(GJScoreCell): class missing; binary: return new GJScoreCell(identifier, m_width, 50.0f);
		return NULL;
	case kBoomListTypeMapPack:
		// TODO(MapPackCell): class missing; binary: return new MapPackCell(identifier, m_width, 100.0f);
		return NULL;
	default:
		return BoomListView::getListCell(identifier);
	}
}

void CustomListView::loadCell(CCTableViewCell* cell, int index)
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
	case kBoomListTypeLevel:
		// TODO(LevelCell): class missing; binary:
		// ((LevelCell*)cell)->loadFromLevel((GJGameLevel*)m_entries->objectAtIndex(index));
		// ((LevelCell*)cell)->updateBGColor(index);
		break;
	case kBoomListTypeComment:
		// TODO(CommentCell): class missing; binary:
		// ((CommentCell*)cell)->loadFromComment((GJComment*)m_entries->objectAtIndex(index));
		// ((CommentCell*)cell)->updateBGColor(index);
		break;
	case kBoomListTypeSong:
		static_cast<SongCell*>(cell)->loadFromObject(static_cast<SongObject*>(m_entries->objectAtIndex(index)));
		static_cast<SongCell*>(cell)->updateBGColor(index);
		break;
	case kBoomListTypeScore:
		// TODO(GJScoreCell): class missing; binary (note: colour first):
		// GJUserScore* score = (GJUserScore*)m_entries->objectAtIndex(index);
		// ((GJScoreCell*)cell)->updateBGColor(index);
		// ((GJScoreCell*)cell)->loadFromScore(score);
		break;
	case kBoomListTypeMapPack:
		// TODO(MapPackCell): class missing; binary:
		// ((MapPackCell*)cell)->loadFromMapPack((GJMapPack*)m_entries->objectAtIndex(index));
		// ((MapPackCell*)cell)->updateBGColor(index);
		break;
	default:
		BoomListView::loadCell(cell, index);
		break;
	}
}
