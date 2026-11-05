#ifndef __CC_TABLE_VIEW_CELL_H__
#define __CC_TABLE_VIEW_CELL_H__

#include "cocos2d.h"
#include "CCIndexPath.h"
#include <string>

class CCTableView;

// RobTop's global CCTableViewCell (not cocos2d::extension::CCTableViewCell)
class CCTableViewCell : public cocos2d::CCLayer {
public:
	CCTableViewCell(const char* identifier, float width, float height);
	virtual ~CCTableViewCell();

	void deleteButtonSelector(cocos2d::CCObject* sender);
	bool isDeleteButtonShow();
	void resetDeleteButtonPosition();
	void showDeleteButton(bool show);
	void updateVisibility();

	cocos2d::CCMenu* m_deleteMenu; // 0x10c
	CCTableView* m_tableView; // 0x110
	CCIndexPath m_indexPath; // 0x114

	CC_SYNTHESIZE(bool, m_editable, Editable); // 0x134
	CC_SYNTHESIZE(cocos2d::ccColor3B, m_delBtnColor, DelBtnColor); // 0x135
	CC_SYNTHESIZE(cocos2d::CCMenuItem*, m_deleteButton, DeleteButton); // 0x138
	CC_SYNTHESIZE_PASS_BY_REF(std::string, m_cellIdentifier, CellIdentifier); // 0x13c

public:
	float m_width; // 0x140
	float m_height; // 0x144
	cocos2d::CCLayerColor* m_backgroundLayer; // 0x148
	cocos2d::CCLayer* m_mainLayer; // 0x14c
};

#endif /* __CC_TABLE_VIEW_CELL_H__ */
