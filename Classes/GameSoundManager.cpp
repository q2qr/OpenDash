#include "GameSoundManager.h"
#include "SimpleAudioEngine.h"
#include <sys/timeb.h>
USING_NS_CC;
using namespace CocosDenshion;

static GameSoundManager* s_sharedManager = NULL; // GOT+0x95dc
static bool s_didSetup = false; // GOT+0x95e0

// seconds (wrapped), from ftime -- inlined in resetUniqueEffects / playUniqueEffect
static float getTime()
{
	timeb t;
	ftime(&t);
	return (float)((int)(t.time & 0xfffff) * 1000 + t.millitm) / 1000.0f;
}

GameSoundManager* GameSoundManager::sharedManager()
{
	if (!s_sharedManager)
	{
		s_sharedManager = new GameSoundManager();
		s_sharedManager->init();
	}

	return s_sharedManager;
}

GameSoundManager::~GameSoundManager()
{
	CC_SAFE_RELEASE(m_loopedSounds);
	CC_SAFE_RELEASE(m_uniqueEffects);
}

bool GameSoundManager::init() {
	m_state = 0;
	m_loopedSounds = CCDictionary::create();
	m_loopedSounds->retain();
	m_uniqueEffects = CCDictionary::create();
	m_uniqueEffects->retain();
	s_didSetup = false;
	return true;
}

void GameSoundManager::setup() {
	if (!s_didSetup) {
		s_didSetup = true;
		asynchronousSetup();
	}
}

void GameSoundManager::preload()
{
	if (m_preloaded)
		return;
	m_preloaded = true;

	// the binary compares a literal "" against "menuLoop.mp3" here, so this always preloads
	if (std::string("") != std::string("menuLoop.mp3"))
		SimpleAudioEngine::sharedEngine()->preloadBackgroundMusic("menuLoop.mp3");

	CCArray* effects = CCArray::create(
		CCString::create("achievement_01.ogg"),
		CCString::create("playSound_01.ogg"),
		CCString::create("quitSound_01.ogg"),
		CCString::create("explode_11.ogg"),
		CCString::create("endStart_02.ogg"),
		CCString::create("highscoreGet02.ogg"),
		NULL);
	for (unsigned int i = 0; i < effects->count(); i++)
		SimpleAudioEngine::sharedEngine()->preloadEffect(((CCString*)effects->objectAtIndex(i))->getCString());
}

void GameSoundManager::fadeOutMusic(bool)
{
	SimpleAudioEngine::sharedEngine()->pauseBackgroundMusic();
}

void GameSoundManager::fadeInMusic(bool)
{
	SimpleAudioEngine::sharedEngine()->resumeBackgroundMusic();
}

void GameSoundManager::playEffect(char const* filename, float pitch, float pan, float gain) {
	// TODO(SimpleAudioEngine::playEffect): the binary calls playEffect(filename, false, pitch, pan, gain) (0x173930);
	// our CocosDenshion only has playEffect(char const*, bool), so pitch/pan/gain are dropped here
	SimpleAudioEngine::sharedEngine()->playEffect(filename, false);
}

void GameSoundManager::setBGMusicVolume(float volume)
{
	SimpleAudioEngine::sharedEngine()->setBackgroundMusicVolume(volume);
	m_bgVol = volume;
}

void GameSoundManager::resetUniqueEffects()
{
	m_uniqueEffectsTime = (unsigned int)getTime();
	m_uniqueEffects->removeAllObjects();
}

bool GameSoundManager::playUniqueEffect(char const* filename, float pitch, float pan, float gain)
{
	float now = getTime();
	float lastPlayed = m_uniqueEffects->valueForKey(filename)->floatValue();
	float time = now - (float)m_uniqueEffectsTime;
	if (lastPlayed != 0.0f && time - lastPlayed < 0.01f)
		return false;

	m_uniqueEffects->setObject(CCString::createWithFormat("%f", time), filename);
	playEffect(filename, pitch, pan, gain);
	return true;
}

bool GameSoundManager::playUniqueEffect(char const* filename)
{
	return playUniqueEffect(filename, 1.0f, 0.0f, 1.0f);
}

void GameSoundManager::stopLoopedSound(char const* key, bool)
{
	CCString* soundID = (CCString*)m_loopedSounds->objectForKey(key);
	if (soundID) {
		unsigned int id = soundID->intValue();
		SimpleAudioEngine::sharedEngine()->pauseEffect(id);
		SimpleAudioEngine::sharedEngine()->stopEffect(id);
		m_loopedSounds->removeObjectForKey(key);
	}
}

void GameSoundManager::pauseLoopedSound(char const* key)
{
	CCString* soundID = (CCString*)m_loopedSounds->objectForKey(key);
	if (soundID)
		SimpleAudioEngine::sharedEngine()->pauseEffect(soundID->intValue());
}

bool GameSoundManager::isLoopedSoundPlaying(char const* key)
{
	return m_loopedSounds->objectForKey(key) != NULL;
}

void GameSoundManager::playLoopedSound(char const* filename, char const* key, float, float volume, bool, bool, bool scaleByBGVol)
{
	if (isLoopedSoundPlaying(key))
		stopLoopedSound(key, false);

	if (scaleByBGVol)
		volume *= m_bgVol;

	std::string path = CCFileUtils::sharedFileUtils()->fullPathForFilename(filename);
	// TODO(SimpleAudioEngine::playEffect): the binary calls playEffect(path, true, 1.0f, 0.0f, volume) (0x173f07);
	// our CocosDenshion only has playEffect(char const*, bool), so the volume is dropped here
	(void)volume;
	unsigned int id = SimpleAudioEngine::sharedEngine()->playEffect(path.c_str(), true);
	m_loopedSounds->setObject(CCString::createWithFormat("%i", id), key);
}

void GameSoundManager::updateLoopedVolume(char const* key, float volume)
{
	// empty in 1.71 (0x174010)
}

void GameSoundManager::removeLoopedSound(char const* key)
{
	stopLoopedSound(key, false);
}

void GameSoundManager::stopAllLoopedSounds()
{
	CCArray* keys = m_loopedSounds->allKeys();
	for (unsigned int i = 0; i < keys->count(); i++)
		stopLoopedSound(((CCString*)keys->objectAtIndex(i))->getCString(), false);
	m_loopedSounds->removeAllObjects();
}

void GameSoundManager::pauseAllLoopedSounds()
{
	// 1.71 reads intValue() of the keys (not the stored sound ids) here
	CCArray* keys = m_loopedSounds->allKeys();
	for (unsigned int i = 0; i < keys->count(); i++)
		SimpleAudioEngine::sharedEngine()->pauseEffect(((CCString*)keys->objectAtIndex(i))->intValue());
}

void GameSoundManager::resumeAllLoopedSounds()
{
	// 1.71 reads intValue() of the keys (not the stored sound ids) here
	CCArray* keys = m_loopedSounds->allKeys();
	for (unsigned int i = 0; i < keys->count(); i++)
		SimpleAudioEngine::sharedEngine()->resumeEffect(((CCString*)keys->objectAtIndex(i))->intValue());
}

void GameSoundManager::asynchronousSetup()
{
	preload();
	SimpleAudioEngine::sharedEngine()->setEffectsVolume(1.0f);
	SimpleAudioEngine::sharedEngine()->setBackgroundMusicVolume(1.0f);
	setBGMusicVolume(1.0f);
	m_state = 4;
}

void GameSoundManager::resumeSound()
{
	SimpleAudioEngine::sharedEngine()->resumeBackgroundMusic();
	SimpleAudioEngine::sharedEngine()->resumeAllEffects();
}
