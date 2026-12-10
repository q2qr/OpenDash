#ifndef __GeometryDash__EffectGameObject__
#define __GeometryDash__EffectGameObject__

#include "GameObject.h"

/**
 @brief  Trigger objects (new in 2.0; 2.011 x86 offsets, size 0x41c)
 */
class EffectGameObject : public GameObject {
public:
	EffectGameObject();
	virtual ~EffectGameObject();
	static EffectGameObject* create(const char* frame);
	bool init(const char* frame);

	virtual void customSetup();
	virtual void triggerObject();
	virtual void customObjectSetup(std::map<std::string, std::string>* dict);
	virtual std::string getSaveString();
	virtual float spawnXPosition();

	int getTargetColorIndex();
	void updateSpecialColor();

	// accessors (CC_SYNTHESIZE: virtual, vtable 0x54c-0x650, declared in member order)
	CC_SYNTHESIZE(cocos2d::ccColor3B, m_tintColor, TintColor); // 0x3a4 (init: white)
	CC_SYNTHESIZE(float, m_effectDuration, EffectDuration); // 0x3a8 (init: 0.5)
	CC_SYNTHESIZE(float, m_targetOpacity, TargetOpacity); // 0x3ac (ctor: 1.0)
	CC_SYNTHESIZE(int, m_targetID, TargetID); // 0x3b0
	CC_SYNTHESIZE(bool, m_tintGround, TintGround); // 0x3b4
	CC_SYNTHESIZE(bool, m_copyPlayerColor1, CopyPlayerColor1); // 0x3b5
	CC_SYNTHESIZE(bool, m_copyPlayerColor2, CopyPlayerColor2); // 0x3b6
	CC_SYNTHESIZE(bool, m_customColorBlend, CustomColorBlend); // 0x3b7
	CC_SYNTHESIZE(cocos2d::CCPoint, m_moveCommandPos, MoveCommandPos); // 0x3b8
	CC_SYNTHESIZE(int, m_moveCommandEasing, MoveCommandEasing); // 0x3c0
	CC_SYNTHESIZE(bool, m_moveLockX, MoveLockX); // 0x3c4
	CC_SYNTHESIZE(bool, m_moveLockY, MoveLockY); // 0x3c5
	CC_SYNTHESIZE(float, m_fadeInTime, FadeInTime); // 0x3c8
	CC_SYNTHESIZE(float, m_holdTime, HoldTime); // 0x3cc
	CC_SYNTHESIZE(float, m_fadeOutTime, FadeOutTime); // 0x3d0
	CC_SYNTHESIZE(int, m_pulseMode, PulseMode); // 0x3d4
	CC_SYNTHESIZE(int, m_pulseTargetType, PulseTargetType); // 0x3d8
	CC_SYNTHESIZE(cocos2d::ccHSVValue, m_hsvValue, HSVValue); // 0x3dc
	CC_SYNTHESIZE(int, m_copyColorIdx, CopyColorIdx); // 0x3ec
	CC_SYNTHESIZE(bool, m_copyOpacity, CopyOpacity); // 0x3f0
	CC_SYNTHESIZE(bool, m_groupMainOnly, GroupMainOnly); // 0x3f1
	CC_SYNTHESIZE(bool, m_groupSecondaryOnly, GroupSecondaryOnly); // 0x3f2
	CC_SYNTHESIZE(bool, m_enableGroup, EnableGroup); // 0x3f3
	CC_SYNTHESIZE(float, m_spawnDelay, SpawnDelay); // 0x3f4
	CC_SYNTHESIZE(float, m_effectSpawnPos, EffectSpawnPos); // 0x3f8
	CC_SYNTHESIZE(int, m_effectOrder, EffectOrder); // 0x3fc
	CC_SYNTHESIZE(EffectGameObject*, m_nextObject, NextObject); // 0x400
	CC_SYNTHESIZE(cocos2d::ccColor3B, m_fromColor, FromColor); // 0x404
	CC_SYNTHESIZE(cocos2d::ccColor3B, m_toColor, ToColor); // 0x407
	CC_SYNTHESIZE(float, m_fromOpacity, FromOpacity); // 0x40c
	CC_SYNTHESIZE(float, m_toOpacity, ToOpacity); // 0x410
	CC_SYNTHESIZE(float, m_startTime, StartTime); // 0x414
	CC_SYNTHESIZE(bool, m_wasProcessed, WasProcessed); // 0x418
};

#endif
