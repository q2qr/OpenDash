#include "TableView.h"
USING_NS_CC;

TableView::TableView(CCRect rect) : CCScrollLayerExt(rect)
{
	m_delegate = NULL;
	m_dataSource = NULL;
	m_clipsToBounds = true;
	setTouchEnabled(true);
	setMouseEnabled(true);
	m_showsHorizontalScrollIndicator = false;
	m_showsVerticalScrollIndicator = false;
	m_editable = true;
	m_lockHorizontal = true;
	m_scrollingToIndexPath = NULL;
	m_scrollDelegate = this;
	m_isScheduled = false;

	m_cellRemovedArray = CCArray::create();
	m_cellRemovedArray->retain();
	m_cellVisibleArray = CCArray::create();
	m_cellVisibleArray->retain();
	m_indexPathAddedArray = CCArray::create();
	m_indexPathAddedArray->retain();

	m_touchLastY = 0.0f;
	m_inStealingTouch = false;
	m_stealTouches = false;
}

TableView::~TableView()
{
	removeAllChildrenWithCleanup(true);

	m_cellVisibleArray->removeAllObjects();
	CC_SAFE_DELETE(m_cellVisibleArray);
	m_cellRemovedArray->removeAllObjects();
	CC_SAFE_DELETE(m_cellRemovedArray);
	m_indexPathAddedArray->removeAllObjects();
	CC_SAFE_DELETE(m_indexPathAddedArray);
}

TableView* TableView::create(TableViewDelegate* delegate, TableViewDataSource* dataSource, CCRect rect)
{
	TableView* pRet = new TableView(rect);
	pRet->setDelegate(delegate);
	pRet->setDataSource(dataSource);
	pRet->setPosition(CCPoint(0.0f, 0.0f));
	pRet->autorelease();
	return pRet;
}

void TableView::onEnter()
{
	CCLayer::onEnter();
}

void TableView::onExit()
{
	CCLayer::onExit();
}

void TableView::registerWithTouchDispatcher()
{
	int prio = -138;
	if (CCDirector::sharedDirector()->getTouchDispatcher()->getForcePrio())
		prio = CCDirector::sharedDirector()->getTouchDispatcher()->getTargetPrio() - 1;

	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, prio, false);
}

bool TableView::ccTouchBegan(CCTouch* pTouch, CCEvent* pEvent)
{
	if (!CCScrollLayerExt::ccTouchBegan(pTouch, pEvent))
		return false;

	m_beginTouch = pTouch;
	m_beginLocation = m_checkLocation = CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView());

	if (!getIsScheduled()) {
		schedule(schedule_selector(TableView::checkBoundaryOfContent));
		setIsScheduled(true);
	}

	m_touchLastY = m_beginLocation.y;
	return true;
}

void TableView::ccTouchMoved(CCTouch* pTouch, CCEvent* pEvent)
{
	CCScrollLayerExt::ccTouchMoved(pTouch, pEvent);
	setIsTouch(true);

	CCPoint location = CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView());
	if (m_beginTouch == pTouch) {
		// the binary also computes location - m_checkLocation here and discards it
		m_checkLocation = location;
	}

	if (fabsf(location.y - m_touchLastY) >= 10.0f) {
		m_touchLastY = location.y;
		cancelAndStoleTouch(pTouch, pEvent);
	}
}

void TableView::ccTouchEnded(CCTouch* pTouch, CCEvent* pEvent)
{
	CCScrollLayerExt::ccTouchEnded(pTouch, pEvent);
	touchFinish(pTouch);

	if (getIsScheduled()) {
		unschedule(schedule_selector(TableView::checkBoundaryOfContent));
		setIsScheduled(false);
	}
}

void TableView::ccTouchCancelled(CCTouch* pTouch, CCEvent* pEvent)
{
	if (m_inStealingTouch)
		return;

	CCScrollLayerExt::ccTouchCancelled(pTouch, pEvent);
	touchFinish(pTouch);

	if (getIsScheduled()) {
		unschedule(schedule_selector(TableView::checkBoundaryOfContent));
		setIsScheduled(false);
	}
}

void TableView::cancelAndStoleTouch(CCTouch* pTouch, CCEvent* pEvent)
{
	CCSet* set = new CCSet();
	set->addObject(pTouch);
	set->autorelease();

	m_inStealingTouch = true;
	CCDirector::sharedDirector()->getTouchDispatcher()->touchesCancelled(set, pEvent);
	m_inStealingTouch = false;

	claimTouch(pTouch);
}

