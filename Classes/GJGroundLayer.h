#ifndef __GeometryDash__GJGroundLayer__
#define __GeometryDash__GJGroundLayer__

#include "cocos2d.h"

class GJGroundLayer : public cocos2d::CCLayer {
public:
    GJGroundLayer();
    ~GJGroundLayer();
    static GJGroundLayer* create(int gID);
    bool init(int gID);
    void draw();

	virtual void showGround();
    virtual void fadeInGround(float duration);
    void fadeInFinished();
    virtual void fadeOutGround(float duration);

	void deactivateGround();

    // variables
	CC_SYNTHESIZE_READONLY(cocos2d::CCSprite*, m_groundSprite, GroundSprite); // 0x118
	CC_SYNTHESIZE_READONLY(float, m_groundWidth, GroundWidth); // 0x11c
	CC_SYNTHESIZE_READONLY(cocos2d::CCSprite*, m_line, Line); // 0x120
	CC_SYNTHESIZE_READONLY(bool, m_isActive, IsActive); // 0x124
};

class GJFlyGroundLayer : public GJGroundLayer {
public:
	~GJFlyGroundLayer();
	static GJFlyGroundLayer* create();
	bool init();
};

#endif