#ifndef _SEARCH_BUTTON_H_
#define _SEARCH_BUTTON_H_

#include "cocos2d.h"

class SearchButton : public cocos2d::CCSprite {
public:
	SearchButton();
	static SearchButton* create(const char* bgFrame, const char* text, float scale, const char* iconFrame);
	bool init(const char* bgFrame, const char* text, float scale, const char* iconFrame);

	CC_SYNTHESIZE_READONLY(cocos2d::CCLabelBMFont*, m_label, Label); // 0x1b8
	CC_SYNTHESIZE_READONLY(cocos2d::CCSprite*, m_sprite, Sprite); // 0x1bc
};

#endif
