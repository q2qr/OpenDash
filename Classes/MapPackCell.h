#ifndef __MAP_PACK_CELL_H__
#define __MAP_PACK_CELL_H__

#include "cocos2d.h"
#include "TableViewCell.h"

class GJMapPack;
class CCMenuItemSpriteExtra;

class MapPackCell : public TableViewCell {
public:
	MapPackCell(const char* identifier, float width, float height);
	virtual ~MapPackCell();

	virtual bool init();
	virtual void draw();

	void loadFromMapPack(GJMapPack* pack);
	void reloadCell();
	void onClick(cocos2d::CCObject* sender);
	void onClaimReward(cocos2d::CCObject* sender);
	void playCompleteEffect();
	void updateBGColor(int index);

	GJMapPack* m_mapPack; // 0x150
	CCMenuItemSpriteExtra* m_viewButton; // 0x154
	CCMenuItemSpriteExtra* m_rewardButton; // 0x158
	cocos2d::CCArray* m_rewardLabels; // 0x15c (star / coin count labels)
	cocos2d::CCArray* m_rewardIcons; // 0x160 (star / coin icons)
};

#endif /* __MAP_PACK_CELL_H__ */
