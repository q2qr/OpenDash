#ifndef __LEVEL_CELL_H__
#define __LEVEL_CELL_H__

#include "cocos2d.h"
#include "CCTableViewCell.h"

class GJGameLevel;

class LevelCell : public CCTableViewCell {
public:
	LevelCell(const char* identifier, float width, float height);

	virtual bool init();
	virtual void draw();

	void loadFromLevel(GJGameLevel* level);
	void loadCustomLevelCell();
	void loadLocalLevelCell();
	void onClick(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void updateBGColor(int index);

	GJGameLevel* m_level; // 0x150
};

#endif /* __LEVEL_CELL_H__ */