void TableView::claimTouch(CCTouch* pTouch)
{
	CCTargetedTouchHandler* handler = (CCTargetedTouchHandler*)CCDirector::sharedDirector()->getTouchDispatcher()->findHandler(this);
	if (!handler->getClaimedTouches()->containsObject(pTouch))
		handler->getClaimedTouches()->addObject(pTouch);
}

void TableView::touchFinish(CCTouch* pTouch)
{
	CCPoint location = CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView());

	if (m_beginTouch == pTouch) {
		CCPoint delta = m_beginLocation - location;

		if (fabsf(delta.x) > 64.0f && 16.0f > fabsf(delta.y) && m_editable) {
			m_touchCell = cellForTouch(pTouch);
			if (m_touchCell)
				m_touchCell->showDeleteButton(!m_touchCell->isDeleteButtonShow());
		}
		else {
			m_touchCell = cellForTouch(pTouch);
			if (m_touchCell && m_delegate && !getIsScrolling())
				m_delegate->didSelectRowAtIndexPath(m_touchCell->m_indexPath, this);
		}
	}

	m_beginLocation = m_checkLocation = CCPointZero;
	setIsTouch(false);
}

TableViewCell* TableView::cellForTouch(CCTouch* pTouch)
{
	CCPoint location = CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView());

	if (!m_cellVisibleArray || !m_cellVisibleArray->count())
		return NULL;

	for (unsigned int i = 0; i < m_cellVisibleArray->count(); i++) {
		TableViewCell* cell = (TableViewCell*)m_cellVisibleArray->objectAtIndex(i);
		if (!cell)
			continue;

		CCPoint local = cell->convertToNodeSpace(location);
		CCRect rect(
			cell->getPosition().x - cell->getContentSize().width * cell->getAnchorPoint().x,
			cell->getPosition().y - cell->getContentSize().height * cell->getAnchorPoint().y,
			cell->getContentSize().width,
			cell->getContentSize().height);
		rect.origin = CCPointZero;

		if (rect.containsPoint(local))
			return cell;
	}

	return NULL;
}

TableViewCell* TableView::cellForRowAtIndexPath(CCIndexPath& indexPath)
{
	for (unsigned int i = 0; i < m_cellVisibleArray->count(); i++) {
		TableViewCell* cell = (TableViewCell*)m_cellVisibleArray->objectAtIndex(i);
		if (cell && cell->m_indexPath.m_section == indexPath.m_section && cell->m_indexPath.m_row == indexPath.m_row)
			return cell;
	}
	return NULL;
}

TableViewCell* TableView::dequeueReusableCellWithIdentifier(const char* identifier)
{
	return NULL;
}

void TableView::scrollToIndexPath(CCIndexPath& indexPath)
{
}

void TableView::scrllViewWillBeginDecelerating(CCScrollLayerExt* layer) {}
void TableView::scrollViewDidEndDecelerating(CCScrollLayerExt* layer) {}
void TableView::scrollViewTouchMoving(CCScrollLayerExt* layer) {}
void TableView::scrollViewDidEndMoving(CCScrollLayerExt* layer) {}

TableViewCell* TableView::isDuplicateInVisibleCellArray(CCIndexPath* indexPath)
{
	if (!m_cellVisibleArray || !m_cellVisibleArray->count())
		return NULL;

	for (unsigned int i = 0; i < m_cellVisibleArray->count(); i++) {
		TableViewCell* cell = (TableViewCell*)m_cellVisibleArray->objectAtIndex(i);
		if (cell->m_indexPath.m_section == indexPath->m_section && cell->m_indexPath.m_row == indexPath->m_row)
			return cell;
	}
	return NULL;
}

bool TableView::isDuplicateIndexPath(CCIndexPath& indexPath)
{
	if (!m_indexPathAddedArray || !m_indexPathAddedArray->count())
		return false;

	for (unsigned int i = 0; i < m_indexPathAddedArray->count(); i++) {
		CCIndexPath* path = (CCIndexPath*)m_indexPathAddedArray->objectAtIndex(i);
		if (path->m_section == indexPath.m_section && path->m_row == indexPath.m_row)
			return true;
	}
	return false;
}

