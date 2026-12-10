#ifndef __GJ_SCORE_CELL_H__
#define __GJ_SCORE_CELL_H__

#include "cocos2d.h"
#include "TableViewCell.h"
#include "FLAlertLayer.h"

class GJUserScore;

// size 0x164 (2.011)
class GJScoreCell : public TableViewCell, public FLAlertLayerProtocol {
public:
	GJScoreCell(const char* identifier, float width, float height);

	virtual bool init();
	virtual void draw();

	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked);

	void loadFromScore(GJUserScore* score);
	void onMoreLevels(cocos2d::CCObject* sender);
	void onViewProfile(cocos2d::CCObject* sender);
	void onBan(cocos2d::CCObject* sender);
	void updateBGColor(int index);

	GJUserScore* m_score; // 0x160
};

#endif /* __GJ_SCORE_CELL_H__ */
