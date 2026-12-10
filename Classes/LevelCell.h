#ifndef __LEVEL_CELL_H__
#define __LEVEL_CELL_H__

#include "cocos2d.h"
#include "TableViewCell.h"

class GJGameLevel;

class LevelCell : public TableViewCell {
public:
	LevelCell(const char* identifier, float width, float height);

	virtual bool init();
	virtual void draw();

	void loadFromLevel(GJGameLevel* level);
	void loadCustomLevelCell();
	void loadLocalLevelCell();
	void onClick(cocos2d::CCObject* sender);
	void onViewProfile(cocos2d::CCObject* sender);

	void updateBGColor(int index);

	GJGameLevel* m_level; // 0x15c
};

#endif /* __LEVEL_CELL_H__ */
