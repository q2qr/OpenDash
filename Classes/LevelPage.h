#ifndef __GeometryDash__LevelPage__
#define __GeometryDash__LevelPage__

#include "cocos2d.h"
#include "GJGameLevel.h"

class LevelPage : public cocos2d::CCLayer {
public:
	LevelPage();
	virtual ~LevelPage();
	static LevelPage* create(GJGameLevel* level);
	bool init(GJGameLevel* level);
	void onInfo(cocos2d::CCObject* sender);
	void onPlay(cocos2d::CCObject* sender);

	bool m_isBusy; // 0x10c
	GJGameLevel* m_level; // 0x110
	cocos2d::CCMenu* m_levelMenu; // 0x114
};

#endif /* defined(__GeometryDash__LevelPage__) */
