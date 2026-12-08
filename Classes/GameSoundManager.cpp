#include "GameSoundManager.h"
#include "FMODAudioEngine.h"
USING_NS_CC;

static GameSoundManager* s_sharedManager = NULL; // GOT+0xb75c
static bool s_didSetup = false; // GOT+0xb760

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
	preload();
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

	FMODAudioEngine::sharedEngine()->setupAudioEngine();

	// the binary compares a literal "" against "menuLoop.mp3" here, so this always preloads
	if (std::string("").compare(std::string("menuLoop.mp3")) != 0)
		FMODAudioEngine::sharedEngine()->preloadBackgroundMusic("menuLoop.mp3");

	CCArray* effects = CCArray::create(
		CCString::create("achievement_01.ogg"),
		CCString::create("playSound_01.ogg"),
		CCString::create("quitSound_01.ogg"),
		CCString::create("explode_11.ogg"),
		CCString::create("endStart_02.ogg"),
		CCString::create("highscoreGet02.ogg"),
		NULL);
	for (unsigned int i = 0; i < effects->count(); i++)
		FMODAudioEngine::sharedEngine()->preloadEffect(((CCString*)effects->objectAtIndex(i))->getCString());
}

void GameSoundManager::fadeOutMusic(bool)
{
	FMODAudioEngine::sharedEngine()->pauseBackgroundMusic();
}

void GameSoundManager::fadeInMusic(bool)
{
	FMODAudioEngine::sharedEngine()->resumeBackgroundMusic();
}

void GameSoundManager::playBackgroundMusic(std::string path, bool loop, bool paused)
{
	m_activeBGMusic = path;
	FMODAudioEngine::sharedEngine()->playBackgroundMusic(path, loop, paused);
}

void GameSoundManager::stopBackgroundMusic()
{
	m_activeBGMusic = "";
	FMODAudioEngine::sharedEngine()->stopBackgroundMusic(false);
}

void GameSoundManager::playEffect(std::string path, float pitch, float pan, float gain) {
	FMODAudioEngine::sharedEngine()->playEffect(path, false, pitch, pan, gain);
}

void GameSoundManager::resetUniqueEffects()
{
	struct timeval now;
	gettimeofday(&now, NULL);
	m_uniqueEffectsTime = (double)now.tv_sec + (double)((float)now.tv_usec * 1e-06f);
	m_uniqueEffects->removeAllObjects();
}

bool GameSoundManager::playUniqueEffect(std::string path, float pitch, float pan, float gain)
{
	struct timeval now;
	gettimeofday(&now, NULL);
	double time = (double)now.tv_sec + (double)((float)now.tv_usec * 1e-06f) - m_uniqueEffectsTime;
	float lastPlayed = m_uniqueEffects->valueForKey(path)->floatValue();
	if ((double)lastPlayed != 0.0 && time - (double)lastPlayed < 0.01)
		return false;

	m_uniqueEffects->setObject(CCString::createWithFormat("%f", time), path);
	playEffect(path, pitch, pan, gain);
	return true;
}

bool GameSoundManager::playUniqueEffect(std::string path)
{
	return playUniqueEffect(path, 1.0f, 0.0f, 1.0f);
}

void GameSoundManager::stopLoopedSound(std::string key, bool)
{
	CCString* soundID = (CCString*)m_loopedSounds->objectForKey(key);
	if (soundID) {
		unsigned int id = soundID->intValue();
		FMODAudioEngine::sharedEngine()->pauseEffect(id);
		FMODAudioEngine::sharedEngine()->stopEffect(id);
		m_loopedSounds->removeObjectForKey(key);
	}
}

void GameSoundManager::pauseLoopedSound(std::string key)
{
	CCString* soundID = (CCString*)m_loopedSounds->objectForKey(key);
	if (soundID)
		FMODAudioEngine::sharedEngine()->pauseEffect(soundID->intValue());
}

bool GameSoundManager::isLoopedSoundPlaying(std::string key)
{
	return m_loopedSounds->objectForKey(key) != NULL;
}

void GameSoundManager::playLoopedSound(std::string path, std::string key, float, float volume, bool, bool, bool)
{
	if (isLoopedSoundPlaying(key))
		stopLoopedSound(key, false);

	std::string fullPath = CCFileUtils::sharedFileUtils()->fullPathForFilename(path.c_str(), false).c_str();
	unsigned int id = FMODAudioEngine::sharedEngine()->playEffect(fullPath, true, 1.0f, 0.0f, volume);
	m_loopedSounds->setObject(CCString::createWithFormat("%i", id), key);
}

void GameSoundManager::updateLoopedVolume(std::string key, float volume)
{
	// empty (0x1a4ce0)
}

void GameSoundManager::removeLoopedSound(std::string key)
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
	// reads intValue() of the keys (not the stored sound ids) here
	CCArray* keys = m_loopedSounds->allKeys();
	for (unsigned int i = 0; i < keys->count(); i++)
		FMODAudioEngine::sharedEngine()->pauseEffect(((CCString*)keys->objectAtIndex(i))->intValue());
}

void GameSoundManager::resumeAllLoopedSounds()
{
	// reads intValue() of the keys (not the stored sound ids) here
	CCArray* keys = m_loopedSounds->allKeys();
	for (unsigned int i = 0; i < keys->count(); i++)
		FMODAudioEngine::sharedEngine()->resumeEffect(((CCString*)keys->objectAtIndex(i))->intValue());
}

void GameSoundManager::asynchronousSetup()
{
	preload();
	FMODAudioEngine::sharedEngine()->setEffectsVolume(1.0f);
	FMODAudioEngine::sharedEngine()->setBackgroundMusicVolume(1.0f);
	m_state = 4;
}

void GameSoundManager::resumeSound()
{
	FMODAudioEngine::sharedEngine()->resumeBackgroundMusic();
	FMODAudioEngine::sharedEngine()->resumeAllEffects();
}

void GameSoundManager::enableMetering()
{
	FMODAudioEngine::sharedEngine()->enableMetering();
	unschedule(schedule_selector(GameSoundManager::updateMetering));
	CCDirector::sharedDirector()->getScheduler()->scheduleSelector(schedule_selector(GameSoundManager::updateMetering), this, 1.0f / 60.0f, kCCRepeatForever, 0.0f, false);
}

void GameSoundManager::disableMetering()
{
	FMODAudioEngine::sharedEngine()->disableMetering();
	unschedule(schedule_selector(GameSoundManager::updateMetering));
}

void GameSoundManager::updateMetering(float dt)
{
	FMODAudioEngine::sharedEngine();
}

float GameSoundManager::getMeteringValue()
{
	return FMODAudioEngine::sharedEngine()->m_pulse1;
}
