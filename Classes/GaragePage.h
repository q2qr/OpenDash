#ifndef __GARAGE_PAGE_H__
#define __GARAGE_PAGE_H__

#include "cocos2d.h"
#include "GJGarageLayer.h"

class GaragePage : public cocos2d::CCLayer {
public:
	static GaragePage* create(IconType type, GJGarageLayer* garage, cocos2d::SEL_MenuHandler selector);
	bool init(IconType type, GJGarageLayer* garage, cocos2d::SEL_MenuHandler selector);
	void onSelect(cocos2d::CCObject* sender);

	GJGarageLayer* m_garage; // 0x10c
	cocos2d::SEL_MenuHandler m_handler; // 0x110
	cocos2d::CCSprite* m_selectSprite; // 0x118
	IconType m_type; // 0x11c
};

#endif