#ifndef __GeometryDash__LevelSettingsObject__
#define __GeometryDash__LevelSettingsObject__

#include "cocos2d.h"
#include "GJGameLevel.h"
#include <stdio.h>

// 1.3: sizeof 0x134 (LevelSettingsObject::create @0x1508c0)
class LevelSettingsObject : public cocos2d::CCNode {
public:
	LevelSettingsObject();
	CREATE_FUNC(LevelSettingsObject);
	static LevelSettingsObject* objectFromString(std::string str);
	virtual bool init();
	std::string getSaveString();

	// declaration order = vtable order = member order
	CC_SYNTHESIZE(cocos2d::ccColor3B, m_startBGColor, StartBGColor);
	CC_SYNTHESIZE(cocos2d::ccColor3B, m_startGColor, StartGColor);
	CC_SYNTHESIZE(int, m_audioTrack, AudioTrack);
};

#endif /* defined(__GeometryDash__LevelSettingsObject__) */
