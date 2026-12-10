#ifndef __CUSTOM_LIST_VIEW_H__
#define __CUSTOM_LIST_VIEW_H__

#include "cocos2d.h"
#include "BoomListView.h"

class CustomListView : public BoomListView {
public:
	CustomListView();
	virtual ~CustomListView();
	static CustomListView* create(cocos2d::CCArray* entries, float height, float width, int page, BoomListType type);

	virtual void setupList();
	virtual TableViewCell* getListCell(const char* identifier);
	virtual void loadCell(TableViewCell* cell, int index);

	void reloadAll();
};

#endif /* __CUSTOM_LIST_VIEW_H__ */
