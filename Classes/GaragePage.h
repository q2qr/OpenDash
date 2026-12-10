#ifndef __GARAGE_PAGE_H__
#define __GARAGE_PAGE_H__

#include "cocos2d.h"
#include "GJGarageLayer.h"
#include "ListButtonBar.h"

// size 0x138
class GaragePage : public cocos2d::CCLayer, public ListButtonBarDelegate {
public:
	GaragePage();
	virtual ~GaragePage();
	static GaragePage* create(IconType type, GJGarageLayer* garage, cocos2d::SEL_MenuHandler selector);
	bool init(IconType type, GJGarageLayer* garage, cocos2d::SEL_MenuHandler selector);
	void onSelect(cocos2d::CCObject* sender);
	void onGlow(cocos2d::CCObject* sender);

	void updateSelect(cocos2d::CCNode* node);
	virtual void listButtonBarSwitchedPage(ListButtonBar* bar, int page);

	// ListButtonBarDelegate vtable at 0x118
	GJGarageLayer* m_garage; // 0x11c
	cocos2d::SEL_MenuHandler m_handler; // 0x120
	cocos2d::CCSprite* m_selectSprite; // 0x128
	cocos2d::CCNode* m_selectedItem; // 0x12c
	IconType m_type; // 0x130
	int m_itemsPerPage; // 0x134
};

#endif