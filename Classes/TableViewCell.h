#ifndef __TABLE_VIEW_CELL_H__
#define __TABLE_VIEW_CELL_H__

#include "cocos2d.h"
#include "CCIndexPath.h"
#include <string>

class TableView;

// RobTop's global TableViewCell (not cocos2d::extension::CCTableViewCell)
class TableViewCell : public cocos2d::CCLayer {
public:
	TableViewCell(const char* identifier, float width, float height);
	virtual ~TableViewCell();

	void deleteButtonSelector(cocos2d::CCObject* sender);
	bool isDeleteButtonShow();
	void resetDeleteButtonPosition();
	void showDeleteButton(bool show);
	void updateVisibility();

	cocos2d::CCMenu* m_deleteMenu; // 0x118
	TableView* m_tableView; // 0x11c
	CCIndexPath m_indexPath; // 0x120

	CC_SYNTHESIZE(bool, m_editable, Editable); // 0x140
	CC_SYNTHESIZE(cocos2d::ccColor3B, m_delBtnColor, DelBtnColor); // 0x141
	CC_SYNTHESIZE(cocos2d::CCMenuItem*, m_deleteButton, DeleteButton); // 0x144
	CC_SYNTHESIZE_PASS_BY_REF(std::string, m_cellIdentifier, CellIdentifier); // 0x148

public:
	float m_width; // 0x14c
	float m_height; // 0x150
	cocos2d::CCLayerColor* m_backgroundLayer; // 0x154
	cocos2d::CCLayer* m_mainLayer; // 0x158
};

#endif /* __TABLE_VIEW_CELL_H__ */
