#ifndef _BOOM_LIST_VIEW_H_
#define _BOOM_LIST_VIEW_H_

#include "cocos2d.h"
#include "CCTableView.h"

// values from BoomListView::getListCell / CustomListView::getListCell / CustomListView::loadCell
// TODO: names are descriptive only; 1, 2 and 7 are not referenced by those functions
enum BoomListType {
	kBoomListTypeDefault = 0,
	kBoomListTypeStats = 3,
	kBoomListTypeAchievement = 4,
	kBoomListTypeLevel = 5,
	kBoomListTypeComment = 6,
	kBoomListTypeGame = 8,
	kBoomListTypeSong = 9,
	kBoomListTypeScore = 10,
	kBoomListTypeMapPack = 11,
};

class BoomListView : public cocos2d::CCLayer, public CCTableViewDelegate, public CCTableViewDataSource {
public:
	BoomListView();
	virtual ~BoomListView();
	static BoomListView* create(cocos2d::CCArray* entries, float height, float width, int page, BoomListType type);
	bool init(cocos2d::CCArray* entries, float height, float width, int page, BoomListType type);
	virtual void draw();

	virtual void setupList();
	virtual void ccTableViewWillDisplayCellForRowAtIndexPath(CCIndexPath& indexPath, CCTableViewCell* cell, CCTableView* tableView);
	virtual float cellHeightForRowAtIndexPath(CCIndexPath& indexPath, CCTableView* tableView);
	virtual void didSelectRowAtIndexPath(CCIndexPath& indexPath, CCTableView* tableView);
	virtual int numberOfRowsInSection(unsigned int section, CCTableView* tableView);
	virtual unsigned int numberOfSectionsInCCTableView(CCTableView* tableView);
	virtual CCTableViewCell* cellForRowAtIndexPath(CCIndexPath& indexPath, CCTableView* tableView);
	virtual void ccTableViewCommitCellEditingStyleForRowAtIndexPath(CCTableView* tableView, CCTableViewCellEditingStyle style, CCIndexPath& indexPath);
	virtual void ccTableViewWillReloadCellForRowAtIndexPath(CCIndexPath& indexPath, CCTableViewCell* cell, CCTableView* tableView);
	virtual CCTableViewCell* getListCell(const char* identifier);
	virtual void loadCell(CCTableViewCell* cell, int index);

	CCTableView* m_tableView; // 0x114
	cocos2d::CCArray* m_entries; // 0x118
	BoomListType m_type; // 0x11c
	float m_height; // 0x120
	float m_width; // 0x124
	float m_itemSeparation; // 0x128
	int m_currentPage; // 0x12c
};

#endif
