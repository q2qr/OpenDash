#ifndef __FMOD_SOUND_H__
#define __FMOD_SOUND_H__

#include "cocos2d.h"
#include "fmod.hpp"

// 1.93: a loaded effect (FMODAudioEngine::m_effects). Object size 0xec (create)
class FMODSound : public cocos2d::CCNode {
public:
	FMODSound() : m_sound(NULL) {}
	virtual ~FMODSound();

	static FMODSound* create(FMOD::Sound* sound);
	bool init(FMOD::Sound* sound);

	CC_SYNTHESIZE(FMOD::Sound*, m_sound, Sound); // 0xe8
};

#endif
