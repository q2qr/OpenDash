#include "FMODAudioEngine.h"
#include "FMODSound.h"
#include "GameManager.h"
#include "MusicDownloadManager.h"
USING_NS_CC;

static FMODAudioEngine* s_sharedEngine = NULL; // GOT+0xbab0

// unnamed static function at 0x1c8fb0, set as the music channel's callback in playBackgroundMusic.
// The binary tests the second argument (controltype) against 0.
static FMOD_RESULT F_CALLBACK channelCallback(FMOD_CHANNELCONTROL* channelcontrol, FMOD_CHANNELCONTROL_TYPE controltype,
	FMOD_CHANNELCONTROL_CALLBACK_TYPE callbacktype, void* commanddata1, void* commanddata2)
{
	if (controltype == 0)
		MusicDownloadManager::sharedState()->songStateChanged();
	return FMOD_OK;
}

FMODAudioEngine::~FMODAudioEngine()
{
	m_system->close();
	if (m_system)
		m_system->release();
	CC_SAFE_RELEASE(m_effects);
	if (m_sound)
		m_sound->release();
}

FMODAudioEngine* FMODAudioEngine::sharedEngine()
{
	if (!s_sharedEngine)
	{
		s_sharedEngine = new FMODAudioEngine();
		s_sharedEngine->init();
	}
	return s_sharedEngine;
}

void FMODAudioEngine::update(float dt)
{
	m_result = m_system->update();

	if (m_metering)
	{
		FMOD_DSP_METERING_INFO info = {};
		m_dsp->getMeteringInfo(NULL, &info);
		if (info.numchannels == 2)
		{
			float left = info.peaklevel[0];
			float right = info.peaklevel[1];
			if (m_backgroundMusicVolume > 0.0f)
			{
				left /= m_backgroundMusicVolume;
				right /= m_backgroundMusicVolume;
			}
			m_pulse1 = (right + left) * 0.5f + 0.1f;

			if (m_pulseCounter > 2 && !(m_pulse2 * 1.1f > m_pulse1)
				&& (!(m_pulse3 * 0.95f > m_pulse1) || !(m_pulse2 > m_pulse3 * 0.2f)))
			{
				m_pulse3 = m_pulse1;
				m_pulseCounter = 0;
				m_pulse1 = m_pulse1 * 1.1f;
			}
			else
			{
				m_pulse1 = m_pulse2 * 0.93f;
			}

			if (m_pulse1 <= 0.1f)
				m_pulse3 = 0.0f;
			m_pulse2 = m_pulse1;
			m_pulseCounter++;
		}
	}

	if (m_fading && m_channel && m_backgroundMusicVolume > 0.0f)
	{
		bool paused = false;
		m_channel->getPaused(&paused);
		if (paused)
			return;

		float volume = 0.0f;
		m_channel->getVolume(&volume);
		float step = dt * m_backgroundMusicVolume / m_fadeTime;
		if (m_fadeIn)
		{
			volume = MIN(volume + step, 1.0f);
			if (volume >= m_backgroundMusicVolume)
				m_fading = false;
		}
		else
		{
			volume -= step;
			if (volume <= 0.0f)
			{
				volume = 0.0f;
				m_fading = false;
			}
		}
		m_channel->setVolume(volume);
	}
}

void FMODAudioEngine::setupAudioEngine()
{
	m_effects = CCDictionary::create();
	m_effects->retain();

	m_result = FMOD::System_Create(&m_system);
	m_result = m_system->getVersion(&m_version);

#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	// the 1.92 PC exe imports neither of these nor setOutput: Android only
	unsigned int bufferSize = 0;
	FMOD_TIMEUNIT bufferSizeType = 1; // FMOD_TIMEUNIT_MS
	m_system->getStreamBufferSize(&bufferSize, &bufferSizeType);
	if (bufferSize < 0x6000)
		m_system->setStreamBufferSize(0x6000, 1); // FMOD_TIMEUNIT_MS
	m_system->getStreamBufferSize(&bufferSize, &bufferSizeType);
	m_system->setOutput((FMOD_OUTPUTTYPE)15); // FMOD_OUTPUTTYPE_AUDIOTRACK
#endif

	int sampleRate;
	FMOD_SPEAKERMODE speakerMode;
	int numRawSpeakers;
	m_system->getSoftwareFormat(&sampleRate, &speakerMode, &numRawSpeakers);
	sampleRate = GameManager::sharedState()->getGameVariable("0022") ? 44100 : 24000;
	m_system->setSoftwareFormat(sampleRate, speakerMode, numRawSpeakers);
	m_result = m_system->init(5, 0, m_extraDriverData); // FMOD_INIT_NORMAL
}

