// Win32 port glue (not RobTop code): just enough of the FMOD 1.5.10 C++ API to call the fmod.dll that shipped with
// the 1.9 PC build. Only the functions GD 1.93 imports are declared; each signature is the one encoded in the dll's
// export name (see fmod.def), so the compiler emits exactly those mangled names. Enum values other than FMOD_OK are
// not known from these files: callers pass the numbers the binary uses.
#ifndef GD_FMOD_HPP
#define GD_FMOD_HPP

#define F_API __stdcall
#define F_CALLBACK __stdcall

enum FMOD_RESULT { FMOD_OK = 0 };
enum FMOD_OUTPUTTYPE {};
enum FMOD_SPEAKERMODE {};
enum FMOD_CHANNELCONTROL_TYPE {};
enum FMOD_CHANNELCONTROL_CALLBACK_TYPE {};

typedef unsigned int FMOD_MODE;
typedef unsigned int FMOD_TIMEUNIT;
typedef unsigned int FMOD_INITFLAGS;

struct FMOD_SYSTEM;
struct FMOD_CHANNELCONTROL;
// only the fields GD fills or reads, at the offsets the 1.93 binary uses (FMODAudioEngine::preloadEffect / update)
struct FMOD_CREATESOUNDEXINFO
{
	int cbsize;               // 0x0, GD sets 0x8c (= sizeof)
	char unused0[0x44];
	int field_0x48;           // 0x48, GD sets 0x1b (music) / 0xc (effects), as does the 1.92 PC exe; FMOD's name for it unconfirmed
	char unused1[0x40];
};
struct FMOD_DSP_METERING_INFO
{
	char unused0[4];
	float peaklevel[2];       // 0x4: GD reads channels 0 and 1
	char unused1[0xf8];
	short numchannels;        // 0x104, GD checks == 2
	char unused2[2];          // size 0x108 (GD zeroes 0x108 bytes)
};

typedef FMOD_RESULT (F_CALLBACK *FMOD_CHANNELCONTROL_CALLBACK)(FMOD_CHANNELCONTROL* channelcontrol, FMOD_CHANNELCONTROL_TYPE controltype,
	FMOD_CHANNELCONTROL_CALLBACK_TYPE callbacktype, void* commanddata1, void* commanddata2);

#include <windows.h>

namespace FMOD
{
	class System;
	class Sound;
	class Channel;
	class ChannelGroup;
	class DSP;

	// fmod.dll exports this __stdcall C function undecorated, which an import library made from a .def can't name,
	// so it is looked up by name (fmod.dll is already loaded through the C++ imports below)
	inline FMOD_RESULT System_Create(System** system)
	{
		typedef FMOD_RESULT (F_API *Create)(FMOD_SYSTEM**);
		static Create create = (Create)GetProcAddress(GetModuleHandleA("fmod.dll"), "FMOD_System_Create");
		return create((FMOD_SYSTEM**)system);
	}

	class System
	{
	public:
		FMOD_RESULT F_API close();
		FMOD_RESULT F_API createSound(const char* name, FMOD_MODE mode, FMOD_CREATESOUNDEXINFO* exinfo, Sound** sound);
		FMOD_RESULT F_API createStream(const char* name, FMOD_MODE mode, FMOD_CREATESOUNDEXINFO* exinfo, Sound** sound);
		FMOD_RESULT F_API getSoftwareFormat(int* samplerate, FMOD_SPEAKERMODE* speakermode, int* numrawspeakers);
		FMOD_RESULT F_API getStreamBufferSize(unsigned int* filebuffersize, FMOD_TIMEUNIT* filebuffersizetype);
		FMOD_RESULT F_API getVersion(unsigned int* version);
		FMOD_RESULT F_API init(int maxchannels, FMOD_INITFLAGS flags, void* extradriverdata);
		FMOD_RESULT F_API mixerResume();
		FMOD_RESULT F_API mixerSuspend();
		FMOD_RESULT F_API playSound(Sound* sound, ChannelGroup* channelgroup, bool paused, Channel** channel);
		FMOD_RESULT F_API release();
		FMOD_RESULT F_API setOutput(FMOD_OUTPUTTYPE output);
		FMOD_RESULT F_API setSoftwareFormat(int samplerate, FMOD_SPEAKERMODE speakermode, int numrawspeakers);
		FMOD_RESULT F_API setStreamBufferSize(unsigned int filebuffersize, FMOD_TIMEUNIT filebuffersizetype);
		FMOD_RESULT F_API update();
	private:
		System();
	};

	class Sound
	{
	public:
		FMOD_RESULT F_API release();
	private:
		Sound();
	};

	class ChannelControl
	{
	public:
		FMOD_RESULT F_API getDSP(int index, DSP** dsp);
		FMOD_RESULT F_API getPaused(bool* paused);
		FMOD_RESULT F_API getVolume(float* volume);
		FMOD_RESULT F_API isPlaying(bool* isplaying);
		FMOD_RESULT F_API setCallback(FMOD_CHANNELCONTROL_CALLBACK callback);
		FMOD_RESULT F_API setMode(FMOD_MODE mode);
		FMOD_RESULT F_API setPaused(bool paused);
		FMOD_RESULT F_API setVolume(float volume);
		FMOD_RESULT F_API stop();
	protected:
		ChannelControl();
	};

	class Channel : public ChannelControl
	{
	public:
		FMOD_RESULT F_API getPosition(unsigned int* position, FMOD_TIMEUNIT postype);
		FMOD_RESULT F_API setPosition(unsigned int position, FMOD_TIMEUNIT postype);
	private:
		Channel();
	};

	class ChannelGroup : public ChannelControl
	{
	private:
		ChannelGroup();
	};

	class DSP
	{
	public:
		FMOD_RESULT F_API getMeteringInfo(FMOD_DSP_METERING_INFO* inputInfo, FMOD_DSP_METERING_INFO* outputInfo);
		FMOD_RESULT F_API setMeteringEnabled(bool inputEnabled, bool outputEnabled);
	private:
		DSP();
	};
}

#endif