bool TableView::removeIndexPathFromPathAddedArray(CCIndexPath& indexPath)
{
	if (!m_indexPathAddedArray || !m_indexPathAddedArray->count())
		return false;

	for (unsigned int i = 0; i < m_indexPathAddedArray->count(); i++) {
		CCIndexPath* path = (CCIndexPath*)m_indexPathAddedArray->objectAtIndex(i);
		if (path->m_section == indexPath.m_section && path->m_row == indexPath.m_row) {
			m_indexPathAddedArray->removeObject(path, true);
			return true;
		}
	}
	return false;
}

bool TableView::deleteTableViewCell(TableViewCell* cell)
{
	if (!cell)
		return false;

	cell->getContentSize(); // result unused in the binary
	int height = (int)cell->getContentSize().height;
	unsigned int start = cell->m_indexPath.m_row;

	CCIndexPath indexPath;
	indexPath.m_section = cell->m_indexPath.m_section;
	indexPath.m_row = cell->m_indexPath.m_row;

	removeIndexPathFromPathAddedArray(cell->m_indexPath);
	m_contentLayer->removeChild(cell, true);
	m_cellVisibleArray->removeObject(cell, true);

	for (unsigned int i = start; i < m_cellVisibleArray->count(); i++) {
		TableViewCell* below = (TableViewCell*)m_cellVisibleArray->objectAtIndex(i);
		CCPoint pos = below->getPosition();
		below->setPosition(CCPoint(pos.x, height + pos.y));

		CCIndexPath newPath;
		newPath.m_row = below->m_indexPath.m_row - 1;
		newPath.m_section = below->m_indexPath.m_section;
		below->m_indexPath = newPath;
	}

	if (m_dataSource)
		m_dataSource->TableViewCommitCellEditingStyleForRowAtIndexPath(this, kTableViewCellEditingStyleDelete, indexPath);

	return true;
}

void TableView::reloadData()
{
	if (!m_delegate || !m_dataSource)
		return;

	int sections = m_dataSource->numberOfSectionsInTableView(this);
	if (sections <= 0)
		return;

	TableViewCell* prevCell = NULL;
	for (int section = 0; section != sections; section++) {
		int rows = m_dataSource->numberOfRowsInSection(section, this);
		int visibleCount = m_cellVisibleArray->count();
		if (rows <= 0)
			continue;

		for (int row = 0; row != rows; row++) {
			if (row < visibleCount) {
				TableViewCell* cell = (TableViewCell*)m_cellVisibleArray->objectAtIndex(row);
				if (cell) {
					if (m_delegate)
						m_delegate->TableViewWillReloadCellForRowAtIndexPath(cell->m_indexPath, cell, this);
					if (row == 0)
						cell->getPosition(); // result unused in the binary
					prevCell = cell;
					continue;
				}
			}

			CCIndexPath* indexPath = CCIndexPath::CCIndexPathWithSectionRow(section, row);
			float height = m_delegate->cellHeightForRowAtIndexPath(*indexPath, this);

			CCPoint pos;
			float y;
			if (prevCell) {
				pos = CCPoint(prevCell->getPosition().x, prevCell->getPosition().y - height);
				y = pos.y;
			}
			else {
				y = m_contentLayer->getContentSize().height - row * height - height;
				pos.y = y;
			}

			if (0.0f > y && !isDuplicateIndexPath(*indexPath)) {
				CCSize size = m_contentLayer->getContentSize();
				m_contentLayer->setContentSize(CCSize(size.width, size.height - y));

				TableViewCell* prev = NULL;
				for (int i = m_cellVisibleArray->count() - 1; i >= 0; i--) {
					TableViewCell* visible = (TableViewCell*)m_cellVisibleArray->objectAtIndex(i);
					CCPoint visiblePos;
					if (i == (int)m_cellVisibleArray->count() - 1) {
						visiblePos = CCPoint(visible->getPosition().x, 0.0f - y + 1.0f);
						pos = CCPoint(visible->getPosition().x, visiblePos.y - height);
					}
					else {
						visiblePos = CCPoint(visible->getPosition().x, prev->getPosition().y + prev->getContentSize().height);
					}
					visible->setPosition(visiblePos);
					prev = visible;
				}
			}

			TableViewCell* cell = m_dataSource->cellForRowAtIndexPath(*indexPath, this);
			if (!cell)
				continue;

			cell->setAnchorPoint(CCPoint(0.0f, 1.0f));
			cell->setContentSize(CCSize(getContentSize().width, height));
			cell->setPosition(CCPoint(0.0f, pos.y));
			cell->m_indexPath = *indexPath;
			cell->resetDeleteButtonPosition();
			cell->setEditable(getEditable());

			m_cellVisibleArray->addObject(cell);
			m_indexPathAddedArray->addObject(indexPath);

			if (m_delegate)
				m_delegate->TableViewWillDisplayCellForRowAtIndexPath(*indexPath, cell, this);
			m_contentLayer->addChild(cell);
			prevCell = cell;
			if (m_delegate)
				m_delegate->TableViewDidDisplayCellForRowAtIndexPath(*indexPath, cell, this);
		}
	}
}

