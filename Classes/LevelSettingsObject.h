#ifndef __GeometryDash__LevelSettingsObject__
#define __GeometryDash__LevelSettingsObject__

#include "cocos2d.h"
#include "GJGameLevel.h"
#include <stdio.h>

// sizeof 0x12c (1.8: LevelSettingsObject::create @0x2142f0)
class LevelSettingsObject : public cocos2d::CCNode {
public:
	LevelSettingsObject();
	CREATE_FUNC(LevelSettingsObject);
	static LevelSettingsObject* objectFromString(std::string str);
	static LevelSettingsObject* objectFromDict(cocos2d::CCDictionary* dict);
	virtual bool init();
	std::string getSaveString();
	void updateColors(cocos2d::ccColor3B color1, cocos2d::ccColor3B color2);

	// declaration order = vtable order (0x1ac..0x230) = member order
	// colors
	CC_SYNTHESIZE(cocos2d::ccColor3B, m_startBGColor, StartBGColor); // 0xe8
	CC_SYNTHESIZE(cocos2d::ccColor3B, m_startGColor, StartGColor); // 0xeb
	CC_SYNTHESIZE(cocos2d::ccColor3B, m_startLineColor, StartLineColor); // 0xee
	CC_SYNTHESIZE(cocos2d::ccColor3B, m_startObjColor, StartObjColor); // 0xf1
	CC_SYNTHESIZE(cocos2d::ccColor3B, m_startTintObjColor, StartTintObjColor); // 0xf4

	// 1 = use updateColors' first color, 2 = its second color (updateColors @0x1d35a0)
	CC_SYNTHESIZE(int, m_startBGCustom, StartBGCustom); // 0xf8
	CC_SYNTHESIZE(int, m_startGCustom, StartGCustom); // 0xfc
	CC_SYNTHESIZE(int, m_startLineCustom, StartLineCustom); // 0x100
	CC_SYNTHESIZE(int, m_startObjCustom, StartObjCustom); // 0x104
	CC_SYNTHESIZE(int, m_startTintObjCustom, StartTintObjCustom); // 0x108

	CC_SYNTHESIZE(int, m_startMode, StartMode); // 0x10c
	CC_SYNTHESIZE(int, m_startSpeed, StartSpeed); // 0x110
	CC_SYNTHESIZE(bool, m_startMiniMode, StartMiniMode); // 0x114
	CC_SYNTHESIZE(bool, m_startDualMode, StartDualMode); // 0x115
	CC_SYNTHESIZE(bool, m_twoPlayerMode, TwoPlayerMode); // 0x116

	CC_SYNTHESIZE(int, m_audioTrack, AudioTrack); // 0x118
	CC_SYNTHESIZE(bool, m_tintObjectsUseBlend, TintObjectsUseBlend); // 0x11c
	CC_SYNTHESIZE(int, m_BGIdx, BGIdx); // 0x120
	CC_SYNTHESIZE(int, m_GIdx, GIdx); // 0x124
	CC_SYNTHESIZE(bool, m_isLimited, IsLimited); // 0x128
	CC_SYNTHESIZE(bool, m_gravityFlipped, GravityFlipped); // 0x129
};

#endif /* defined(__GeometryDash__LevelSettingsObject__) */
