#ifndef __FMOD_AUDIO_ENGINE_H__
#define __FMOD_AUDIO_ENGINE_H__

#include "cocos2d.h"
#include "fmod.hpp"

// 1.93: replaces CocosDenshion::SimpleAudioEngine. Object size 0x134 (sharedEngine)
class FMODAudioEngine : public cocos2d::CCNode {
public:
	// inlined into FMODAudioEngine::sharedEngine (0x1c93a0)
	FMODAudioEngine() : m_effects(NULL), m_backgroundMusicVolume(1.0f), m_effectsVolume(1.0f), m_pulse1(0.0f), m_pulse2(0.0f),
		m_pulse3(0.0f), m_pulseCounter(0), m_metering(false), m_fading(false), m_fadeIn(false), m_fadeTime(2.0f), m_system(NULL),
		m_sound(NULL), m_effectChannel(NULL), m_channel(NULL), m_dsp(NULL), m_extraDriverData(NULL), m_timeOffset(0) {}
	virtual ~FMODAudioEngine();

	static FMODAudioEngine* sharedEngine();
	virtual void update(float dt);

	void setupAudioEngine();
	bool start();
	void stop();
	void enableMetering();
	void disableMetering();
	void printResult(FMOD_RESULT result);

	void preloadBackgroundMusic(std::string path);
	void playBackgroundMusic(std::string path, bool loop, bool paused);
	void fadeBackgroundMusic(bool fadeIn, float time);
	void stopBackgroundMusic(bool);
	void pauseBackgroundMusic();
	void resumeBackgroundMusic();
	void rewindBackgroundMusic();
	void setBackgroundMusicTime(float time);
	float getBackgroundMusicTime();
	bool willPlayBackgroundMusic();
	bool isBackgroundMusicPlaying();
	bool isBackgroundMusicPlaying(std::string path);
	float getBackgroundMusicVolume();
	void setBackgroundMusicVolume(float volume);

	void preloadEffect(std::string path);
	unsigned int playEffect(std::string path, bool loop, float pitch, float pan, float gain);
	void unloadEffect(std::string path);
	void stopEffect(unsigned int id);
	void pauseEffect(unsigned int id);
	void resumeEffect(unsigned int id);
	void pauseAllEffects();
	void resumeAllEffects();
	void stopAllEffects();
	float getEffectsVolume();
	void setEffectsVolume(float volume);

	cocos2d::CCDictionary* m_effects; // 0xe8, path -> FMODSound
	std::string m_backgroundMusicPath; // 0xec
	float m_backgroundMusicVolume; // 0xf0
	float m_effectsVolume; // 0xf4
	float m_pulse1; // 0xf8, metering value (read by GameSoundManager::getMeteringValue)
	float m_pulse2; // 0xfc
	float m_pulse3; // 0x100
	int m_pulseCounter; // 0x104
	bool m_metering; // 0x108
	bool m_fading; // 0x109
	bool m_fadeIn; // 0x10a
	float m_fadeTime; // 0x10c
	FMOD::System* m_system; // 0x110
	FMOD::Sound* m_sound; // 0x114, background music
	FMOD::Channel* m_effectChannel; // 0x118, channel of the last playEffect
	FMOD::Channel* m_channel; // 0x11c, background music
	FMOD::DSP* m_dsp; // 0x120
	FMOD_RESULT m_result; // 0x124 (not set by the ctor)
	unsigned int m_version; // 0x128 (not set by the ctor)
	void* m_extraDriverData; // 0x12c
	CC_SYNTHESIZE(int, m_timeOffset, TimeOffset); // 0x130, ms
};

#endif