bool FMODAudioEngine::start()
{
	FMOD_RESULT result = m_system->mixerResume();
	m_system->update();
	resumeSchedulerAndActions();
	return result == FMOD_OK;
}

void FMODAudioEngine::stop()
{
	m_system->mixerSuspend();
	m_system->update();
	pauseSchedulerAndActions();
}

void FMODAudioEngine::enableMetering()
{
	m_metering = true;
	m_pulse1 = 0.1f;
	m_pulse2 = 0.1f;
	m_pulse3 = 0.0f;
}

void FMODAudioEngine::disableMetering()
{
	m_metering = false;
}

void FMODAudioEngine::fadeBackgroundMusic(bool fadeIn, float time)
{
	if (fadeIn)
		m_channel->setVolume(0.0f);
	m_fading = true;
	m_fadeTime = time;
	m_fadeIn = fadeIn;
}

void FMODAudioEngine::stopBackgroundMusic(bool)
{
	if (m_channel)
		m_channel->stop();
	m_fading = false;
}

void FMODAudioEngine::pauseBackgroundMusic()
{
	m_channel->setPaused(true);
}

void FMODAudioEngine::resumeBackgroundMusic()
{
	m_channel->setPaused(false);
}

void FMODAudioEngine::setBackgroundMusicTime(float time)
{
	int offset = m_timeOffset + 120;
	if (offset < 0)
		offset = 0;
	m_channel->setPosition((unsigned int)(time * 1000.0f + (float)offset), 1); // FMOD_TIMEUNIT_MS
}

void FMODAudioEngine::rewindBackgroundMusic()
{
	setBackgroundMusicTime(0.0f);
	m_fading = false;
}

float FMODAudioEngine::getBackgroundMusicTime()
{
	unsigned int position = 0;
	m_channel->getPosition(&position, 1); // FMOD_TIMEUNIT_MS
	int offset = m_timeOffset + 120;
	if (offset < 0)
		offset = 0;
	return (float)(position - offset) / 1000.0f;
}

bool FMODAudioEngine::willPlayBackgroundMusic()
{
	return false;
}

bool FMODAudioEngine::isBackgroundMusicPlaying()
{
	bool playing = false;
	if (!m_channel)
		return false;
	m_channel->isPlaying(&playing);
	return playing;
}

bool FMODAudioEngine::isBackgroundMusicPlaying(std::string path)
{
	return path == m_backgroundMusicPath && isBackgroundMusicPlaying();
}

void FMODAudioEngine::stopEffect(unsigned int id) {}
void FMODAudioEngine::pauseEffect(unsigned int id) {}
void FMODAudioEngine::resumeEffect(unsigned int id) {}

void FMODAudioEngine::pauseAllEffects()
{
	m_effectChannel->setPaused(true);
}

void FMODAudioEngine::resumeAllEffects()
{
	m_effectChannel->setPaused(false);
}

void FMODAudioEngine::stopAllEffects()
{
	m_effectChannel->stop();
}

void FMODAudioEngine::unloadEffect(std::string path) {}

float FMODAudioEngine::getBackgroundMusicVolume()
{
	return m_backgroundMusicVolume;
}

void FMODAudioEngine::setBackgroundMusicVolume(float volume)
{
	m_backgroundMusicVolume = volume;
	m_channel->setVolume(volume);
}

float FMODAudioEngine::getEffectsVolume()
{
	return m_effectsVolume;
}

void FMODAudioEngine::setEffectsVolume(float volume)
{
	m_effectsVolume = volume;
	m_effectChannel->setVolume(volume);
}

void FMODAudioEngine::printResult(FMOD_RESULT result) {}

