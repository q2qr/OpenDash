#ifndef __STATS_CELL_H__
#define __STATS_CELL_H__

#include "cocos2d.h"
#include "CCTableViewCell.h"
#include "StatsObject.h"

class StatsCell : public CCTableViewCell {
public:
	StatsCell(const char* identifier, float width, float height);

	virtual bool init();
	virtual void draw();

	const char* getTitleFromKey(const char* key);
	void loadFromObject(StatsObject* object);
	void updateBGColor(int index);
};

#endif /* __STATS_CELL_H__ */