void TableView::initTableViewCells()
{
	if (!m_delegate || !m_dataSource)
		return;

	int sections = m_dataSource->numberOfSectionsInTableView(this);
	if (sections <= 0)
		return;

	TableViewCell* prevCell = NULL;
	for (int section = 0; section != sections; section++) {
		int rows = m_dataSource->numberOfRowsInSection(section, this);
		if (rows <= 0)
			continue;

		for (int row = 0; row != rows; row++) {
			CCIndexPath* indexPath = CCIndexPath::CCIndexPathWithSectionRow(section, row);
			float height = m_delegate->cellHeightForRowAtIndexPath(*indexPath, this);

			CCPoint pos;
			if (prevCell)
				pos = CCPoint(prevCell->getPosition().x, prevCell->getPosition().y - height);
			else
				pos.y = m_contentLayer->getContentSize().height - row * height - height;

			printf("pos = %f \n", pos.y);
			if (0.0f > pos.y)
				return;
			printf("content height =%f \n", m_contentLayer->getContentSize().height);

			TableViewCell* cell = m_dataSource->cellForRowAtIndexPath(*indexPath, this);
			if (!cell)
				continue;

			cell->setAnchorPoint(CCPoint(0.0f, 1.0f));
			cell->setContentSize(CCSize(getContentSize().width * 0.5f, height));
			cell->setPosition(CCPoint(0.0f, pos.y));
			cell->m_indexPath = *indexPath;
			cell->resetDeleteButtonPosition();
			cell->setEditable(getEditable());

			m_cellVisibleArray->addObject(cell);
			m_indexPathAddedArray->addObject(indexPath);

			if (m_delegate)
				m_delegate->TableViewWillDisplayCellForRowAtIndexPath(*indexPath, cell, this);
			m_contentLayer->addChild(cell);
			prevCell = cell;
			if (m_delegate)
				m_delegate->TableViewDidDisplayCellForRowAtIndexPath(*indexPath, cell, this);
		}
	}
}

int TableView::checkBoundaryOfCell(TableViewCell* cell)
{
	CCPoint pos = cell->getPosition();
	float top = pos.y + cell->getContentSize().height - m_contentLayer->getContentSize().height + m_contentLayer->getPosition().y;
	float bottom = pos.y - m_contentLayer->getContentSize().height + m_contentLayer->getPosition().y;

	if (getContentSize().height >= top && top >= 0.0f)
		return 2;
	if (getContentSize().height < bottom)
		return 1;
	return bottom >= 0.0f ? 2 : 1;
}

int TableView::checkBoundaryOfCell(CCPoint& point, float height)
{
	CCPoint pos = point;
	float top = height + pos.y - m_contentLayer->getContentSize().height + m_contentLayer->getPosition().y;
	float bottom = pos.y - m_contentLayer->getContentSize().height + m_contentLayer->getPosition().y;

	if (getContentSize().height >= top && top >= 0.0f)
		return 2;
	if (getContentSize().height < bottom)
		return 1;
	return bottom >= 0.0f ? 2 : 1;
}

