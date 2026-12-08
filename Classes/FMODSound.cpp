#include "FMODSound.h"
USING_NS_CC;

FMODSound::~FMODSound()
{
	if (m_sound)
		m_sound->release();
}

FMODSound* FMODSound::create(FMOD::Sound* sound)
{
	FMODSound* ret = new FMODSound();
	if (ret->init(sound))
	{
		ret->autorelease();
		return ret;
	}
	delete ret;
	return NULL;
}

bool FMODSound::init(FMOD::Sound* sound)
{
	if (!CCNode::init())
		return false;
	m_sound = sound;
	return true;
}
