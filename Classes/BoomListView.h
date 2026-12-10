#ifndef _BOOM_LIST_VIEW_H_
#define _BOOM_LIST_VIEW_H_

#include "cocos2d.h"
#include "TableView.h"

// values from BoomListView::getListCell / CustomListView::getListCell / CustomListView::loadCell
// TODO: names are descriptive only; 1, 2 and 7 are not referenced by those functions
enum BoomListType {
	kBoomListTypeDefault = 0,
	kBoomListTypeStats = 3,
	kBoomListTypeAchievement = 4,
	// 1.93 numbering (CustomListView::getListCell / loadCell / setupList switch tables)
	kBoomListTypeLevel = 5, // online levels, 90 tall
	kBoomListTypeLocalLevel = 6, // LevelBrowserLayer with SearchType::MyLevels, 70 tall
	kBoomListTypeComment = 7,
	kBoomListTypeGame = 9,
	kBoomListTypeSong = 10,
	kBoomListTypeScore = 11,
	kBoomListTypeMapPack = 12,
	kBoomListTypeCustomSong = 13,
	// 2.011 (CustomListView::getListCell / loadCell / setupList switch tables)
	kBoomListTypeUser = 2, // GJUserCell: friends, sent friend requests
	kBoomListTypeAccountComment = 14, // CommentCell on a ProfilePage
	kBoomListTypeBlockedUser = 15, // GJUserCell: blocked users
	kBoomListTypeFriendRequest = 16, // GJRequestCell
	kBoomListTypeMessage = 17, // GJMessageCell
};

class BoomListView : public cocos2d::CCLayer, public TableViewDelegate, public TableViewDataSource {
public:
	BoomListView();
	virtual ~BoomListView();
	static BoomListView* create(cocos2d::CCArray* entries, float height, float width, int page, BoomListType type);
	bool init(cocos2d::CCArray* entries, float height, float width, int page, BoomListType type);
	virtual void draw();

	virtual void setupList();
	virtual void TableViewWillDisplayCellForRowAtIndexPath(CCIndexPath& indexPath, TableViewCell* cell, TableView* tableView);
	virtual float cellHeightForRowAtIndexPath(CCIndexPath& indexPath, TableView* tableView);
	virtual void didSelectRowAtIndexPath(CCIndexPath& indexPath, TableView* tableView);
	virtual int numberOfRowsInSection(unsigned int section, TableView* tableView);
	virtual unsigned int numberOfSectionsInTableView(TableView* tableView);
	virtual TableViewCell* cellForRowAtIndexPath(CCIndexPath& indexPath, TableView* tableView);
	virtual void TableViewCommitCellEditingStyleForRowAtIndexPath(TableView* tableView, TableViewCellEditingStyle style, CCIndexPath& indexPath);
	virtual void TableViewWillReloadCellForRowAtIndexPath(CCIndexPath& indexPath, TableViewCell* cell, TableView* tableView);
	virtual TableViewCell* getListCell(const char* identifier);
	virtual void loadCell(TableViewCell* cell, int index);

	TableView* m_tableView; // 0x114
	cocos2d::CCArray* m_entries; // 0x118
	BoomListType m_type; // 0x11c
	float m_height; // 0x120
	float m_width; // 0x124
	float m_itemSeparation; // 0x128
	int m_currentPage; // 0x12c
};

#endif