void TableView::checkFirstCell(TableViewCell* cell)
{
	if (checkBoundaryOfCell(cell) == 1)
		return;

	CCPoint pos = cell->getPosition();
	float top = pos.y + cell->getContentSize().height - m_contentLayer->getContentSize().height + m_contentLayer->getPosition().y;
	if (!(getContentSize().height > top))
		return;

	CCIndexPath* indexPath = CCIndexPath::CCIndexPathWithSectionRow(cell->m_indexPath.m_section, cell->m_indexPath.m_row - 1);
	int rows = m_dataSource->numberOfRowsInSection(cell->m_indexPath.m_section, this);
	if (indexPath->m_row < 0 || rows <= indexPath->m_row)
		return;
	if (isDuplicateInVisibleCellArray(indexPath))
		return;

	printf("cell (%d,%d)\n", indexPath->m_section, indexPath->m_row);
	float height = m_delegate->cellHeightForRowAtIndexPath(*indexPath, this);

	TableViewCell* newCell = m_dataSource->cellForRowAtIndexPath(*indexPath, this);
	if (!newCell)
		return;

	newCell->setAnchorPoint(CCPoint(0.0f, 1.0f));
	newCell->setContentSize(CCSize(getContentSize().width, height));
	newCell->setPosition(CCPoint(0.0f, cell->getPosition().y + cell->getContentSize().height));
	newCell->m_indexPath = *indexPath;
	newCell->resetDeleteButtonPosition();
	newCell->setEditable(getEditable());

	m_cellVisibleArray->insertObject(newCell, 0);
	if (!isDuplicateIndexPath(*indexPath))
		m_indexPathAddedArray->insertObject(indexPath, 0);

	if (m_delegate)
		m_delegate->TableViewWillDisplayCellForRowAtIndexPath(*indexPath, newCell, this);
	m_contentLayer->addChild(newCell);
	if (m_delegate)
		m_delegate->TableViewDidDisplayCellForRowAtIndexPath(*indexPath, newCell, this);
}

void TableView::checkLastCell(TableViewCell* cell)
{
	if (checkBoundaryOfCell(cell) == 1)
		return;

	CCPoint pos = cell->getPosition();
	float bottom = pos.y - m_contentLayer->getContentSize().height + m_contentLayer->getPosition().y;
	if (!(bottom > 0.0f))
		return;

	CCIndexPath* indexPath = CCIndexPath::CCIndexPathWithSectionRow(cell->m_indexPath.m_section, cell->m_indexPath.m_row + 1);
	int rows = m_dataSource->numberOfRowsInSection(cell->m_indexPath.m_section, this);
	if (rows <= indexPath->m_row)
		return;
	if (isDuplicateInVisibleCellArray(indexPath))
		return;

	float height = m_delegate->cellHeightForRowAtIndexPath(*indexPath, this);
	TableViewCell* newCell = m_dataSource->cellForRowAtIndexPath(*indexPath, this);

	CCPoint newPos(-getContentSize().width * 0.5f, cell->getPosition().y - height);
	float y = newPos.y;

	if (0.0f > y && !isDuplicateIndexPath(*indexPath)) {
		CCSize size = m_contentLayer->getContentSize();
		m_contentLayer->setContentSize(CCSize(size.width, size.height - y));
		size = m_contentLayer->getContentSize();

		TableViewCell* prev = NULL;
		for (int i = m_cellVisibleArray->count() - 1; i >= 0; i--) {
			TableViewCell* visible = (TableViewCell*)m_cellVisibleArray->objectAtIndex(i);
			CCPoint visiblePos;
			if (i == (int)m_cellVisibleArray->count() - 1) {
				visiblePos = CCPoint(visible->getPosition().x, cell->getPosition().y - y);
				newPos = CCPoint(visible->getPosition().x, visiblePos.y - height);
			}
			else {
				visiblePos = CCPoint(visible->getPosition().x, prev->getPosition().y + prev->getContentSize().height);
			}
			visible->setPosition(visiblePos);
			prev = visible;
		}
	}

	if (!newCell)
		return;

	newCell->setAnchorPoint(CCPoint(0.0f, 1.0f));
	newCell->setContentSize(CCSize(getContentSize().width, height));
	newCell->setPosition(newPos);
	newCell->m_indexPath = *indexPath;
	newCell->resetDeleteButtonPosition();
	newCell->setEditable(getEditable());

	m_cellVisibleArray->addObject(newCell);
	if (!isDuplicateIndexPath(*indexPath))
		m_indexPathAddedArray->addObject(indexPath);

	if (m_delegate)
		m_delegate->TableViewWillDisplayCellForRowAtIndexPath(*indexPath, newCell, this);
	m_contentLayer->addChild(newCell);
	if (m_delegate)
		m_delegate->TableViewDidDisplayCellForRowAtIndexPath(*indexPath, newCell, this);
}

