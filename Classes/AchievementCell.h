#ifndef __ACHIEVEMENT_CELL_H__
#define __ACHIEVEMENT_CELL_H__

#include "cocos2d.h"
#include "CCTableViewCell.h"

class AchievementCell : public CCTableViewCell {
public:
	AchievementCell(const char* identifier, float width, float height);

	virtual bool init();
	virtual void draw();

	void loadFromDict(cocos2d::CCDictionary* dict);
	void updateBGColor(int index);
};

#endif /* __ACHIEVEMENT_CELL_H__ */
