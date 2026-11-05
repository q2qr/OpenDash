#ifndef __CC_INDEX_PATH_H__
#define __CC_INDEX_PATH_H__

#include "cocos2d.h"

// RobTop's global CCIndexPath (row/section pair used by CCTableView)
class CCIndexPath : public cocos2d::CCObject {
public:
	CCIndexPath() : m_row(0), m_section(0) {}
	virtual ~CCIndexPath() {}

	static CCIndexPath* CCIndexPathWithSectionRow(int section, int row);
	CCIndexPath& operator=(const CCIndexPath& other);

	int m_row; // 0x18
	int m_section; // 0x1c
};

#endif /* __CC_INDEX_PATH_H__ */
