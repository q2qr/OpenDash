#ifndef __GAME_SOUND_MANAGER_H__
#define __GAME_SOUND_MANAGER_H__

#include "cocos2d.h"
/**
@brief  Manages the game's music and sound effects
*/
class GameSoundManager : public cocos2d::CCNode {
public:
	// inlined into GameSoundManager::sharedManager (0x17327c..0x1732c0); object size 0x100
	GameSoundManager() : m_loopedSounds(NULL), m_uniqueEffects(NULL), m_uniqueEffectsTime(0), m_preloaded(false), m_state(0), m_bgVol(0.0f) {}
	virtual ~GameSoundManager();
    bool init();
    void setup();
	static GameSoundManager* sharedManager();
	void playEffect(char const* filename);
	void playEffect(char const* filename, float pitch, float pan, float gain);
	bool playUniqueEffect(char const* filename);
	bool playUniqueEffect(char const* filename, float pitch, float pan, float gain);
	void resetUniqueEffects();
	void setBGMusicVolume(float volume);
	void asynchronousSetup();
	void preload();
	void fadeInMusic(bool);
	void fadeOutMusic(bool);
	void resumeSound();
	void playLoopedSound(char const* filename, char const* key, float, float volume, bool, bool, bool scaleByBGVol);
	void stopLoopedSound(char const* key, bool);
	void pauseLoopedSound(char const* key);
	bool isLoopedSoundPlaying(char const* key);
	void updateLoopedVolume(char const* key, float volume);
	void removeLoopedSound(char const* key);
	void stopAllLoopedSounds();
	void pauseAllLoopedSounds();
	void resumeAllLoopedSounds();

	cocos2d::CCDictionary* m_loopedSounds; // 0xe8, key -> CCString sound id
	cocos2d::CCDictionary* m_uniqueEffects; // 0xec, file -> CCString last play time
	unsigned int m_uniqueEffectsTime; // 0xf0
	bool m_preloaded; // 0xf4
	// vtable order in 1.71: getState (0x1ac), getBGVol (0x1b0), setBGVol (0x1b4)
	CC_SYNTHESIZE_READONLY(int, m_state, State); // 0xf8
	CC_SYNTHESIZE(float, m_bgVol, BGVol); // 0xfc
};

#endif
