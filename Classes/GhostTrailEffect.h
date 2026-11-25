#ifndef _GHOST_TRAIL_EFFECT_H
#define _GHOST_TRAIL_EFFECT_H

#include "cocos2d.h"

class GhostTrailEffect;

// No symbols for this class in 1.71; stopTrail (0x192440) calls its first vtable slot with the trail.
// Nothing in 1.71 sets a delegate.
class GhostTrailDelegate {
public:
	// TODO: real name unknown (vtable slot 0)
	virtual void unknownTrailCallback(GhostTrailEffect* trail) = 0;
};

// 1.3: sizeof == 0x158 (operator new in GhostTrailEffect::create @0x13486c, which memsets the object to 0 and
// inlines the constructor, so there is no user-provided constructor here: `new GhostTrailEffect()` value-initializes).
class GhostTrailEffect : public cocos2d::CCNode {
public:
	virtual ~GhostTrailEffect();

	static GhostTrailEffect* create();
	virtual bool init();
	virtual void draw();

	void runWithTarget(cocos2d::CCSprite* target, float snapshotInterval, float fadeTime, float duration, float targetScale, bool fadeIn);
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void trailSnapshot(float dt = 0.0f);
	void stopTrail();
	void doBlendAdditive();

protected:
	float m_snapshotInterval; // 0x128
	float m_fadeTime; // 0x12c
	float m_targetScale; // 0x130
	bool m_fadeIn; // 0x134

	CC_SYNTHESIZE(cocos2d::ccBlendFunc, m_blendFunc, BlendFunc); // 0x138
	CC_SYNTHESIZE(cocos2d::CCSprite*, m_target, Target); // 0x140
	CC_SYNTHESIZE(cocos2d::CCSprite*, m_posTarget, PosTarget); // 0x144
	CC_SYNTHESIZE(cocos2d::CCNode*, m_pTarget, PTarget); // 0x148
	CC_SYNTHESIZE(float, m_startAlpha, StartAlpha); // 0x14c
	CC_SYNTHESIZE(GhostTrailDelegate*, m_delegate, Delegate); // 0x150
	CC_SYNTHESIZE(cocos2d::ccColor3B, m_ghostColor, GhostColor); // 0x154
};

#endif
