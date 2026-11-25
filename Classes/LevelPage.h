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
	void onPlay(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments

	bool m_isBusy; // 0x10c
	GJGameLevel* m_level; // 0x110
	cocos2d::CCMenu* m_levelMenu; // 0x114
};

#endif /* defined(__GeometryDash__LevelPage__) */
