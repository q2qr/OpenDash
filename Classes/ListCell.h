#ifndef __LIST_CELL_H__
#define __LIST_CELL_H__

#include "cocos2d.h"
#include "CCTableViewCell.h"

class ListCell : public CCTableViewCell {
public:
	ListCell(const char* identifier, float width, float height);

	virtual bool init();
	virtual void draw();

	void loadFromObject(cocos2d::CCObject* object, int p1, int p2, int p3); // BoomListView::loadCell passes (entry, index + 1, m_currentPage, index)
	void updateBGColor(int index);

	// TODO: read by draw() but never written by any ListCell function in the binary
	cocos2d::ccColor4B m_lineColor; // 0x150
};

#endif /* __LIST_CELL_H__ */
