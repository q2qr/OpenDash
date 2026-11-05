#ifndef __CC_TABLE_VIEW_H__
#define __CC_TABLE_VIEW_H__

#include "cocos2d.h"
#include "CCScrollLayerExt.h"
#include "CCIndexPath.h"
#include "CCTableViewCell.h"

class CCTableView;

// TODO: enumerator names unknown; deleteCCTableViewCell commits with value 1
enum CCTableViewCellEditingStyle {
	kCCTableViewCellEditingStyleNone = 0,
	kCCTableViewCellEditingStyleDelete = 1,
};

class CCTableViewDelegate {
public:
	virtual void willTweenToIndexPath(CCIndexPath& indexPath, CCTableViewCell* cell, CCTableView* tableView) {}
	virtual void didEndTweenToIndexPath(CCIndexPath& indexPath, CCTableView* tableView) {}
	virtual void ccTableViewWillDisplayCellForRowAtIndexPath(CCIndexPath& indexPath, CCTableViewCell* cell, CCTableView* tableView) {}
	virtual void ccTableViewDidDisplayCellForRowAtIndexPath(CCIndexPath& indexPath, CCTableViewCell* cell, CCTableView* tableView) {}
	virtual void ccTableViewWillReloadCellForRowAtIndexPath(CCIndexPath& indexPath, CCTableViewCell* cell, CCTableView* tableView) {}
	virtual float cellHeightForRowAtIndexPath(CCIndexPath& indexPath, CCTableView* tableView) = 0;
	virtual void didSelectRowAtIndexPath(CCIndexPath& indexPath, CCTableView* tableView) = 0;
};

class CCTableViewDataSource {
public:
	virtual int numberOfRowsInSection(unsigned int section, CCTableView* tableView) = 0;
	virtual unsigned int numberOfSectionsInCCTableView(CCTableView* tableView) { return 1; }
	virtual void ccTableViewCommitCellEditingStyleForRowAtIndexPath(CCTableView* tableView, CCTableViewCellEditingStyle style, CCIndexPath& indexPath) {}
	virtual CCTableViewCell* cellForRowAtIndexPath(CCIndexPath& indexPath, CCTableView* tableView) = 0;
};

// RobTop's global CCTableView (not cocos2d::extension::CCTableView)
class CCTableView : public CCScrollLayerExt, public CCScrollLayerExtDelegate {
public:
	CCTableView(cocos2d::CCRect rect);
	virtual ~CCTableView();
	static CCTableView* create(CCTableViewDelegate* delegate, CCTableViewDataSource* dataSource, cocos2d::CCRect rect);

	virtual void onEnter();
	virtual void onExit();
	virtual bool ccTouchBegan(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent);
	virtual void ccTouchMoved(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent);
	virtual void ccTouchEnded(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent);
	virtual void ccTouchCancelled(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent);
	virtual void registerWithTouchDispatcher();

	void cancelAndStoleTouch(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent);
	CCTableViewCell* cellForRowAtIndexPath(CCIndexPath& indexPath);
	CCTableViewCell* cellForTouch(cocos2d::CCTouch* pTouch);
	// returns 2 when the cell lies inside the visible area, 1 otherwise
	int checkBoundaryOfCell(CCTableViewCell* cell);
	int checkBoundaryOfCell(cocos2d::CCPoint& point, float height);
	void checkBoundaryOfContent(float dt);
	void checkFirstCell(CCTableViewCell* cell);
	void checkLastCell(CCTableViewCell* cell);
	void claimTouch(cocos2d::CCTouch* pTouch);
	bool deleteCCTableViewCell(CCTableViewCell* cell);
	CCTableViewCell* dequeueReusableCellWithIdentifier(const char* identifier);
	void initCCTableViewCells();
	bool isDuplicateIndexPath(CCIndexPath& indexPath);
	CCTableViewCell* isDuplicateInVisibleCellArray(CCIndexPath* indexPath);
	void reloadData();
	bool removeIndexPathFromPathAddedArray(CCIndexPath& indexPath);
	void scrollToIndexPath(CCIndexPath& indexPath);
	void touchFinish(cocos2d::CCTouch* pTouch);

	CC_SYNTHESIZE(bool, m_isScheduled, IsScheduled); // 0x158
	CC_SYNTHESIZE(cocos2d::CCTouch*, m_beginTouch, BeginTouch); // 0x15c
	CC_SYNTHESIZE(cocos2d::CCPoint, m_beginLocation, BeginLocation); // 0x160
	CC_SYNTHESIZE(cocos2d::CCPoint, m_lastCellPos, LastCellPos); // 0x168
	CC_SYNTHESIZE(cocos2d::CCPoint, m_checkLocation, CheckLocation); // 0x170
	CC_SYNTHESIZE(CCTableViewCell*, m_touchCell, TouchCell); // 0x178
	CC_SYNTHESIZE(bool, m_editable, Editable); // 0x17c
	CC_SYNTHESIZE(bool, m_isTouch, IsTouch); // 0x17d (shadows CCScrollLayerExt::m_isTouch)
	CC_SYNTHESIZE(cocos2d::CCArray*, m_cellVisibleArray, CellVisibleArray); // 0x180
	CC_SYNTHESIZE(cocos2d::CCArray*, m_cellRemovedArray, CellRemovedArray); // 0x184
	CC_SYNTHESIZE(cocos2d::CCArray*, m_indexPathAddedArray, indexPathAddedArray); // 0x188
	CC_SYNTHESIZE(CCTableViewDelegate*, m_delegate, Delegate); // 0x18c
	CC_SYNTHESIZE(CCTableViewDataSource*, m_dataSource, DataSource); // 0x190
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

#endif /* __CC_TABLE_VIEW_H__ */
