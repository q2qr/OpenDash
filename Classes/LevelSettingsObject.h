#ifndef __GeometryDash__LevelSettingsObject__
#define __GeometryDash__LevelSettingsObject__

#include "cocos2d.h"
#include "GJGameLevel.h"
#include "SettingsColorObject.h"
#include <stdio.h>

// sizeof 0x138 (1.93: LevelSettingsObject::create @0x22d760)
// 1.93 keeps the start colours as SettingsColorObjects (color + custom + blend) instead of 1.8's
// ccColor3B/custom-int pairs; old "kS1".."kS28" strings are read by setupColorsFromLegacyMode
class LevelSettingsObject : public cocos2d::CCNode {
public:
	LevelSettingsObject();
	virtual ~LevelSettingsObject();
	CREATE_FUNC(LevelSettingsObject);
	static LevelSettingsObject* objectFromString(std::string str);
	static LevelSettingsObject* objectFromDict(cocos2d::CCDictionary* dict);
	virtual bool init();
	std::string getSaveString();
	void updateColors(cocos2d::ccColor3B color1, cocos2d::ccColor3B color2);
	void setupColorsFromLegacyMode(cocos2d::CCDictionary* dict);
	void offsetMusic();

	// declaration order = vtable order (0x1b0..0x26c) = member order (except DLine, see offsets)
	CC_SYNTHESIZE_RETAIN(SettingsColorObject*, m_backgroundColor, BackgroundColor); // 0xe8
	CC_SYNTHESIZE_RETAIN(SettingsColorObject*, m_groundColor, GroundColor); // 0xec
	CC_SYNTHESIZE_RETAIN(SettingsColorObject*, m_lineColor, LineColor); // 0xf0
	CC_SYNTHESIZE_RETAIN(SettingsColorObject*, m_objectColor, ObjectColor); // 0xf4
	CC_SYNTHESIZE_RETAIN(SettingsColorObject*, m_DLineColor, DLineColor); // 0xf8
	CC_SYNTHESIZE_RETAIN(SettingsColorObject*, m_customColor01, CustomColor01); // 0xfc
	CC_SYNTHESIZE_RETAIN(SettingsColorObject*, m_customColor02, CustomColor02); // 0x100
	CC_SYNTHESIZE_RETAIN(SettingsColorObject*, m_customColor03, CustomColor03); // 0x104
	CC_SYNTHESIZE_RETAIN(SettingsColorObject*, m_customColor04, CustomColor04); // 0x108

	CC_SYNTHESIZE(int, m_startMode, StartMode); // 0x10c
	CC_SYNTHESIZE(int, m_startSpeed, StartSpeed); // 0x110
	CC_SYNTHESIZE(bool, m_startMiniMode, StartMiniMode); // 0x114
	CC_SYNTHESIZE(bool, m_startDualMode, StartDualMode); // 0x115
	CC_SYNTHESIZE(bool, m_twoPlayerMode, TwoPlayerMode); // 0x116
	CC_SYNTHESIZE(float, m_songOffset, SongOffset); // 0x118
	CC_SYNTHESIZE(bool, m_fadeIn, FadeIn); // 0x11c
	CC_SYNTHESIZE(bool, m_fadeOut, FadeOut); // 0x11d
	CC_SYNTHESIZE(int, m_BGIdx, BGIdx); // 0x120
	CC_SYNTHESIZE(int, m_GIdx, GIdx); // 0x124
	CC_SYNTHESIZE(bool, m_isLimited, IsLimited); // 0x128
	CC_SYNTHESIZE(bool, m_gravityFlipped, GravityFlipped); // 0x129
	CC_SYNTHESIZE(GJGameLevel*, m_level, Level); // 0x12c
	CC_SYNTHESIZE(std::string, m_songString, SongString); // 0x130
	CC_SYNTHESIZE(bool, m_songChanged, SongChanged); // 0x134
};

#endif /* defined(__GeometryDash__LevelSettingsObject__) */
