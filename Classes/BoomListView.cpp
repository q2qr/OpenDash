#include "BoomListView.h"
#include "ListCell.h"
#include "GameCell.h"
USING_NS_CC;

BoomListView::BoomListView()
{
	m_tableView = NULL;
	m_entries = NULL;
	m_type = kBoomListTypeDefault;
	m_height = 0.0f;
	m_width = 0.0f;
	m_itemSeparation = 0.0f;
	m_currentPage = 0;
}

BoomListView::~BoomListView()
{
	if (m_entries)
		m_entries->release();
}

BoomListView* BoomListView::create(CCArray* entries, float height, float width, int page, BoomListType type)
{
	BoomListView* pRet = new BoomListView();
	if (pRet->init(entries, height, width, page, type)) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

bool BoomListView::init(CCArray* entries, float height, float width, int page, BoomListType type)
{
	if (!CCLayer::init())
		return false;

	m_entries = entries;
	m_entries->retain();
	m_height = height;
	m_width = width;
	m_currentPage = page;

	setTouchEnabled(true);
	setContentSize(CCSize(m_width, m_height));

	m_tableView = CCTableView::create(this, this, CCRect(0, 0, m_width, m_height));
	addChild(m_tableView);

	m_type = type;
	setupList();

	if (m_height > m_entries->count() * m_itemSeparation)
		m_tableView->setTouchEnabled(false);

	m_tableView->setBottomPadding(2.0f);
	return true;
}

void BoomListView::draw()
{
}

void BoomListView::setupList()
{
	if (m_type == kBoomListTypeGame) {
		m_itemSeparation = 117.0f;
		m_tableView->reloadData();
		m_tableView->setTopPadding(5.0f);
	}
	else {
		m_itemSeparation = 40.0f;
		m_tableView->reloadData();
		m_tableView->setTopPadding(30.0f);
	}

	if (m_entries->count() == 1)
		m_tableView->moveToTopWithOffset(m_itemSeparation);
	else
		m_tableView->moveToTop();
}

void BoomListView::ccTableViewWillDisplayCellForRowAtIndexPath(CCIndexPath& indexPath, CCTableViewCell* cell, CCTableView* tableView)
{
}

float BoomListView::cellHeightForRowAtIndexPath(CCIndexPath& indexPath, CCTableView* tableView)
{
	return m_itemSeparation;
}

void BoomListView::didSelectRowAtIndexPath(CCIndexPath& indexPath, CCTableView* tableView)
{
}

int BoomListView::numberOfRowsInSection(unsigned int section, CCTableView* tableView)
{
	return m_entries->count();
}

unsigned int BoomListView::numberOfSectionsInCCTableView(CCTableView* tableView)
{
	return 1;
}

CCTableViewCell* BoomListView::cellForRowAtIndexPath(CCIndexPath& indexPath, CCTableView* tableView)
{
	int row = indexPath.m_row;
	CCTableViewCell* cell = tableView->dequeueReusableCellWithIdentifier("cell-identifier");
	if (!cell) {
		cell = getListCell("cell-identifier");
		cell->autorelease();
		cell->m_tableView = m_tableView;
	}
	loadCell(cell, row);
	return cell;
}

void BoomListView::ccTableViewCommitCellEditingStyleForRowAtIndexPath(CCTableView* tableView, CCTableViewCellEditingStyle style, CCIndexPath& indexPath)
{
}

void BoomListView::ccTableViewWillReloadCellForRowAtIndexPath(CCIndexPath& indexPath, CCTableViewCell* cell, CCTableView* tableView)
{
}

CCTableViewCell* BoomListView::getListCell(const char* identifier)
{
	if (m_type == kBoomListTypeGame)
		return new GameCell(identifier, m_width, 117.0f);
	return new ListCell(identifier, m_width, 40.0f);
}

void BoomListView::loadCell(CCTableViewCell* cell, int index)
{
	if (m_type == kBoomListTypeGame) {
		CCString* str = static_cast<CCString*>(m_entries->objectAtIndex(index));
		static_cast<GameCell*>(cell)->loadFromString(str->getCString());
	}
	else {
		static_cast<ListCell*>(cell)->loadFromObject(m_entries->objectAtIndex(index), index + 1, m_currentPage, index);
	}
}
