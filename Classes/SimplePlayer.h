#ifndef _SIMPLE_PLAYER_H
#define _SIMPLE_PLAYER_H

#include "cocos2d.h"
#include <stdio.h>
#if (CC_TARGET_PLATFORM == CC_PLATFORM_WIN32)
#include <algorithm>
#endif

enum class IconType {
    Cube = 0,
    Ship = 1,
    Ball = 2,
    UFO = 3,
    Dart = 4, // 1.93 wave ("dart" frames, SimplePlayer::updatePlayerFrame)
    Robot = 5, // 2.0 ("robot" frames through GJRobotSprite)
    Special = 99
};

class GJRobotSprite;

// sizeof == 0x1d4 (operator new in SimplePlayer::create @0x33c500, 2.011)
class SimplePlayer : public cocos2d::CCSprite {
public:
    SimplePlayer();
    static SimplePlayer* create(int iconID);
    bool init(int iconID);
	void updatePlayerFrame(int iconID, IconType type);
	void setFrames(char const* firstLayer, char const* secondLayer, char const* birdDome, char const* outlineSprite);
	void setColor(cocos2d::ccColor3B const& color);
	void setSecondColor(cocos2d::ccColor3B const& color);
	virtual void setOpacity(GLubyte opacity);
	void updateColors();
protected:
	cocos2d::CCSprite* m_firstLayer; // 0x1b8
	cocos2d::CCSprite* m_secondLayer; // 0x1bc
	cocos2d::CCSprite* m_birdDome; // 0x1c0
	cocos2d::CCSprite* m_outlineSprite; // 0x1c4
	GJRobotSprite* m_robotSprite; // 0x1c8 (new in 2.0)
    CC_SYNTHESIZE(int, m_special, Special); // 0x1cc
	CC_SYNTHESIZE(bool, m_useGlow, UseGlow); // 0x1d0 (new in 2.0)
};

#endif