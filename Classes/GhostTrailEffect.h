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

// sizeof == 0x128 (operator new in GhostTrailEffect::create @0x209bc0, 2.011)
class GhostTrailEffect : public cocos2d::CCNode {
public:
	// inlined into create @0x192910
	GhostTrailEffect()
		: m_snapshotInterval(0.0f), m_fadeTime(0.0f), m_targetScale(0.0f), m_fadeIn(false),
		  m_scaleMod(0.0f), m_target(nullptr), m_posTarget(nullptr), m_pTarget(nullptr),
		  m_startAlpha(0.0f), m_delegate(nullptr), m_usePosScale(false) {}
	virtual ~GhostTrailEffect();

	static GhostTrailEffect* create();
	virtual bool init();
	virtual void draw();

	void runWithTarget(cocos2d::CCSprite* target, float snapshotInterval, float fadeTime, float duration, float targetScale, bool fadeIn);
	void trailSnapshot(float dt);
	void stopTrail();
	void doBlendAdditive();

protected:
	float m_snapshotInterval; // 0xe8
	float m_fadeTime; // 0xec
	float m_targetScale; // 0xf0
	bool m_fadeIn; // 0xf4

	CC_SYNTHESIZE(float, m_scaleMod, ScaleMod); // 0xf8
	CC_SYNTHESIZE(cocos2d::ccBlendFunc, m_blendFunc, BlendFunc); // 0xfc
	CC_SYNTHESIZE(cocos2d::CCSprite*, m_target, Target); // 0x104
	CC_SYNTHESIZE(cocos2d::CCSprite*, m_posTarget, PosTarget); // 0x108
	CC_SYNTHESIZE(cocos2d::CCNode*, m_pTarget, PTarget); // 0x10c
	CC_SYNTHESIZE(float, m_startAlpha, StartAlpha); // 0x110
	CC_SYNTHESIZE(GhostTrailDelegate*, m_delegate, Delegate); // 0x114
	CC_SYNTHESIZE(cocos2d::ccColor3B, m_ghostColor, GhostColor); // 0x118
	CC_SYNTHESIZE(cocos2d::CCPoint, m_internalOffset, InternalOffset); // 0x11c (new in 2.0)
	CC_SYNTHESIZE(bool, m_usePosScale, UsePosScale); // 0x124 (new in 2.0; not read by trailSnapshot)
};

#endif
