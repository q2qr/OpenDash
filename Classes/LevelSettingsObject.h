#ifndef __GeometryDash__LevelSettingsObject__
#define __GeometryDash__LevelSettingsObject__

#include "cocos2d.h"
#include "GJGameLevel.h"
#include "GJEffectManager.h"
#include <stdio.h>

// sizeof 0x124 (2.011: LevelSettingsObject::create @0x2a9570)
// 2.011 keeps the start colors as ColorActions in a GJEffectManager (ColorManager) instead of 1.93's
// nine SettingsColorObjects: 1000 BG, 1001 G, 1002 line, 1003 3DL, 1004 obj, 1..4 col1..col4.
// Old "kS1".."kS28" strings are read by setupColorsFromLegacyMode, 1.93's "kS29".."kS37" by objectFromDict.
class LevelSettingsObject : public cocos2d::CCNode {
public:
	LevelSettingsObject();
	virtual ~LevelSettingsObject();
	CREATE_FUNC(LevelSettingsObject);
	static LevelSettingsObject* objectFromString(std::string str);
	static LevelSettingsObject* objectFromDict(cocos2d::CCDictionary* dict);
	virtual bool init();
	std::string getSaveString();
	void setupColorsFromLegacyMode(cocos2d::CCDictionary* dict);
	void offsetMusic();

	// declaration order = vtable order (0x1b0..0x244) = member order
	CC_SYNTHESIZE_RETAIN(GJEffectManager*, m_colorManager, ColorManager); // 0xe8
	CC_SYNTHESIZE(int, m_startMode, StartMode); // 0xec
	CC_SYNTHESIZE(int, m_startSpeed, StartSpeed); // 0xf0
	CC_SYNTHESIZE(bool, m_startMiniMode, StartMiniMode); // 0xf4
	CC_SYNTHESIZE(bool, m_startDualMode, StartDualMode); // 0xf5
	CC_SYNTHESIZE(bool, m_twoPlayerMode, TwoPlayerMode); // 0xf6
	CC_SYNTHESIZE(float, m_songOffset, SongOffset); // 0xf8
	CC_SYNTHESIZE(bool, m_fadeIn, FadeIn); // 0xfc
	CC_SYNTHESIZE(bool, m_fadeOut, FadeOut); // 0xfd
	CC_SYNTHESIZE(int, m_BGIdx, BGIdx); // 0x100
	CC_SYNTHESIZE(int, m_GIdx, GIdx); // 0x104
	CC_SYNTHESIZE(int, m_fontIdx, FontIdx); // 0x108
	CC_SYNTHESIZE(bool, m_isLimited, IsLimited); // 0x10c
	CC_SYNTHESIZE(bool, m_gravityFlipped, GravityFlipped); // 0x10d
	CC_SYNTHESIZE(GJGameLevel*, m_level, Level); // 0x110
	CC_SYNTHESIZE(std::string, m_songString, SongString); // 0x114
	CC_SYNTHESIZE(bool, m_songChanged, SongChanged); // 0x118
	CC_SYNTHESIZE(int, m_lastColorPage, LastColorPage); // 0x11c
	CC_SYNTHESIZE(int, m_GLineIdx, GLineIdx); // 0x120
};

#endif /* defined(__GeometryDash__LevelSettingsObject__) */
