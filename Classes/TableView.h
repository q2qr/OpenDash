#ifndef __TABLE_VIEW_H__
#define __TABLE_VIEW_H__

#include "cocos2d.h"
#include "CCScrollLayerExt.h"
#include "CCIndexPath.h"
#include "TableViewCell.h"

class TableView;

// TODO: enumerator names unknown; deleteTableViewCell commits with value 1
enum TableViewCellEditingStyle {
	kTableViewCellEditingStyleNone = 0,
	kTableViewCellEditingStyleDelete = 1,
};

class TableViewDelegate {
public:
	virtual void willTweenToIndexPath(CCIndexPath& indexPath, TableViewCell* cell, TableView* tableView) {}
	virtual void didEndTweenToIndexPath(CCIndexPath& indexPath, TableView* tableView) {}
	virtual void TableViewWillDisplayCellForRowAtIndexPath(CCIndexPath& indexPath, TableViewCell* cell, TableView* tableView) {}
	virtual void TableViewDidDisplayCellForRowAtIndexPath(CCIndexPath& indexPath, TableViewCell* cell, TableView* tableView) {}
	virtual void TableViewWillReloadCellForRowAtIndexPath(CCIndexPath& indexPath, TableViewCell* cell, TableView* tableView) {}
	virtual float cellHeightForRowAtIndexPath(CCIndexPath& indexPath, TableView* tableView) = 0;
	virtual void didSelectRowAtIndexPath(CCIndexPath& indexPath, TableView* tableView) = 0;
};

class TableViewDataSource {
public:
	virtual int numberOfRowsInSection(unsigned int section, TableView* tableView) = 0;
	virtual unsigned int numberOfSectionsInTableView(TableView* tableView) { return 1; }
	virtual void TableViewCommitCellEditingStyleForRowAtIndexPath(TableView* tableView, TableViewCellEditingStyle style, CCIndexPath& indexPath) {}
	virtual TableViewCell* cellForRowAtIndexPath(CCIndexPath& indexPath, TableView* tableView) = 0;
};

// RobTop's global TableView (not cocos2d::extension::CCTableView)
class TableView : public CCScrollLayerExt, public CCScrollLayerExtDelegate {
public:
	TableView(cocos2d::CCRect rect);
	virtual ~TableView();
	static TableView* create(TableViewDelegate* delegate, TableViewDataSource* dataSource, cocos2d::CCRect rect);

	virtual void onEnter();
	virtual void onExit();
	virtual bool ccTouchBegan(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent);
	virtual void ccTouchMoved(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent);
	virtual void ccTouchEnded(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent);
	virtual void ccTouchCancelled(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent);
	virtual void registerWithTouchDispatcher();
	virtual void scrollWheel(float y, float x);

	void cancelAndStoleTouch(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent);
	TableViewCell* cellForRowAtIndexPath(CCIndexPath& indexPath);
	TableViewCell* cellForTouch(cocos2d::CCTouch* pTouch);
	// returns 2 when the cell lies inside the visible area, 1 otherwise
	int checkBoundaryOfCell(TableViewCell* cell);
	int checkBoundaryOfCell(cocos2d::CCPoint& point, float height);
	void checkBoundaryOfContent(float dt);
	void checkFirstCell(TableViewCell* cell);
	void checkLastCell(TableViewCell* cell);
	void claimTouch(cocos2d::CCTouch* pTouch);
	bool deleteTableViewCell(TableViewCell* cell);
	TableViewCell* dequeueReusableCellWithIdentifier(const char* identifier);
	void initTableViewCells();
	bool isDuplicateIndexPath(CCIndexPath& indexPath);
	TableViewCell* isDuplicateInVisibleCellArray(CCIndexPath* indexPath);
	void reloadData();
	bool removeIndexPathFromPathAddedArray(CCIndexPath& indexPath);
	void scrollToIndexPath(CCIndexPath& indexPath);
	void touchFinish(cocos2d::CCTouch* pTouch);

	CC_SYNTHESIZE(bool, m_isScheduled, IsScheduled); // 0x158
	CC_SYNTHESIZE(cocos2d::CCTouch*, m_beginTouch, BeginTouch); // 0x15c
	CC_SYNTHESIZE(cocos2d::CCPoint, m_beginLocation, BeginLocation); // 0x160
	CC_SYNTHESIZE(cocos2d::CCPoint, m_lastCellPos, LastCellPos); // 0x168
	CC_SYNTHESIZE(cocos2d::CCPoint, m_checkLocation, CheckLocation); // 0x170
	CC_SYNTHESIZE(TableViewCell*, m_touchCell, TouchCell); // 0x178
	CC_SYNTHESIZE(bool, m_editable, Editable); // 0x17c
	CC_SYNTHESIZE(bool, m_isTouch, IsTouch); // 0x17d (shadows CCScrollLayerExt::m_isTouch)
	CC_SYNTHESIZE(cocos2d::CCArray*, m_cellVisibleArray, CellVisibleArray); // 0x180
	CC_SYNTHESIZE(cocos2d::CCArray*, m_cellRemovedArray, CellRemovedArray); // 0x184
	CC_SYNTHESIZE(cocos2d::CCArray*, m_indexPathAddedArray, indexPathAddedArray); // 0x188
	CC_SYNTHESIZE(TableViewDelegate*, m_delegate, Delegate); // 0x18c
	CC_SYNTHESIZE(TableViewDataSource*, m_dataSource, DataSource); // 0x190
	CC_SYNTHESIZE(bool, m_clipsToBounds, ClipsToBounds); // 0x194 (shadows CCScrollLayerExt::m_clipsToBounds)
	CC_SYNTHESIZE(CCIndexPath*, m_scrollingToIndexPath, ScrollingToIndexPath); // 0x198
	CC_SYNTHESIZE(bool, m_touchDispatch, TouchDispatch); // 0x19c (shadows CCScrollLayerExt::m_touchDispatch)

public:
	float m_touchLastY; // 0x1a0
	bool m_inStealingTouch; // 0x1a4

	virtual void scrllViewWillBeginDecelerating(CCScrollLayerExt* layer);
	virtual void scrollViewDidEndDecelerating(CCScrollLayerExt* layer);
	virtual void scrollViewTouchMoving(CCScrollLayerExt* layer);
	virtual void scrollViewDidEndMoving(CCScrollLayerExt* layer);

	CC_SYNTHESIZE(bool, m_stealTouches, StealTouches); // 0x1a5
};

#endif /* __TABLE_VIEW_H__ */
