#ifndef __GJ_SCORE_CELL_H__
#define __GJ_SCORE_CELL_H__

#include "cocos2d.h"
#include "CCTableViewCell.h"

class GJUserScore;

class GJScoreCell : public CCTableViewCell {
public:
	GJScoreCell(const char* identifier, float width, float height);

	virtual bool init();
	virtual void draw();

	void loadFromScore(GJUserScore* score);
	void onMoreLevels(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void updateBGColor(int index);

	GJUserScore* m_score; // 0x150
};

#endif /* __GJ_SCORE_CELL_H__ */
