#ifndef __GAME_SOUND_MANAGER_H__
#define __GAME_SOUND_MANAGER_H__

#include "cocos2d.h"
/**
@brief  Manages the game's music and sound effects
*/
class GameSoundManager : public cocos2d::CCNode {
public:
	// inlined into GameSoundManager::sharedManager (0x1a3dd0); object size 0x104
	GameSoundManager() : m_loopedSounds(NULL), m_uniqueEffects(NULL), m_uniqueEffectsTime(0.0), m_preloaded(false), m_state(0) {}
	virtual ~GameSoundManager();
	bool init();
	void setup();
	static GameSoundManager* sharedManager();
	void playBackgroundMusic(std::string path, bool loop, bool paused);
	void stopBackgroundMusic();
	void playEffect(std::string path, float pitch, float pan, float gain);
	bool playUniqueEffect(std::string path);
	bool playUniqueEffect(std::string path, float pitch, float pan, float gain);
	void resetUniqueEffects();
	void asynchronousSetup();
	void preload();
	void fadeInMusic(bool);
	void fadeOutMusic(bool);
	void resumeSound();
	void playLoopedSound(std::string path, std::string key, float, float volume, bool, bool, bool);
	void stopLoopedSound(std::string key, bool);
	void pauseLoopedSound(std::string key);
	bool isLoopedSoundPlaying(std::string key);
	void updateLoopedVolume(std::string key, float volume);
	void removeLoopedSound(std::string key);
	void stopAllLoopedSounds();
	void pauseAllLoopedSounds();
	void resumeAllLoopedSounds();
	void enableMetering();
	void disableMetering();
	void updateMetering(float dt);
	float getMeteringValue();

	cocos2d::CCDictionary* m_loopedSounds; // 0xe8, key -> CCString sound id
	cocos2d::CCDictionary* m_uniqueEffects; // 0xec, file -> CCString last play time
	double m_uniqueEffectsTime; // 0xf0
	bool m_preloaded; // 0xf8
	// vtable order in 1.93: getState (0x1b0), getActiveBGMusic (0x1b4)
	CC_SYNTHESIZE_READONLY(int, m_state, State); // 0xfc
	CC_SYNTHESIZE_READONLY(std::string, m_activeBGMusic, ActiveBGMusic); // 0x100
};

#endif
