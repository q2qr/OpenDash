#ifndef __GeometryDash__SettingsColorObject__
#define __GeometryDash__SettingsColorObject__

#include "cocos2d.h"

// new in 1.93; one level start colour (LevelSettingsObject keeps one per colour channel). sizeof 0xf0
class SettingsColorObject : public cocos2d::CCNode {
public:
	SettingsColorObject();
	virtual ~SettingsColorObject();
	CREATE_FUNC(SettingsColorObject);
	virtual bool init();

	void setupFromString(std::string str);
	void setupFromDict(cocos2d::CCDictionary* dict);
	std::string getSaveString();
	void updateCustomColor(cocos2d::ccColor3B color1, cocos2d::ccColor3B color2);

	CC_SYNTHESIZE(cocos2d::ccColor3B, m_color, Color); // 0xe8
	CC_SYNTHESIZE(bool, m_blend, Blend); // 0xeb
	// 1 = use updateCustomColor's first color, 2 = its second color
	CC_SYNTHESIZE(int, m_custom, Custom); // 0xec
};

#endif /* defined(__GeometryDash__SettingsColorObject__) */