void FMODAudioEngine::preloadBackgroundMusic(std::string path)
{
	if (m_backgroundMusicPath.compare(path) == 0)
		return;

	stopBackgroundMusic(false);
	if (m_sound)
		m_sound->release();
	m_sound = NULL;
	m_backgroundMusicPath = "";

	std::string fullPath = CCFileUtils::sharedFileUtils()->fullPathForFilename(path.c_str(), false).c_str();
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	if (!fullPath.empty() && fullPath[0] != '/')
		fullPath = CCString::createWithFormat("file:///android_asset/%s", path.c_str())->getCString();
#endif

	FMOD_CREATESOUNDEXINFO exinfo = {};
	exinfo.cbsize = sizeof(FMOD_CREATESOUNDEXINFO);
	exinfo.field_0x48 = 0x1b;

	bool isMenuMusic = path == "menuLoop.mp3" || path == "StayInsideMe.mp3";

	FMOD_RESULT result;
	if (GameManager::sharedState()->getGameVariable("0019") && !isMenuMusic)
		// FMOD_LOWMEM | FMOD_UNIQUE | FMOD_ACCURATETIME | FMOD_CREATESAMPLE
		result = m_system->createSound(fullPath.c_str(), 0x8024100, &exinfo, &m_sound);
	else
		// FMOD_LOWMEM | FMOD_UNIQUE (| FMOD_ACCURATETIME for level songs)
		result = m_system->createStream(fullPath.c_str(), isMenuMusic ? 0x8020000 : 0x8024000, &exinfo, &m_sound);
	m_result = result;

	if (result == FMOD_OK)
		m_backgroundMusicPath = path;
	else
		printResult(result);
}

void FMODAudioEngine::playBackgroundMusic(std::string path, bool loop, bool paused)
{
	if (path.empty())
		return;

	m_fading = false;
	preloadBackgroundMusic(path);
	if (m_backgroundMusicVolume <= 0.0f)
		return;
	if (!(path == m_backgroundMusicPath && m_sound))
		return;

	bool isPaused = false;
	m_channel->getPaused(&isPaused);
	bool isPlaying = false;
	m_channel->isPlaying(&isPlaying);
	if (m_channel)
	{
		if (isPaused)
		{
			if (!paused)
				m_channel->setPaused(false);
			return;
		}
		if (isPlaying)
		{
			m_channel->setPaused(false);
			return;
		}
	}

	m_result = m_system->playSound(m_sound, NULL, paused, &m_channel);
	if (m_result != FMOD_OK)
		return;

	m_channel->setMode(loop ? 2 : 1); // FMOD_LOOP_NORMAL : FMOD_LOOP_OFF
	m_channel->setVolume(m_backgroundMusicVolume);
	rewindBackgroundMusic();
	m_channel->getDSP(-1, &m_dsp); // FMOD_CHANNELCONTROL_DSP_HEAD
	m_dsp->setMeteringEnabled(false, true);
	m_channel->setCallback(channelCallback);
}

void FMODAudioEngine::preloadEffect(std::string path)
{
	if (m_effects->objectForKey(path))
		return;

	FMOD::Sound* sound = NULL;
	std::string fullPath = CCFileUtils::sharedFileUtils()->fullPathForFilename(path.c_str(), false).c_str();
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	if (!fullPath.empty() && fullPath[0] != '/')
		fullPath = CCString::createWithFormat("file:///android_asset/%s", path.c_str())->getCString();
#endif

	FMOD_CREATESOUNDEXINFO exinfo = {};
	exinfo.cbsize = sizeof(FMOD_CREATESOUNDEXINFO);
	exinfo.field_0x48 = 0xc;
	m_result = m_system->createSound(fullPath.c_str(), 0x8020000, &exinfo, &sound); // FMOD_LOWMEM | FMOD_UNIQUE
	if (sound)
		m_effects->setObject(FMODSound::create(sound), path);
}

unsigned int FMODAudioEngine::playEffect(std::string path, bool loop, float pitch, float pan, float gain)
{
	if (m_effectsVolume <= 0.0f)
		return 0;

	preloadEffect(path);
	FMODSound* sound = (FMODSound*)m_effects->objectForKey(path);
	if (!sound)
		return 0;

	m_result = m_system->playSound(sound->getSound(), NULL, false, &m_effectChannel);
	if (m_result == FMOD_OK)
		m_effectChannel->setVolume(m_effectsVolume);
	return 0;
}
