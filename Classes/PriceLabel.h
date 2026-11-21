#ifndef __GeometryDash__PriceLabel__
#define __GeometryDash__PriceLabel__

#include "cocos2d.h"

// size 0xf0 (PriceLabel::create 0x17b250)
class PriceLabel : public cocos2d::CCNode {
public:
	PriceLabel() : m_label(NULL), m_coinSprite(NULL) {}
	virtual ~PriceLabel();
	static PriceLabel* create(int price);
	bool init(int price);
	void setPrice(int price);
	void setColor(cocos2d::ccColor3B color);
	void setOpacity(float opacity);

	cocos2d::CCLabelBMFont* m_label; // 0xe8
	cocos2d::CCSprite* m_coinSprite; // 0xec
};

#endif /* defined(__GeometryDash__PriceLabel__) */
