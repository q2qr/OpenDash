#ifndef _ACHIEVEMENTS_LAYER_H_
#define _ACHIEVEMENTS_LAYER_H_

#include "cocos2d.h"
#include "GJDropDownLayer.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"

class AchievementsLayer : public GJDropDownLayer {
public:
	AchievementsLayer();
	static AchievementsLayer* create();
	virtual void customSetup();
	virtual void keyDown(cocos2d::enumKeyCodes key);

	void loadPage(int page);
	void onNextPage(cocos2d::CCObject* sender);
	void onPrevPage(cocos2d::CCObject* sender);
	void setupLevelBrowser(cocos2d::CCArray* achievements);
	void setupPageInfo(int total, int start, int perPage);

	int m_currentPage; // 0x1a8
	CCMenuItemSpriteExtra* m_nextPageButton; // 0x1ac
	CCMenuItemSpriteExtra* m_prevPageButton; // 0x1b0
	cocos2d::CCLabelBMFont* m_pageLabel; // 0x1b4
	cocos2d::CCPoint m_unknownPoint; // 0x1b8 TODO: only constructed, no use found in AchievementsLayer
};

#endif /* _ACHIEVEMENTS_LAYER_H_ */
