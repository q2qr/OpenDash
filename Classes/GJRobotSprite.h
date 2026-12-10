#ifndef _GJ_ROBOT_SPRITE_H_
#define _GJ_ROBOT_SPRITE_H_
#include "cocos2d.h"
#include "CCAnimatedSprite.h"

// sizeof == 0x1f8 (operator new in GJRobotSprite::create @0x3fcaa0, 2.011); CCAnimatedSprite ends at 0x1dc
class GJRobotSprite : public CCAnimatedSprite {
public:
	GJRobotSprite();
	virtual ~GJRobotSprite();
	static GJRobotSprite* create();
	bool init();

	virtual void setOpacity(GLubyte opacity);

	void updateColors();
	void updateColor01(cocos2d::ccColor3B color);
	void updateColor02(cocos2d::ccColor3B color);
	void updateGlowColor(cocos2d::ccColor3B color, bool keepColor);
	void showGlow();
	void hideGlow();
	void updateFrame(int frame);

	cocos2d::CCArray* unk_0x1dc; // 0x1dc created and retained by init, released by the dtor
	bool unk_0x1e0; // 0x1e0 only zeroed by the ctor
	cocos2d::ccColor3B m_color01; // 0x1e1
	cocos2d::ccColor3B m_color02; // 0x1e4
	cocos2d::CCArray* m_secondSprites; // 0x1e8 the "_2_001.png" sprite of each part (retained)
	cocos2d::CCSprite* m_glowSprite; // 0x1ec holds the "_glow_001.png" sprite of each part
	CC_SYNTHESIZE_READONLY(cocos2d::CCSprite*, m_fireBoostSprite, FireBoostSprite); // 0x1f0
	CC_SYNTHESIZE_READONLY(cocos2d::CCSprite*, m_headSprite, HeadSprite); // 0x1f4 part 4
};

#endif // _GJ_ROBOT_SPRITE_H_