void TableView::checkBoundaryOfContent(float dt)
{
	int count = m_cellVisibleArray->count();

	if (count > 0 && m_cellVisibleArray) {
		TableViewCell* firstCell = (TableViewCell*)m_cellVisibleArray->objectAtIndex(0);
		TableViewCell* lastCell = (TableViewCell*)m_cellVisibleArray->objectAtIndex(count - 1);

		if (count == 1) {
			int rows = m_dataSource->numberOfRowsInSection(firstCell->m_indexPath.m_section, this);
			CCIndexPath firstPath;
			firstPath.m_row = 0;
			firstPath.m_section = 0;
			CCIndexPath lastPath;
			lastPath.m_row = rows - 1;
			lastPath.m_section = 0;

			if (firstCell->m_indexPath.m_section == firstPath.m_section && firstCell->m_indexPath.m_row == firstPath.m_row)
				checkLastCell(lastCell);
			else if (lastCell->m_indexPath.m_section == lastPath.m_section && lastCell->m_indexPath.m_row == lastPath.m_row)
				checkFirstCell(firstCell);
			return;
		}

		checkFirstCell(firstCell);
		checkLastCell(lastCell);
		return;
	}

	int rows = m_dataSource->numberOfRowsInSection(0, this);
	if (!rows)
		return;

	CCPoint contentPos = m_contentLayer->getPosition();
	if (contentPos.y - m_contentLayer->getContentSize().height >= 0.0f) {
		// scrolled past the bottom: append the last row
		CCIndexPath* indexPath = CCIndexPath::CCIndexPathWithSectionRow(0, rows - 1);
		if (rows <= indexPath->m_row)
			return;
		if (isDuplicateInVisibleCellArray(indexPath))
			return;

		float height = m_delegate->cellHeightForRowAtIndexPath(*indexPath, this);
		CCPoint lastPos = getLastCellPos();
		if (checkBoundaryOfCell(lastPos, height) == 1)
			return;

		TableViewCell* cell = m_dataSource->cellForRowAtIndexPath(*indexPath, this);
		if (!cell)
			return;

		cell->setAnchorPoint(CCPoint(0.0f, 1.0f));
		cell->setContentSize(CCSize(getContentSize().width * 0.5f, height));
		cell->setPosition(getLastCellPos());
		cell->m_indexPath = *indexPath;
		cell->resetDeleteButtonPosition();
		cell->setEditable(getEditable());

		if (rows == 1)
			m_cellVisibleArray->insertObject(cell, 0);
		else
			m_cellVisibleArray->addObject(cell);

		if (!isDuplicateIndexPath(*indexPath)) {
			if (rows == 1)
				m_indexPathAddedArray->insertObject(indexPath, 0);
			else
				m_indexPathAddedArray->addObject(indexPath);
		}

		if (m_delegate)
			m_delegate->TableViewWillDisplayCellForRowAtIndexPath(*indexPath, cell, this);
		m_contentLayer->addChild(cell);
		if (m_delegate)
			m_delegate->TableViewDidDisplayCellForRowAtIndexPath(*indexPath, cell, this);
	}
	else if (getContentSize().height >= contentPos.y) {
		// scrolled past the top: prepend the first row
		CCIndexPath* indexPath = CCIndexPath::CCIndexPathWithSectionRow(0, 0);
		if (indexPath->m_row < 0 || rows <= indexPath->m_row)
			return;
		if (isDuplicateInVisibleCellArray(indexPath))
			return;

		float height = m_delegate->cellHeightForRowAtIndexPath(*indexPath, this);
		CCPoint lastPos = getLastCellPos();
		if (checkBoundaryOfCell(lastPos, height) == 1)
			return;

		TableViewCell* cell = m_dataSource->cellForRowAtIndexPath(*indexPath, this);
		if (!cell)
			return;

		cell->setAnchorPoint(CCPoint(0.0f, 1.0f));
		cell->setContentSize(CCSize(getContentSize().width, height));
		cell->setPosition(CCPoint(0.0f, m_contentLayer->getContentSize().height - height));
		cell->m_indexPath = *indexPath;
		cell->resetDeleteButtonPosition();
		cell->setEditable(getEditable());

		m_cellVisibleArray->insertObject(cell, 0);
		if (!isDuplicateIndexPath(*indexPath))
			m_indexPathAddedArray->insertObject(indexPath, 0);

		if (m_delegate)
			m_delegate->TableViewWillDisplayCellForRowAtIndexPath(*indexPath, cell, this);
		m_contentLayer->addChild(cell);
		if (m_delegate)
			m_delegate->TableViewDidDisplayCellForRowAtIndexPath(*indexPath, cell, this);
	}
}

void TableView::scrollWheel(float y, float x)
{
	if (y == 0.0f)
		return;
	scrollLayer(y);
}
