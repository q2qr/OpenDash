#ifndef __GeometryDash__BonusDropdown__
#define __GeometryDash__BonusDropdown__

#include "cocos2d.h"

// size 0xf4 (BonusDropdown::create 0x15d740)
class BonusDropdown : public cocos2d::CCNode {
public:
	BonusDropdown() : m_layer(NULL), m_height(0), m_targetScene(NULL) {}
	virtual ~BonusDropdown();
	static BonusDropdown* create(std::string text, int price);
	bool init(std::string text, int price);
	void show();

	cocos2d::CCLayerColor* m_layer; // 0xe8
	float m_height; // 0xec
	CC_SYNTHESIZE(cocos2d::CCNode*, m_targetScene, TargetScene); // 0xf0
};

#endif /* defined(__GeometryDash__BonusDropdown__) */
