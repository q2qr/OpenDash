#ifndef _ACHIEVEMENT_BAR_H_
#define _ACHIEVEMENT_BAR_H_
#include "cocos2d.h"

// size 0xf4 (operator new in create @0x22bcb0)
class AchievementBar : public cocos2d::CCNode {
public:
	AchievementBar(); // inlined into create
	~AchievementBar();
	static AchievementBar* create(char const* title, char const* description, char const* icon);
	bool init(char const* title, char const* description, char const* icon);
	void show();

	cocos2d::CCLayerColor* m_layerColor; // 0xe8
	float m_screenOffset; // 0xec
	CC_SYNTHESIZE(cocos2d::CCNode*, m_targetScene, TargetScene); // 0xf0
};

#endif
